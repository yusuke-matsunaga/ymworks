
/// @file Ph3_PrimArray.cc
/// @brief Ph3_PrimArray の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "Ph2_HeadBase.h"
#include "Ph3_PrimArray.h"
#include "elaborator/ElbPrimitive.h"
#include "ElbEnv.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス Ph2_HeadBase
//////////////////////////////////////////////////////////////////////

// @brief primitive array の Phase3 用の処理を登録する．
void
Ph2_HeadBase::phase3_prim_array(
  ElbPrimArray* prim_array,
  const AstInst& ast_inst
)
{
  auto ptr = new Ph3_PrimArray(elaborator(), prim_array, ast_inst);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_PrimArray
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_PrimArray::run()
{
  auto cell = mPrimArray->head()->cell();
  if ( cell.is_valid() ) {
    link_cell_array(cell);
  }
  else {
    link_prim_array();
  }
}

// @brief primitive array instance で使われている式の名前解決を行う．
void
Ph3_PrimArray::link_prim_array()
{
  SizeType index{0};
  for ( auto ast_con: ast_inst().port_list() ) {
    auto ast_expr = ast_con.expr();
    if ( ast_expr.is_invalid() ) {
      // 空の接続式は許されない．
      log_mgr().error_empty_port_expression(__FILE__, __LINE__, ast_con);
    }
    link_port(index, ast_expr);
    ++ index;
  }
}

// @brief cell array instance で使われている式の名前解決を行う．
void
Ph3_PrimArray::link_cell_array(
  const ClibCell& cell
)
{
  // YACC の文法から一つでも named_con なら全部そう
  bool conn_by_name = (ast_inst().port_list().front().name() != nullptr);

  SizeType pos{0};
  for ( auto ast_con: ast_inst().port_list() ) {
    int index;
    if ( conn_by_name ) {
      auto pin = cell.pin(ast_con.name());
      if ( pin.is_invalid() ) {
	log_mgr().error_pin_name_not_found(__FILE__, __LINE__, ast_con);
      }
      index = pin.pin_id();
    }
    else {
      index = pos;
      ++ pos;
    }
    auto ast_expr = ast_con.expr();
    if ( ast_expr.is_invalid() ) {
      // 空の接続式は許されない．
      log_mgr().error_empty_port_expression(__FILE__, __LINE__, ast_con);
    }

    link_port(index, ast_expr);
  }
}

// @brief プリミティブ配列のポートの結合を行う．
void
Ph3_PrimArray::link_port(
  SizeType index,
  const AstExpr& ast_expr
)
{
  // ポートの情報を得るために先頭の要素を取り出す．
  auto prim = mPrimArray->elem_by_offset(0);
  auto term = prim->prim_term(index);
  if ( term->direction() == VpiDir::Input ) {
    // 入力ポートの接続を作る．
    link_input_port(index, ast_expr);
  }
  else {
    // それ以外のポートに対する接続を作る．
    link_output_port(index, ast_expr);
  }
}

// @brief プリミティブ配列の入力ポートの結合を行う．
void
Ph3_PrimArray::link_input_port(
  SizeType index,
  const AstExpr& ast_expr
)
{
  auto parent = mPrimArray->parent_scope();
  SizeType arraysize = mPrimArray->elem_num();

  // 入力に接続するのは通常の右辺式
  ElbBitvectEnv env;
  auto expr = instantiate_expr(parent, env, ast_expr);
  if ( expr == nullptr ) {
    // 空の式はエラーではなくスキップする．
    return;
  }

  auto type = expr->value_type();
  auto expr_size = expr->bit_size();
  if ( expr_size == 0 ) {
    // サイズがなければ1ビットに直してから接続する．
    expr->set_reqsize(VlValueType(false, true, 1));
    expr_size = 1;
  }
  if ( expr_size == 1 ) {
    // 全ての要素に同じ式を結合する．
    auto rhs = VlNetLhsElem{expr};
    for ( SizeType i = 0; i < arraysize; ++ i ) {
      auto prim = mPrimArray->_primitive_by_offset(i);
      prim->connect(index, rhs);
    }
  }
  else if ( expr_size == arraysize ) {
    // expr を 1 ビットずつに分割して接続する．
    auto net = new_dst_net(parent, ast_expr, expr);
    auto net_ref = ElbDeclRef(net);
    auto net_expr = elb_mgr().new_Primary(ast_expr, net_ref);
    for ( SizeType i = 0; i < arraysize; ++ i ) {
      auto prim = mPrimArray->_primitive_by_offset(i);
      auto rhs = VlNetLhsElem{net_expr, i, 1};
      prim->connect(index, rhs);
    }
  }
  else {
    // サイズが合わない．
    auto def_name = mPrimArray->head()->def_name();
    log_mgr().error_port_size_mismatch(__FILE__, __LINE__,
				       ast_expr);
  }
}

// @brief プリミティブ配列の出力ポートの結合を行う．
void
Ph3_PrimArray::link_output_port(
  SizeType index,
  const AstExpr& ast_expr
)
{
  auto parent = mPrimArray->parent_scope();
  SizeType arraysize = mPrimArray->elem_num();

  // 入力以外はネット型の左辺式でなければならない．
  auto lhs = instantiate_net_lhs(parent, ast_expr);
  if ( lhs.elem_num() == 0 ) {
    // 空の式はエラーではなくスキップする．
    return;
  }

  SizeType expr_size = lhs.bit_size();
  if ( expr_size != arraysize ) {
    // サイズが合わない．
    auto def_name = mPrimArray->head()->def_name();
    log_mgr().error_port_size_mismatch(__FILE__, __LINE__,
				       ast_expr);
  }

  // lhs を 1 ビットずつに分割して接続する．
  auto& lhs_elem_list = lhs.elem_list();
  auto lhs_ptr = lhs_elem_list.begin();
  auto lhs_elem = *lhs_ptr;
  auto lhs_width = lhs_elem.bit_size();
  SizeType lhs_offset = 0;
  for ( SizeType i = 0; i < arraysize; ++ i ) {
    auto prim = mPrimArray->_primitive_by_offset(i);
    if ( lhs_width == 1 ) {
      prim->connect(index, lhs_elem);
    }
    else {
      auto lhs_primary = lhs_elem.primary;
      prim->connect(index, VlNetLhsElem{lhs_primary, lhs_offset, 1});
      ++ lhs_offset;
      if ( lhs_elem.width == lhs_offset ) {
	lhs_offset = 0;
	++ lhs_ptr;
	lhs_elem = *lhs_ptr;
      }
    }
  }
}

// @brief デバッグ用の名前を返す．
std::string
Ph3_PrimArray::name()
{
  auto parent = mPrimArray->parent_scope();
  std::ostringstream buf;
  buf << "Ph3_PrimArray::run( "
      << parent->full_name()
      << " ["
      << std::hex << reinterpret_cast<PtrIntType>(parent) << std::dec
      << "]"
      << ", "
      << mPrimArray->def_name()
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
