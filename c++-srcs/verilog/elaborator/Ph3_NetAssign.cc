
/// @file Ph3_NetAssign.cc
/// @brief Ph3_NetAssign の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "DeclGen.h"
#include "Ph3_NetAssign.h"
#include "elaborator/ElbDecl.h"
#include "ElbEnv.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス DeclGen
//////////////////////////////////////////////////////////////////////

// @brief Ph3_NetAssign を作る．
std::unique_ptr<ElbFunc>
DeclGen::phase3_net_assign(
  ElbDecl* net,
  const AstDeclItem& ast_item
)
{
  auto ptr = new Ph3_NetAssign(elaborator(), net, ast_item);
  return std::unique_ptr<ElbFunc>{ptr};
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_NetAssign
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_NetAssign::run()
{
  // 左辺が net の代入文を作る．
  auto scope = mNet->parent_scope();
  auto ast_init = mAstItem.init_value();
  auto value_type = mNet->value_type();
  auto rhs = instantiate_rhs(scope, ElbEnv(), ast_init, value_type);
  if ( rhs == nullptr ) {
    return;
  }

  mNet->set_init(rhs);

  // 対応する continuous assign 文を作る．
  auto vl_module = scope->parent_module();
  auto loc = mAstItem.file_region();
  auto lhs = elb_mgr().new_Primary(loc, mNet);
  auto ca = elb_mgr().new_ContAssign(vl_module, loc, lhs, rhs);
}

END_NAMESPACE_YM_VERILOG
