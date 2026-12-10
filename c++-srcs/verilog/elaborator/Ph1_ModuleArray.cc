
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

// @brief module array の Phase1 用の処理を登録する．
void
ItemGen::phase1_module_array(
  const VlScope* parent,
  const AstModule& ast_module,
  const AstItem& ast_item,
  const AstInst& ast_inst
)
{
  auto ptr = new Ph1_ModuleArray(elaborator(), parent,
				 ast_module, ast_item, ast_inst);
  add_phase1func(std::unique_ptr<ElbFunc>{ptr});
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
  auto range = evaluate_range(parent(), ast_range);
  auto module_array = elb_mgr().new_ModuleArray(parent(), mAstModule,
						mAstItem, mAstInst,
						ast_range, range);

  log_mgr().info_module_array(__FILE__, __LINE__,
			      mAstItem,
			      mAstInst,
			      range);

  phase3_module_array(module_array, mAstModule, mAstInst);

  // パラメータ割り当て式の生成
  auto param_con_list = gen_param_con_list(parent(), mAstItem);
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

// @brief デバッグ用の名前を返す．
std::string
Ph1_ModuleArray::name()
{
  std::ostringstream buf;
  buf << "Ph1_ModelArray::run( "
      << parent_str()
      << ", "
      << mAstItem.name()
      << ", "
      << mAstInst.name()
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
