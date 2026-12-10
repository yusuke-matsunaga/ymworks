#ifndef PH3_NETASSIGN_H
#define PH3_NETASSIGN_H

/// @file Ph3_NetAssign.h
/// @brief Ph3_NetAssign のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_NetAssign Ph3_NetAssign.h "Ph3_NetAssign.h"
/// @brief net の初期値を作るファンクタクラス
//////////////////////////////////////////////////////////////////////
class Ph3_NetAssign :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph3_NetAssign(
    Elaborator& elab,           ///< [in] 生成器
    ElbDecl* net,               ///< [in] ネットのヘッダ
    const AstDeclItem& ast_item ///< [in] パース木の宣言要素定義
  ) : ElbFunc(elab),
      mNet{net},
      mAstItem{ast_item}
  {
  }

  /// @brief デストラクタ
  ~Ph3_NetAssign() = default;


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

  // ネット
  ElbDecl* mNet{nullptr};

  // パース木の宣言要素定義
  AstDeclItem mAstItem;

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_NETASSIGN_H
