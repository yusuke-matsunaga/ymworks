
/// @file Ph2_Module.cc
/// @brief Ph2_Module の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ModuleGen.h"
#include "Ph2_Module.h"
#include "elaborator/ElbModule.h"
#include "ym/vl/VlIODecl.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ModuleGen
//////////////////////////////////////////////////////////////////////

// @brief module の Phase2 用の処理を登録する．
void
ModuleGen::phase2_module(
  ElbModule* module,
  const AstModule& ast_module
)
{
  auto ptr = new Ph2_Module(elaborator(), module, ast_module);
  add_phase2func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph2_Module
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph2_Module::run()
{
  // 宣言要素を実体化する．
  instantiate_decl(mModule, mAstModule.declhead_list());

  // IODecl を実体化する．
  instantiate_iodecl(mModule, mAstModule.iohead_list());

  // ポートを実体化する
  if ( mAstModule.port_list().empty() ) {
    // Verilog2001 形式
    instantiate_ports(mAstModule.iohead_list());
  }
  else {
    // verilog1995 形式
    instantiate_ports(mAstModule.port_list());
  }
}

// port の生成を行う．
void
Ph2_Module::instantiate_ports(
  const AstPortList& ast_port_list
)
{
  // ポート名の重複チェックを行う．
  std::unordered_map<std::string, AstPort> port_dict;
  for ( auto ast_port: ast_port_list ) {
    auto name = ast_port.ext_name();
    if ( name != nullptr && port_dict.count(name) > 0 ) {
      auto prev_port = port_dict.at(name);
      log_mgr().error_dup_name(__FILE__, __LINE__,
			       ast_port.file_region(),
			       name,
			       prev_port.file_region());
    }
  }

  for ( auto ast_port: ast_port_list ) {
    // 内側の接続と向きを作る．
    auto n = ast_port.portref_list().size();
    if ( n == 0 ) {
      // 空のポートの場合
      mModule->add_port(FileRegion{}, nullptr, nullptr, VpiDir::NoDirection);
    }
    else if ( n == 1 ) {
      // 単一の要素の場合
      auto ast_expr = ast_port.portref_list().front();
      auto portref = instantiate_portref(ast_expr);
      auto low_conn = elb_mgr().new_Primary(portref.primary);
      auto dir = portref.dir;
      mModule->add_port(ast_port.file_region(),
		       ast_port.ext_name(),
		       low_conn, dir);
    }
    else if ( n > 1 ) {
      // 複数要素の結合の場合
      std::vector<const VlExpr*> expr_list;
      expr_list.reserve(n);
      VpiDir dir = VpiDir::NoDirection;
      for ( auto ast_expr: ast_port.portref_list() ) {
	auto portref = instantiate_portref(ast_expr);
	auto primary = elb_mgr().new_Primary(portref.primary);
	expr_list.push_back(primary);
	if ( dir == VpiDir::NoDirection ) {
	  dir = portref.dir;
	}
	else if ( dir != portref.dir ) {
	  dir = VpiDir::MixedIO;
	}
      }
      auto low_conn = elb_mgr().new_Lhs(expr_list);
      mModule->add_port(ast_port.file_region(),
		       ast_port.ext_name(),
		       low_conn, dir);
    }
  }
}

// @brief ポート参照式の生成を行う．
Ph2_Module::PortRefOut
Ph2_Module::instantiate_portref(
  const AstExpr& ast_expr
)
{
  auto name = ast_expr.name();
  auto handle = find_obj(mModule, name);
  if ( handle == nullptr ) {
    // name という名の要素がなかった．
    log_mgr().error_not_found(__FILE__, __LINE__,
			      ast_expr.file_region(), name);
  }

  if ( handle->declarray() != nullptr ) {
    // 配列要素は IO ポートに使えない．
    log_mgr().error_array_in_port_connection(__FILE__, __LINE__,
					     ast_expr.file_region());
  }

  auto decl = handle->decl();
  if ( decl == nullptr ) {
    // 宣言要素ではなかった．
    log_mgr().error_illegal_port(__FILE__, __LINE__,
				 ast_expr.file_region());

  }

  // 対応する入出力宣言を求める．
  // 方向の取得のため
  auto io_decl = mModule->find_io(decl);
  if ( io_decl == nullptr ) {
    // 入出力宣言ではなかった．
    log_mgr().error_illegal_port(__FILE__, __LINE__,
				 ast_expr.file_region());
  }
  auto decl_ref = ElbDeclRef(decl);
  auto selecter = instantiate_selecter(ast_expr, decl);
  auto primary = ElbPrimary(ast_expr, decl_ref, selecter);
  auto dir = io_decl->direction();
  return PortRefOut{primary, dir};
}

// @brief ポート参照式のビット/部分選択子を作る．
ElbSelecter
Ph2_Module::instantiate_selecter(
  const AstExpr& ast_expr,
  const VlDecl* decl
)
{
  // ビット選択子
  AstExpr ast_bit;
  if ( !ast_expr.index_list().empty() ) {
    ast_bit = ast_expr.index_list().front();
  }
  if ( ast_bit.is_valid() ) {
    // ビット選択
    int index_val = evaluate_int(mModule, ast_bit);
    SizeType offset;
    bool stat = decl->calc_bit_offset(index_val, offset);
    if ( !stat ) {
      // 添字が範囲外
      log_mgr().warning_index_out_of_range(__FILE__, __LINE__,
					   ast_bit.file_region());
    }
    return ElbSelecter::new_CONST(1, offset);
  }

  auto ast_part = ast_expr.part();
  if ( ast_part.is_valid() ) {
    // 部分選択
    auto range = evaluate_range(mModule, ast_part);
    SizeType left_offset;
    bool stat1 = decl->calc_bit_offset(range.left, left_offset);
    if ( !stat1 ) {
      // 左の添字が範囲外
      log_mgr().warning_left_index_out_of_range(__FILE__, __LINE__,
						ast_part.left().file_region());
    }
    SizeType right_offset;
    bool stat2 = decl->calc_bit_offset(range.right, right_offset);
    if ( !stat2 ) {
      // 右の添字が範囲外
      log_mgr().warning_right_index_out_of_range(__FILE__, __LINE__,
						 ast_part.right().file_region());
    }
    SizeType offset = std::min(left_offset, right_offset);
    SizeType width = std::max(left_offset, right_offset) - offset + 1;
    return ElbSelecter::new_CONST(width, offset);
  }

  // 選択なし
  return ElbSelecter::new_NONE(decl->bit_size());
}

// port の生成を行う．
void
Ph2_Module::instantiate_ports(
  const AstIOHeadList& ast_iohead_list
)
{
  // 内側の接続と向きを作る．
  // Verilog2001 形式の場合は単純で対応する入出力要素と1対1の対応が付く．
  // 名前の重複チェックも instantiate_iodecl() で行っているはず．
  for ( auto ast_iohead: ast_iohead_list ) {
    auto dir = ast_iohead.direction();
    for ( auto ast_ioitem: ast_iohead.item_list() ) {
      auto name = ast_ioitem.name();
      auto handle = find_obj(mModule, name);
      if ( handle == nullptr ) {
	log_mgr().error_not_found(__FILE__, __LINE__,
				  ast_ioitem.file_region(),
				  name);
      }

      if ( handle->declarray() ) {
	log_mgr().error_array_in_port_connection(__FILE__, __LINE__,
						 ast_ioitem.file_region());
      }

      auto decl = handle->decl();
      if ( decl == nullptr ) {
	// ast_ioitem は instantiate_iodecl() で正しく生成されているはず．
	throw std::logic_error{"decl == nullptr"};
      }
      auto io_decl = mModule->find_io(decl);
      if ( io_decl == nullptr ) {
	// ast_ioitem は instantiate_iodecl() で正しく生成されているはず．
	throw std::logic_error{"decl == nullptr"};
      }

      auto loc = ast_ioitem.file_region();
      auto low_conn = elb_mgr().new_Primary(loc, decl);
      mModule->add_port(loc, ast_ioitem.name(),
			low_conn, dir);
    }
  }
}

// @brief デバッグ用の名前を返す．
std::string
Ph2_Module::name()
{
  std::ostringstream buf;
  buf << "Ph2_Module::run( "
      << mModule->full_name()
      << " ["
      << std::hex << reinterpret_cast<PtrIntType>(mModule) << std::dec
      << "]"
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
