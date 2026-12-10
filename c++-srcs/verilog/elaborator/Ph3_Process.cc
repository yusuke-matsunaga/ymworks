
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

// @brief process の Phase3 用の処理を登録する．
void
ItemGen::phase3_process(
  const VlScope* parent,
  const AstItem& ast_item
)
{
  auto ptr = new Ph3_Process(elaborator(), parent, ast_item);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_Process
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_Process::run()
{
  try {
    auto process = elb_mgr().new_Process(parent(), mAstItem);

    ElbEnv env;
    auto body = instantiate_stmt(parent(), process, env,
				 mAstItem.body());
    process->set_stmt(body);
  }
  catch ( const ElbError& error ) {
    // 無視して処理を続ける．
  }
}

// @brief デバッグ用の名前を返す．
std::string
Ph3_Process::name()
{
  std::ostringstream buf;
  buf << "Ph3_Process::run( "
      << parent_str()
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
