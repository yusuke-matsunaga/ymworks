#ifndef PH3_CONTASSIGN_H
#define PH3_CONTASSIGN_H

/// @file Ph3_ContAssign.h
/// @brief Ph3_ContAssign のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ym/vl/Ast.h"
#include "ym/clib.h"
#include "ElbFunc.h"
#include "elaborator/ElbFwd.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_ContAssign Ph3_ContAssign.h "Ph3_ContAssign.h"
/// @brief continuous assignment を生成するクラス
//////////////////////////////////////////////////////////////////////
class Ph3_ContAssign :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph3_ContAssign(
    Elaborator& elab,       ///< [in] 生成器
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_head ///< [in] パース木の continuous assignment ヘッダ
  ) : ElbFunc(elab),
      mParent{parent},
      mHead{ast_head}
  {
  }

  /// @brief デストラクタ
  ~Ph3_ContAssign() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // ElbFunc の仮想関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 処理を行う．
  void
  run() override;


private:
  //////////////////////////////////////////////////////////////////////
  // 内部で用いられる関数
  //////////////////////////////////////////////////////////////////////

  /// @brief continous assignment に関連した式の名前解決を行う．
  void
  instantiate_cont_assign(
    const AstContAssign& ast_contassign, ///< [in] パース木の定義
    ElbCaHead* ca_head                   ///< [in] ヘッダ
  );


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 親のスコープ
  const VlScope* mParent{nullptr};

  // パース木のヘッダ
  AstItem mHead;

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_CONTASSIGN_H
