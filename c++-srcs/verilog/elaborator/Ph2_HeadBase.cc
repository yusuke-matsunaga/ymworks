
/// @file Ph2_HeadBase.cc
/// @brief Ph2_HeadBase の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "Ph2_HeadBase.h"
#include "elaborator/ElbError.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス Ph2_HeadBase
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph2_HeadBase::run()
{
  // ヘッダを作る．
  auto head = gen_head();
  // 個々のインスタンスを作る．
  for ( auto ast_inst: ast_item().inst_list() ) {
    try {
      // 名前が重複していないかチェックする．
      check_name(parent(), ast_inst.name(), ast_inst.file_region());
      // インスタンスのポート数のチェックを行う．
      check_inst(ast_inst);
      // インスタンスを作る．
      instantiate_inst(ast_inst, head);
    }
    catch ( const ElbError& error ) {
      // 無視して処理を続ける．
    }
  }
}

// @brief instance 生成の共通処理
void
Ph2_HeadBase::instantiate_inst(
  const AstInst& ast_inst,
  ElbPrimHead* prim_head
)
{
  auto ast_range = ast_inst.range();
  if ( ast_range.is_valid() ) {
    // 配列の場合
    auto range = evaluate_range(parent(), ast_range);
    auto prim_array = elb_mgr().new_PrimitiveArray(prim_head, ast_inst,
						   ast_range, range);

    // attribute instance の生成
    auto attr_list = attribute_list(mAstItem);
    elb_mgr().reg_attr(prim_array, attr_list);

    log_mgr().info_prim_array(__FILE__, __LINE__,
			      prim_array);
    add_phase3func(phase3_prim_array(prim_array, ast_inst));
  }
  else {
    // 単一の要素の場合
    auto prim = elb_mgr().new_Primitive(prim_head, ast_inst);

    // attribute instance の生成
    auto attr_list = attribute_list(mAstItem);
    elb_mgr().reg_attr(prim, attr_list);

    log_mgr().info_primitive(__FILE__, __LINE__,
			     prim);
    add_phase3func(phase3_primitive(prim, ast_inst));
  }
}

END_NAMESPACE_YM_VERILOG
