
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

// @brief generate の Phase1 用の処理を登録する．
void
ItemGen::phase1_generate(
  const VlScope* parent,
  const AstItem& ast_item
)
{
  auto ptr = new Ph1_Generate(elaborator(), parent, ast_item);
  add_phase1func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph1_Generate
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph1_Generate::run()
{
  phase1_items(parent(), mAstItem.item_list());
  phase2_decl(parent(), mAstItem.declhead_list());
}

// @brief デバッグ用の名前を返す．
std::string
Ph1_Generate::name()
{
  std::ostringstream buf;
  buf << "Ph1_Generate::run( "
      << parent_str()
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
