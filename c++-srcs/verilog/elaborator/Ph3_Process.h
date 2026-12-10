#ifndef PH3_PROCESS_H
#define PH3_PROCESS_H

/// @file Ph3_Process.h
/// @brief Ph3_Process のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_Process Ph3_Process.h "Ph3_Process.h"
/// @brief process を生成するファンクタクラス
//////////////////////////////////////////////////////////////////////
class Ph3_Process :
  public ElbFunc1
{
public:

  /// @brief コンストラクタ
  Ph3_Process(
    Elaborator& elab,       ///< [in] 生成器
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  ) : ElbFunc1(elab, parent),
      mAstItem{ast_item}
  {
  }

  /// @brief デストラクタ
  ~Ph3_Process() = default;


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

  /// @brief デバッグ用の名前を返す．
  std::string
  name() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // パース木の要素
  AstItem mAstItem;

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_PROCESS_H
