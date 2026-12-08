
/// @file ItemGen.cc
/// @brief ItemGen の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "ElbEnv.h"
#include "ElbFunc.h"
#include "ym/vl/AstItem.h"
#include "ym/vl/AstContAssign.h"
#include "elaborator/ElbParameter.h"
#include "elaborator/ElbProcess.h"
#include "elaborator/ElbExpr.h"
#include "elaborator/ElbPrimary.h"
#include "elaborator/ElbError.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief スコープに関係する要素を実体化する．
void
ItemGen::phase1_items(
  const VlScope* parent,
  const AstItemList& ast_item_list
)
{
  for ( auto ast_item: ast_item_list ) {
    try {
      phase1_item(parent, ast_item);
    }
    catch ( const ElbError& error ) {
      // 無視して処理を続ける．
    }
  }
}

// @brief スコープに関係する要素を実体化する．
void
ItemGen::phase1_item(
  const VlScope* parent,
  const AstItem& ast_item
)
{
  switch ( ast_item.type() ) {
  case AstItem::DefParam:
    // 実際には登録するだけ
    add_defparam(parent->parent_module(), ast_item);
    break;

  case AstItem::ContAssign:
    // phase3 で処理する．
    add_phase3func(phase3_cont_assign(parent, ast_item));
    break;

  case AstItem::Initial:
  case AstItem::Always:
    phase1_stmt(parent, ast_item.body());
    // 本体の生成は phase3 で処理する．
    add_phase3func(phase3_process(parent, ast_item));
    break;

  case AstItem::Task:
  case AstItem::Func:
    phase1_tf(parent, ast_item);
    break;

  case AstItem::GateInst:
    // 今すぐには処理できないのでキューに積む．
    add_phase2func(phase2_primhead(parent, ast_item));
    break;

  case AstItem::MuInst:
    phase1_muheader(parent, ast_item);
    break;

  case AstItem::Generate:
    // 実際にはキューに積まれるだけ
    add_phase1func(phase1_generate(parent, ast_item));
    break;

  case AstItem::GenBlock:
    phase1_genblock(parent, ast_item);
    break;

  case AstItem::GenIf:
    phase1_genif(parent, ast_item);
    break;

  case AstItem::GenCase:
    phase1_gencase(parent, ast_item);
    break;

  case AstItem::GenFor:
    phase1_genfor(parent, ast_item);
    break;

  case AstItem::SpecItem:
    // 未対応
    break;

  case AstItem::SpecPath:
    // 未対応
    break;

  default:
    throw std::logic_error{"ItemGen::phase1_item(): wrong ast_item.type()"};
    break;
  }
}

END_NAMESPACE_YM_VERILOG
