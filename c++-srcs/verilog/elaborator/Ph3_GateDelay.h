#ifndef PH3_GATEDELAY_H
#define PH3_GATEDELAY_H

/// @file Ph3_GateDelay.h
/// @brief Ph3_GateDelay のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_GateDelay Ph3_GateDelay.h "Ph3_GateDelay.h"
/// @brief primitive 用の遅延時間を作るファンクタクラス
//////////////////////////////////////////////////////////////////////
class Ph3_GateDelay :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph3_GateDelay(
    Elaborator& elab,         ///< [in] 生成器
    ElbPrimHead* prim_head,   ///< [in] ゲートプリミティブのヘッダ
    const AstDelay& ast_delay ///< [in] パース木の遅延式
  ) : ElbFunc(elab),
      mPrimHead{prim_head},
      mAstDelay{ast_delay}
  {
  }

  /// @brief デストラクタ
  ~Ph3_GateDelay() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // 外部インターフェイス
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

  /// ゲートプリミティブのヘッダ
  ElbPrimHead* mPrimHead{nullptr};

  // パース木の遅延式
  AstDelay mAstDelay;

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_GATEDELAY_H
