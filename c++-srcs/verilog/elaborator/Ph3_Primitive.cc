
/// @file Ph3_Primitive.cc
/// @brief Ph3_Primitive の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "Ph2_HeadBase.h"
#include "Ph3_Primitive.h"
#include "ElbEnv.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス Ph2_HeadBase
//////////////////////////////////////////////////////////////////////

// @brief primitive の Phase3 用の処理を登録する．
void
Ph2_HeadBase::phase3_primitive(
  ElbPrimitive* primitive,
  const AstInst& ast_inst
)
{
  auto ptr = new Ph3_Primitive(elaborator(), primitive, ast_inst);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_Primitive
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_Primitive::run()
{
  auto cell = mPrimitive->head()->cell();
  if ( cell.is_valid() ) {
    link_cell(cell);
  }
  else {
    link_primitive();
  }
}

// @brief gate instance で使われている式の名前解決を行う．
void
Ph3_Primitive::link_primitive()
{
  SizeType index{0};
  for ( auto ast_con: ast_inst().port_list() ) {
    // UDP instance の場合には ai_list は無視する．
    auto ast_expr = ast_con.expr();
    if ( ast_expr.is_valid() ) {
      link_port(index, ast_expr);
    }
    ++ index;
  }
}

// @brief cell instance で使われている式の名前解決を行う．
void
Ph3_Primitive::link_cell(
  const ClibCell& cell
)
{
  // YACC の文法から一つでも named_con なら全部そう
  bool conn_by_name = (ast_inst().port_list().front().name() != nullptr);

  SizeType pos{0};
  for ( auto ast_con: ast_inst().port_list() ) {
    SizeType index;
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
    // ai_list は無視する．
    auto ast_expr = ast_con.expr();
    if ( ast_expr.is_valid() ) {
      link_port(index, ast_expr);
    }
  }
}

/// @brief プリミティブのポートの結合を行う．
void
Ph3_Primitive::link_port(
  SizeType index,
  const AstExpr& ast_expr
)
{
  auto term = mPrimitive->prim_term(index);
  if ( term->direction() == VpiDir::Input ) {
    // 入力ポートの接続を作る．
    link_input_port(index, ast_expr);
  }
  else {
    // それ以外のポートに対する接続を作る．
    link_output_port(index, ast_expr);
  }
}

// @brief プリミティブの入力ポートの結合を行う．
void
Ph3_Primitive::link_input_port(
  SizeType index,
  const AstExpr& ast_expr
)
{
  auto parent = mPrimitive->parent_scope();

  // 入力に接続するのは通常の右辺式
  ElbBitvectEnv env;
  auto tmp = instantiate_expr(parent, env, ast_expr);
  auto type = tmp->value_type();
  auto expr_size = type.size();
  if ( expr_size == 0 ) {
    // サイズがなければ1ビットに直してから接続する．
    tmp->set_reqsize(VlValueType(false, true, 1));
  }
  if ( expr_size != 1 ) {
    // サイズが等しくない．
    auto def_name = mPrimitive->head()->def_name();
    log_mgr().error_port_size_mismatch(__FILE__, __LINE__, ast_expr);
  }
  mPrimitive->connect(index, VlNetLhsElem{tmp});
}

// @brief プリミティブの出力ポートの結合を行う．
void
Ph3_Primitive::link_output_port(
  SizeType index,
  const AstExpr& ast_expr
)
{
  auto parent = mPrimitive->parent_scope();

  // 出力に接続するのはネット型の左辺式
  auto lhs = instantiate_net_lhs(parent, ast_expr);
  if ( lhs.bit_size() != 1 ) {
    // 1ビットでなければいけない．
    log_mgr().error_port_size_mismatch(__FILE__, __LINE__, ast_expr);
  }
  // 1ビットということは要素数も1
  auto lhs_elem = lhs.elem(0);
  mPrimitive->connect(index, lhs_elem);
}

// @brief デバッグ用の名前を返す．
std::string
Ph3_Primitive::name()
{
  auto parent = mPrimitive->parent_scope();
  std::ostringstream buf;
  buf << "Ph3_Primitive::run( "
      << parent->full_name()
      << " ["
      << std::hex << reinterpret_cast<PtrIntType>(parent) << std::dec
      << "]"
      << ", "
      << mPrimitive->def_name()
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
