
/// @file Ph2_Decl.cc
/// @brief Ph2_Decl の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ElbProxy.h"
#include "Ph2_Decl.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ElbProxy
//////////////////////////////////////////////////////////////////////

// @brief 宣言要素の の Phase2 用の処理を登録する．
void
ElbProxy::phase2_decl(
  const VlScope* parent,
  const AstDeclHeadList& ast_decl_list
)
{
  auto ptr = new Ph2_Decl(elaborator(), parent, ast_decl_list);
  add_phase2func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph2_Decl
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph2_Decl::run()
{
  instantiate_decl(parent(), mAstDeclList);
}

// @brief デバッグ用の名前を返す．
std::string
Ph2_Decl::name()
{
  std::ostringstream buf;
  buf << "Ph2_Decl::run( "
      << parent_str()
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
