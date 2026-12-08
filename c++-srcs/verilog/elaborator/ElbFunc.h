#ifndef ELBFUNC_H
#define ELBFUNC_H

/// @file ElbFunc.h
/// @brief ElbFunc のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ElbProxy.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class ElbFunc ElbFunc.h "ElbFunc.h"
/// @brief Elaborator で用いられる生成関数
///
/// Verilog-HDL の elaboration では階層構造の構築を行って名前解決を
/// しないと実体化できないのであとで実行する関数を登録しておく必要
/// がある．
/// このクラスはその関数を表すファンクタとして用いられる．
//////////////////////////////////////////////////////////////////////
class ElbFunc :
  public ElbProxy
{
public:

  /// @brief コンストラクタ
  ElbFunc(
    Elaborator& elab ///< [in] 生成器
  ) : ElbProxy(elab)
  {
  }

  /// @brief デストラクタ
  virtual
  ~ElbFunc() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // 外部インターフェイス
  //////////////////////////////////////////////////////////////////////

  /// @brief 処理を行う．
  virtual
  void
  run() = 0;

};

END_NAMESPACE_YM_VERILOG

#endif // ELBFUNC_H
