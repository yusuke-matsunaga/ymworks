
/// @file Ph2_TaskFunc.cc
/// @brief Ph2_TaskFunc の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "Ph2_TaskFunc.h"
#include "elaborator/ElbTaskFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief task/function の Phase2 用の処理を登録する．
void
ItemGen::phase2_taskfunc(
  ElbTaskFunc* taskfunc,
  const AstItem& ast_item
)
{
  auto ptr = new Ph2_TaskFunc(elaborator(), taskfunc, ast_item);
  add_phase2func(std::unique_ptr<ElbFunc>{ptr});
}


BEGIN_NONAMESPACE

const int debug = 0;
#define dout std::cerr

END_NONAMESPACE

//////////////////////////////////////////////////////////////////////
// クラス Ph2_TaskFunc
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
void
Ph2_TaskFunc::run()
{
  if ( debug ) {
    dout << std::endl
	 << "phase2_tf( "
	 << mTaskFunc->full_name()
	 << " ["
	 << std::hex << reinterpret_cast<PtrIntType>(mTaskFunc) << std::dec
	 << "] )" << std::endl
	 << std::endl;
  }

  // 宣言要素の生成
  instantiate_decl(mTaskFunc, mAstItem.declhead_list());

  // 入出力の生成
  instantiate_iodecl(mTaskFunc, mAstItem.iohead_list());

  if ( mTaskFunc->type() == VpiObjType::Function ) {
    // 関数名と同名の変数の生成
    int left_val = mTaskFunc->left_range_val();
    int right_val = mTaskFunc->right_range_val();
    RangeVal range{left_val, right_val};
    auto head = (ElbDeclHead*)nullptr;
    if ( mTaskFunc->has_range() ) {
      head = elb_mgr().new_DeclHead(mTaskFunc, mAstItem,
				    mAstItem.range(), range);
    }
    else {
      head = elb_mgr().new_DeclHead(mTaskFunc, mAstItem);
    }
    if ( head == nullptr ) {
      throw std::logic_error{"head == nullptr"};
    }

    int tag{ (mAstItem.data_type() == VpiVarType::None) ? vpiReg : vpiVariables };
    auto decl = elb_mgr().new_Decl(tag, head, mAstItem);

    mTaskFunc->set_ovar(decl);
  }

  if ( debug ) {
    dout << "phase2_tf end" << std::endl
	 << std::endl;
  }
}

END_NAMESPACE_YM_VERILOG
