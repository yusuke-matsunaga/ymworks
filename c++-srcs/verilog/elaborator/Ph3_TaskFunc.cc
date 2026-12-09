
/// @file Ph3_TaskFunc.cc
/// @brief Ph3_TaskFunc の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "Ph3_TaskFunc.h"
#include "ElbEnv.h"
#include "elaborator/ElbTaskFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

BEGIN_NONAMESPACE

const int debug = 0;
#define dout std::cerr

END_NONAMESPACE

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief task/function の Phase3 用の処理を登録する．
void
ItemGen::phase3_taskfunc(
  ElbTaskFunc* taskfunc,
  const AstItem& ast_item
)
{
  auto ptr = new Ph3_TaskFunc(elaborator(), taskfunc, ast_item);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_TaskFunc
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_TaskFunc::run()
{
  if ( debug ) {
    dout << std::endl
	 << "phase3_tf( "
	 << mTaskFunc->full_name()
	 << " ["
	 << std::hex << reinterpret_cast<PtrIntType>(mTaskFunc) << std::dec
	 << "] )" << std::endl
	 << std::endl;
  }

  // 本体のステートメントの生成
  ElbTfEnv env(mTaskFunc);
  auto ast_body = mAstItem.body();
  auto body = instantiate_stmt(mTaskFunc, nullptr, env, ast_body);
  if ( body ) {
    mTaskFunc->set_stmt(body);
  }

  if ( debug ) {
    dout << "phase3_tf end" << std::endl
	 << std::endl;
  }
}

END_NAMESPACE_YM_VERILOG
