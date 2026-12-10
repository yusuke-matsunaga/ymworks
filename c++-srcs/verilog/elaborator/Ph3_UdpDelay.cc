
/// @file Ph3_UdpDelay.cc
/// @brief Ph3_UdpDelay の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "Ph2_UdpHead.h"
#include "Ph3_UdpDelay.h"
#include "elaborator/ElbPrimitive.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス Ph2_UdpHead
//////////////////////////////////////////////////////////////////////

// @brief UDP インスタンスの遅延値の Phase3 用の処理を登録する．
void
Ph2_UdpHead::phase3_udp_delay(
  ElbPrimHead* prim_head,
  const AstItem& ast_item
)
{
  auto ptr = new Ph3_UdpDelay(elaborator(), prim_head, ast_item);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_UdpDelay
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_UdpDelay::run()
{
  auto parent = mPrimHead->parent_scope();
  auto param_size = mAstItem.paramassign_list().size();
  auto ast_delay = mAstItem.delay();
  auto delay = instantiate_delay(parent, ast_delay);
  if ( delay == nullptr && param_size == 1 ) {
    // ordered_param_list が実は遅延式だった．
    delay = instantiate_delay(parent, mAstItem);
  }
  if ( delay != nullptr ) {
    mPrimHead->set_delay(delay);
  }
}

// @brief デバッグ用の名前を返す．
std::string
Ph3_UdpDelay::name()
{
  auto parent = mPrimHead->parent_scope();
  std::ostringstream buf;
  buf << "Ph3_UdpDelay::run( "
      << parent->full_name()
      << " ["
      << std::hex << reinterpret_cast<PtrIntType>(parent) << std::dec
      << "]"
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
