
/// @file Ph3_GateDelay.cc
/// @brief Ph3_GateDelay の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "Ph2_PrimHead.h"
#include "Ph3_GateDelay.h"
#include "elaborator/ElbPrimitive.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス Ph2_PrimHead
//////////////////////////////////////////////////////////////////////

// @brief gate delay の Phase3 用の処理を登録する．
void
Ph2_PrimHead::phase3_gate_delay(
  ElbPrimHead* prim_head,
  const AstDelay& ast_delay
)
{
  auto ptr = new Ph3_GateDelay(elaborator(), prim_head, ast_delay);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_GateDelay
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_GateDelay::run()
{
  auto parent = mPrimHead->parent_scope();
  auto delay = instantiate_delay(parent, mAstDelay);
  mPrimHead->set_delay(delay);
}

// @brief デバッグ用の名前を返す．
std::string
Ph3_GateDelay::name()
{
  std::ostringstream buf;
  auto parent = mPrimHead->parent_scope();
  buf << "Ph3_GateDelay::run( "
      << parent->full_name()
      << " ["
      << std::hex << reinterpret_cast<PtrIntType>(parent) << std::dec
      << "]"
      << ", "
      << mPrimHead->def_name()
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
