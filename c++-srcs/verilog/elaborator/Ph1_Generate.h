#ifndef PH1_GENERATE_H
#define PH1_GENERATE_H

/// @file Ph1_Generate.h
/// @brief Ph1_Generate のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph1_Generate Ph1_Generate.h "Ph1_Generate.h"
/// @brief generate 文の Phase1 用ファンクタ
//////////////////////////////////////////////////////////////////////
class Ph1_Generate :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph1_Generate(
    Elaborator& elab,       ///< [in] 生成器
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  ) : ElbFunc(elab),
      mParent{parent},
      mAstItem{ast_item}
  {
  }

  /// @brief デストラクタ
  ~Ph1_Generate() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // 外部インターフェイス
  //////////////////////////////////////////////////////////////////////

  /// @brief 処理を行う．
  void
  run() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 親のスコープ
  const VlScope* mParent{nullptr};

  // パース木の要素定義
  AstItem mAstItem;

};

END_NAMESPACE_YM_VERILOG

#endif // PH1_GENERATE_H
