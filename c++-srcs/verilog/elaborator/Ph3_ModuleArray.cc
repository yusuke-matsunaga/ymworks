
/// @file Ph3_ModuleArray.cc
/// @brief Ph3_ModuleArray の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "Ph1_ModuleArray.h"
#include "Ph3_ModuleArray.h"
#include "elaborator/ElbModuleArray.h"
#include "elaborator/ElbModule.h"
#include "ym/vl/VlPort.h"
#include "ElbEnv.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス Ph1_ModuleArray
//////////////////////////////////////////////////////////////////////

// @brief module array の Phase3 用の処理を登録する．
void
Ph1_ModuleArray::phase3_module_array(
  ElbModuleArray* module_array,
  const AstModule& ast_module,
  const AstInst& ast_inst
)
{
  auto ptr = new Ph3_ModuleArray(elaborator(), module_array,
				 ast_module, ast_inst);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_ModuleArray
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_ModuleArray::run()
{
  auto parent = mModuleArray->parent_scope();

  SizeType module_size = mModuleArray->elem_num();
  auto module0 = mModuleArray->elem_by_offset(0);
  SizeType port_num = module0->port_num();

  auto port_list = ast_inst().port_list();
  SizeType n = port_list.size();

  // ポートの割り当てを行う．
  // 例外: ポートを一つも取らないモジュールの場合
  // module_name instance_name ()
  // という形になって一つのポートが省略された形と区別がつかない．
  // これは Verilog-HDL の仕様がアホ
  // () を取らない形を用意しておけば良かったのに．
  if ( port_num == 0 && n == 1 ) {
    auto con = port_list.front();
    if ( con.name() == nullptr &&
	 con.expr().is_invalid() ) {
      // この要素は無視する．
      return;
    }
  }
  if ( n > port_num ) {
    log_mgr().error_port_num_mismatch(__FILE__, __LINE__, ast_inst());
  }
  // どうやら実際のポート数よりも少ないのはいいらしい

  // YACC の文法から一つでも named_con なら全部そう
  bool conn_by_name = (port_list.front().name() != nullptr);
  std::unordered_map<std::string, int> port_index;
  if ( conn_by_name ) {
    // ポート名とインデックスの辞書を作る．
    SizeType index{0};
    for ( auto ast_port: mAstModule.port_list() ) {
      auto name = ast_port.ext_name();
      if ( name != nullptr ) {
	port_index[std::string(name)] = index;
      }
      ++ index;
    }
  }

  // ポートに接続する式を生成する．
  ElbEnv env;
  SizeType pos{0};
  for ( auto ast_con: ast_inst().port_list() ) {
    auto ast_expr = ast_con.expr();
    if ( ast_expr.is_invalid() ) {
      continue;
    }

    // この式が対応するインデックス
    SizeType index;
    if ( conn_by_name ) {
      // 名前による割り当ての場合はポート名で探す．
      auto port_name = ast_con.name();
      if ( port_name == nullptr ) {
	throw std::logic_error{"part_name == nullptr"};
      }
      if ( port_index.count(port_name) == 0 ) {
	log_mgr().error_port_not_found(__FILE__, __LINE__, ast_con);
      }
      index = port_index.at(port_name);
      if ( index >= port_num ) {
	throw std::logic_error{"index >= port_num"};
      }
    }
    else {
      // 順序に割り当ての場合は単純に pos
      index = pos;
      // 前にも書いたように YACC の文法で規定されているのでこれは常に偽のはず
      if ( ast_con.name() != nullptr ) {
	throw std::logic_error{"ast_con.name() != nullptr"};
      }
      ++ pos;
    }

    // 割り当てるポートを取り出す．
    auto port = module0->port(index);
    if ( port == nullptr ) {
      // このポートはダミー
      continue;
    }

    link_port(port, ast_expr, conn_by_name);

    // attribute instance の設定
    for ( SizeType i = 0; i < module_size; ++ i ) {
      auto module = mModuleArray->elem(i);
      auto port = module->port(index);

      // attribute instance の生成
      auto attr_list = attribute_list(ast_con);
      elb_mgr().reg_attr(port, attr_list);
    }
  }
}

// @brief module array のポートの結合を行う．
void
Ph3_ModuleArray::link_port(
  const VlPort* port,
  const AstExpr& ast_expr,
  bool conn_by_name
)
{
  auto parent = mModuleArray->parent_scope();
  auto parent_module = parent->parent_module();
  auto expr_loc = ast_expr.file_region();

  auto module_size = mModuleArray->elem_num();
  auto port_size = port->bit_size();
  if ( port->direction() == VpiDir::Input ) {
    // 入力ポートにはビットベクタ型の任意の式を接続できる．
    ElbBitvectEnv env;
    auto expr = instantiate_expr(parent, env, ast_expr);
    auto type = expr->value_type();
    SizeType expr_size = expr->bit_size();
    if ( expr_size == 0 ) {
      // もともとサイズがなければ port_size に合わせる．
      expr->set_reqsize(VlValueType(false, true, port_size));
      expr_size = port_size;
    }

    // 配列型インスタンスの場合 expr_size に制限がある．
    if ( port_size == expr_size ) {
      // サイズが等しい場合はそのまま複製して接続する．
      for ( SizeType i = 0; i < module_size; ++ i ) {
	auto module = mModuleArray->elem(i);
	auto hi_conn = VlNetLhs(expr);
	module->set_port_high_conn(port->port_index(), hi_conn, conn_by_name);
      }
    }
    else if ( port_size * module_size == expr_size ) {
      if ( module_size <= 1 ) {
	throw std::logic_error{"module_size <= 1"};
      }
      // expr を表す暗黙のネットを作る．
      auto net = new_dst_net(parent, ast_expr, expr);
      auto net_ref = ElbDeclRef(net);
      auto net_expr = elb_mgr().new_Primary(ast_expr, net_ref);
      // net_expr を 分割する．
      for ( SizeType i = 0; i < module_size; ++ i ) {
	SizeType width = port_size;
	SizeType base = i * port_size;
	auto high_conn = VlNetLhs(net_expr, base, width);
	auto module = mModuleArray->elem(i);
	module->set_port_high_conn(port->port_index(), high_conn, conn_by_name);
      }
    }
    else {
      log_mgr().error_port_size_mismatch(__FILE__, __LINE__, ast_expr);
    }
  }
  else {
    // それ以外の場合にはネット型の左辺式のみが接続できる．
    auto lhs = instantiate_net_lhs(parent, ast_expr);
    SizeType expr_size = lhs.bit_size();
    if ( expr_size != port_size * module_size ) {
      // サイズが合わない．
      log_mgr().error_port_size_mismatch(__FILE__, __LINE__, ast_expr);
    }

    // lhs に接続する暗黙のネットを作る．
    auto net = new_src_net(parent, ast_expr, lhs);

    // net を分割する．
    // 0番目のモジュールがLSB側になる．
    auto net_ref = ElbDeclRef(net);
    auto net_expr = elb_mgr().new_Primary(ast_expr, net_ref);
    for ( SizeType i = 0; i < module_size; ++ i ) {
      auto module = mModuleArray->elem(i);
      SizeType width = port_size;
      SizeType base = i * port_size;
      auto high_conn = VlNetLhs(net_expr, base, width);
      module->set_port_high_conn(port->port_index(), high_conn, conn_by_name);
    }
  }
}

// @brief デバッグ用の名前を返す．
std::string
Ph3_ModuleArray::name()
{
  std::ostringstream buf;
  buf << "Ph3_ModuleArray::run( "
      << mModuleArray->full_name()
      << " ["
      << std::hex << reinterpret_cast<PtrIntType>(mModuleArray) << std::dec
      << "]"
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
