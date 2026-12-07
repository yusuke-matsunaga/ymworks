
/// @file AttrGen.cc
/// @brief AttrGen の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "AttrGen.h"
#include "elaborator/ElbExpr.h"
#include "elaborator/ElbError.h"
#include "ym/vl/VlAttribute.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス AttrGen
//////////////////////////////////////////////////////////////////////

// @brief AstAttr から ElbAttr を生成する．
std::vector<const VlAttribute*>
AttrGen::instantiate_attribute(
  const PtAttrInfo& attr_info
)
{
  auto ast_attr_list = attr_info.attr_list();
  bool def = attr_info.def();
  std::vector<const VlAttribute*> attr_list;
  for ( auto ast_ai: ast_attr_list ) {
    for ( auto ast_as: ast_ai.attrspec_list() ) {
      try {
	auto expr = instantiate_constant_expr(nullptr, ast_as.expr());
	// attr_list に ast_as, expr, def を追加
	auto attr = elb_mgr().new_Attribute(ast_as, expr, def);
	attr_list.push_back(attr);
      }
      catch ( const ElbError& error ) {
	// エラー．たぶん expr() が constant_expression ではなかった．
	// でも無視する．
      }
    }
  }
  return attr_list;
}

END_NAMESPACE_YM_VERILOG
