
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

// @brief net の初期値の Phase3 用の処理を登録する．
void
DeclGen::phase3_net_assign(
  ElbDecl* net,
  const AstDeclItem& ast_item
)
{
  auto ptr = new Ph3_NetAssign(elaborator(), net, ast_item);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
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
  auto primary = elb_mgr().new_Primary(loc, mNet);
  auto lhs = VlNetLhs(primary);
  auto ca = elb_mgr().new_ContAssign(vl_module, loc, lhs, rhs);
}

// @brief デバッグ用の名前を返す．
std::string
Ph3_NetAssign::name()
{
  std::ostringstream buf;
  buf << "Ph3_NetAssign::run( "
      << mNet->full_name()
      << " ["
      << std::hex << reinterpret_cast<PtrIntType>(mNet) << std::dec
      << "]"
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
