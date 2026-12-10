
/// @file Ph3_NetDelay.cc
/// @brief Ph3_NetDelay の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "DeclGen.h"
#include "Ph3_NetDelay.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス DeclGen
//////////////////////////////////////////////////////////////////////

// @brief net の遅延の の Phase3 用の処理を登録する．
void
DeclGen::phase3_net_delay(
  ElbDeclHead* net_head,
  const AstDelay& ast_delay
)
{
  auto ptr = new Ph3_NetDelay(elaborator(), net_head, ast_delay);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_NetDelay
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_NetDelay::run()
{
  auto scope = mHead->parent_scope();
  auto delay = instantiate_delay(scope, mAstDelay);
  mHead->set_delay(delay);
}

// @brief デバッグ用の名前を返す．
std::string
Ph3_NetDelay::name()
{
  auto parent = mHead->parent_scope();
  std::ostringstream buf;
  buf << "Ph3_NetDelay::run( "
      << parent->full_name()
      << " ["
      << std::hex << reinterpret_cast<PtrIntType>(parent) << std::dec
      << "]"
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
