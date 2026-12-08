
/// @file Ph1_ModuleArray.cc
/// @brief Ph1_ModuleArray の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "ElbParamCon.h"
#include "Ph1_ModuleArray.h"
#include "elaborator/ElbModuleArray.h"
#include "elaborator/ElbModule.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief Ph1_ModuleArray を作る．
std::unique_ptr<ElbFunc>
ItemGen::phase1_module_array(
  const VlScope* parent,
  const AstModule& ast_module,
  const AstItem& ast_item,
  const AstInst& ast_inst
)
{
  auto ptr = new Ph1_ModuleArray(elaborator(), parent,
				 ast_module, ast_item, ast_inst);
  return std::unique_ptr<ElbFunc>{ptr};
}


//////////////////////////////////////////////////////////////////////
// クラス Ph1_ModuleArray
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph1_ModuleArray::run()
{
  auto defname = mAstItem.name();

  auto name = mAstInst.name();
  auto ast_range = mAstInst.range();

  auto range = evaluate_range(mParent, ast_range);
  auto module_array = elb_mgr().new_ModuleArray(mParent, mAstModule,
						mAstItem, mAstInst,
						ast_range, range);

  log_mgr().info_module_array(__FILE__, __LINE__,
			      mAstItem,
			      mAstInst,
			      range);

  add_phase3func(phase3_module_array(module_array, mAstModule, mAstInst));

  // パラメータ割り当て式の生成
  auto param_con_list = gen_param_con_list(mParent, mAstItem);
  SizeType n = module_array->elem_num();
  auto attr_list = attribute_list(mAstModule, mAstItem);
  for ( SizeType i = 0; i < n; ++ i ) {
    auto module = module_array->elem(i);
    log_mgr().info_module(__FILE__, __LINE__, module);

    // モジュール要素を作る．
    phase1_module_item(module, mAstModule, param_con_list);
    // attribute instance の登録
    elb_mgr().reg_attr(module, attr_list);
  }
}

END_NAMESPACE_YM_VERILOG
