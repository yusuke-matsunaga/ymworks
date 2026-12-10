#ifndef PH3_UDPDELAY_H
#define PH3_UDPDELAY_H

/// @file Ph3_UdpDelay.h
/// @brief Ph3_UdpDelay のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_UdpDelay Ph3_UdpDelay.h "Ph3_UdpDelay.h"
/// @brief UDP 用の遅延時間を作るファンクタクラス
//////////////////////////////////////////////////////////////////////
class Ph3_UdpDelay :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph3_UdpDelay(
    Elaborator& elab,       ///< [in] 生成器
    ElbPrimHead* prim_head, ///< [in] ゲートプリミティブのヘッダ
    const AstItem& ast_item ///< [in] パース木のインスタンス定義ヘッダ
  ) : ElbFunc(elab),
      mPrimHead{prim_head},
      mAstItem{ast_item}
  {
  }

  /// @brief デストラクタ
  ~Ph3_UdpDelay() = default;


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

  // パース木のインスタンス定義ヘッダ
  AstItem mAstItem;

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_UDPDELAY_H
