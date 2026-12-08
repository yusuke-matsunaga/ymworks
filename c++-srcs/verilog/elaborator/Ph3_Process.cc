
/// @file Ph3_Process.cc
/// @brief Ph3_Process の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "Ph3_Process.h"
#include "ElbEnv.h"
#include "elaborator/ElbProcess.h"
#include "elaborator/ElbError.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief Ph3_Process 生成用のファンクタを作る．
std::unique_ptr<ElbFunc>
ItemGen::phase3_process(
  const VlScope* parent,
  const AstItem& ast_item
)
{
  auto ptr = new Ph3_Process(elaborator(), parent, ast_item);
  return std::unique_ptr<ElbFunc>{ptr};
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_Process
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_Process::run()
{
  try {
    auto process = elb_mgr().new_Process(mParent, mAstItem);

    ElbEnv env;
    auto body = instantiate_stmt(mParent, process, env,
				 mAstItem.body());
    process->set_stmt(body);
  }
  catch ( const ElbError& error ) {
    // 無視して処理を続ける．
  }
}

END_NAMESPACE_YM_VERILOG
