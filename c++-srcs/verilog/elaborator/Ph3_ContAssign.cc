
/// @file Ph3_ContAssign.cc
/// @brief Ph3_ContAssign の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "Ph3_ContAssign.h"
#include "ym/vl/AstItem.h"
#include "ym/vl/AstContAssign.h"
#include "ElbEnv.h"
#include "elaborator/ElbError.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief continuous assignment の Phase3 用の処理を登録する．
void
ItemGen::phase3_cont_assign(
  const VlScope* parent,
  const AstItem& ast_item
)
{
  auto ptr = new Ph3_ContAssign(elaborator(), parent, ast_item);
  add_phase3func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph3_ContAssign
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph3_ContAssign::run()
{
  // delay の実体化でエラーが置きても nullptr になっているだけで処理を続ける．
  // エラーメッセージは出力されている．
  auto module = parent()->parent_module();
  auto ast_delay = mHead.delay();
  auto delay = instantiate_delay(parent(), ast_delay);
  auto ca_head = elb_mgr().new_CaHead(module, mHead, delay);

  for ( auto ast_contassign: mHead.contassign_list() ) {
    try {
      instantiate_cont_assign(ast_contassign, ca_head);
    }
    catch ( const ElbError& error ) {
      // 無視して処理を続ける．
    }
  }
}

// @brief continous assignment に関連した式の名前解決を行う．
void
Ph3_ContAssign::instantiate_cont_assign(
  const AstContAssign& ast_contassign,
  ElbCaHead* ca_head
)
{
  ElbEnv env;

  // 左辺式の生成
  auto ast_lhs = ast_contassign.lhs();
  auto lhs = instantiate_net_lhs(parent(), ast_lhs);

  // 右辺式の生成
  auto ast_rhs = ast_contassign.rhs();
  auto value_type = lhs->value_type();
  auto rhs = instantiate_rhs(parent(), env, ast_rhs, value_type);

  auto loc = ast_contassign.file_region();
  auto ca = elb_mgr().new_ContAssign(ca_head, loc, lhs, rhs);
  log_mgr().info_contassign(__FILE__, __LINE__, ca);
}

// @brief デバッグ用の名前を返す．
std::string
Ph3_ContAssign::name()
{
  std::ostringstream buf;
  buf << "Ph3_Contassign::run( "
      << parent_str()
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
