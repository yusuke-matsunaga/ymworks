#ifndef PH3_NETDELAY_H
#define PH3_NETDELAY_H

/// @file Ph3_NetDelay.h
/// @brief Ph3_NetDelay のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_NetDelay Ph3_NetDelay.h "Ph3_NetDelay.h"
/// @brief net の遅延を作るファンクタクラス
//////////////////////////////////////////////////////////////////////
class Ph3_NetDelay :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph3_NetDelay(
    Elaborator& elab,         ///< [in] 生成器
    ElbDeclHead* net_head,    ///< [in] ネットのヘッダ
    const AstDelay& ast_delay ///< [in] パース木の遅延式定義
  ) : ElbFunc(elab),
      mHead{net_head},
      mAstDelay{ast_delay}
  {
  }

  /// @brief デストラクタ
  ~Ph3_NetDelay() = default;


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

  // ネットのヘッダ
  ElbDeclHead* mHead{nullptr};

  // パース木の遅延式定義
  AstDelay mAstDelay;

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_NETDELAY_H
