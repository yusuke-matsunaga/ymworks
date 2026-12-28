
/// @file Ph3_Module.cc
/// @brief Ph3_Module の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "Ph3_Module.h"
#include "elaborator/ElbModule.h"
#include "ym/vl/VlPort.h"
#include "ElbEnv.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief module の Phase3 用の処理を登録する．
void
ItemGen::phase3_module(
  ElbModule* module,
  const AstModule& ast_module,
  const AstInst& ast_inst
)
{
  auto ptr = new Ph3_Module(elaborator(), module,
			    ast_module, ast_inst);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_Module
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_Module::run()
{
  SizeType port_num = mModule->port_num();
  auto port_list = ast_inst().port_list();
  SizeType n = port_list.size();
  // ポートの割り当てを行う．
  // 例外: ポートを一つも取らないモジュールの場合
  // module_name instance_name ()
  // という形になって一つのポートが省略された形と区別がつかない．
  // これは Verilog-HDL の仕様がアホ
  // () を取らない形を用意しておけば良かったのに．
  if ( port_num == 0 && n == 1 ) {
    auto ast_con = port_list.front();
    if ( ast_con.name() == nullptr &&
	 ast_con.expr().is_invalid() ) {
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
  std::unordered_map<std::string, SizeType> port_index;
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
  SizeType pos{0};
  for ( auto ast_con: ast_inst().port_list() ) {
    auto ast_expr = ast_con.expr();
    if ( ast_expr.is_invalid() ) {
      continue;
    }

    // この式に対応するポート番号を求める．
    int index = -1;
    if ( conn_by_name ) {
      // 名前による割り当ての場合はポート名で探す．
      auto port_name = ast_con.name();
      if ( port_name == nullptr ) {
	throw std::logic_error{"port_name == nullptr"};
      }
      if ( port_index.count(port_name) == 0 ) {
	log_mgr().error_port_not_found(__FILE__, __LINE__, ast_con);
      }
      index = port_index.at(port_name);
      if ( index < 0 || index >= port_num ) {
	throw std::logic_error{"index < 0 || index >= port_num"};
      }
    }
    else {
      // 順序による割り当ての場合は単純に pos
      index = pos;
      // 前にも書いたように YACC の文法から下の仮定は常に成り立たないはず．
      if ( ast_con.name() != nullptr ) {
	throw std::logic_error{"ast_con->name() != nullptr"};
      }
      ++ pos;
    }
    auto port = mModule->port(index);
    if ( port == nullptr ) {
      // このポートはダミー
      continue;
    }

    // ポートの接続を行う本体
    link_port(port, ast_expr, conn_by_name);

    // attribute instance の生成
    auto attr_list = attribute_list(ast_con);
    elb_mgr().reg_attr(port, attr_list);
  }
}

// @brief module array のポートの結合を行う．
void
Ph3_Module::link_port(
  const VlPort* port,
  const AstExpr& ast_expr,
  bool conn_by_name
)
{
  auto parent = mModule->parent_scope();
  auto port_size = port->bit_size();
  if ( port->direction() == VpiDir::Input ) {
    // 入力ポートには任意の式を接続できる．
    ElbBitvectEnv env;
    auto expr = instantiate_expr(parent, env, ast_expr);
    auto expr_size = expr->bit_size();
    // 単独のインスタンスの場合 expr のサイズは補正される．
    // ... でいいんだよね．
    if ( port_size != expr_size ) {
      if ( expr_size != 0 ) {
	{
#if 0
	  std::ostringstream buf;
	  buf << "port_size: " << port_size << ", expr_size: " << expr_size;
	  MsgMgr::put_msg(__FILE__, __LINE__,
			  ast_expr.file_region(),
			  MsgType::Debug,
			  "ELAB",
			  buf.str());
#else
#warning "TODO: エラーメッセージ"
#endif
	}
	log_mgr().error_port_size_mismatch(__FILE__, __LINE__, ast_expr);
      }
      expr->set_reqsize(VlValueType(false, true, port_size));
    }
    // expr を表す暗黙のネットを作る．
    auto net = new_dst_net(parent, ast_expr, expr);
    auto net_ref = ElbDeclRef(net);
    auto net_expr = elb_mgr().new_Primary(ast_expr, net_ref);
    auto high_conn = VlNetLhs(net_expr);
    mModule->set_port_high_conn(port->port_index(), high_conn, conn_by_name);
  }
  else {
    // それ以外のポートに接続できるのはネット型の左辺式だけ．
    auto lhs = instantiate_net_lhs(parent, ast_expr);
    // 左辺はサイズの補正をしても意味がないのでそのまま接続する．
    mModule->set_port_high_conn(port->port_index(), lhs, conn_by_name);
  }
}

// @brief デバッグ用の名前を返す．
std::string
Ph3_Module::name()
{
  std::ostringstream buf;
  buf << "Ph3_Module::run( "
      << mModule->full_name()
      << " ["
      << std::hex << reinterpret_cast<PtrIntType>(mModule) << std::dec
      << "]"
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
