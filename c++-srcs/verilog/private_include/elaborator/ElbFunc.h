#ifndef ELBFUNC_H
#define ELBFUNC_H

/// @file ElbFunc.h
/// @brief ElbFunc のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbProxy.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class ElbFunc ElbFunc.h "ElbFunc.h"
/// @brief Elaborator 中で用いるファンクタクラス
//////////////////////////////////////////////////////////////////////
class ElbFunc :
  public ElbProxy
{
public:

  /// @brief コンストラクタ
  ElbFunc(
    Elaborator& elab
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
