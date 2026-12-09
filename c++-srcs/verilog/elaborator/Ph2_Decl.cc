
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


BEGIN_NONAMESPACE

const int debug = 0;
#define dout std::cerr

END_NONAMESPACE

//////////////////////////////////////////////////////////////////////
// クラス Ph2_Decl
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph2_Decl::run()
{
  if ( debug ) {
    dout << std::endl
	 << "Ph2_Decl( "
	 << mParent->full_name()
	 << " ["
	 << std::hex << reinterpret_cast<PtrIntType>(mParent) << std::dec
	 << "] )" << std::endl;
  }

  instantiate_decl(mParent, mAstDeclList);

  if ( debug ) {
    dout << "Ph2_Decl end" << std::endl
	 << std::endl;
  }
}

END_NAMESPACE_YM_VERILOG
