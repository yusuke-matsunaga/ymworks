
/// @file Ph1_Generate.cc
/// @brief Ph1_Generate の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "Ph1_Generate.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief Ph1_Generate を作る．
std::unique_ptr<ElbFunc>
ItemGen::phase1_generate(
  const VlScope* parent,
  const AstItem& ast_item
)
{
  auto ptr = new Ph1_Generate(elaborator(), parent, ast_item);
  return std::unique_ptr<ElbFunc>{ptr};
}


//////////////////////////////////////////////////////////////////////
// クラス Ph1_Generate
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph1_Generate::run()
{
  phase1_items(mParent, mAstItem.item_list());
  add_phase2func(phase2_decl(mParent, mAstItem.declhead_list()));
}

END_NAMESPACE_YM_VERILOG
