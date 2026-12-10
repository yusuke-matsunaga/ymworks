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

  /// @brief デバッグ用の名前を返す．
  virtual
  std::string
  name() = 0;

};


//////////////////////////////////////////////////////////////////////
/// @class ElbFunc1 ElbFunc1.h "ElbFunc1.h"
/// @brief 親のスコープを持つ ElbFunc の派生クラス
///
/// ネーミングセンス最低
//////////////////////////////////////////////////////////////////////
class ElbFunc1 :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  ElbFunc1(
    Elaborator& elab,     ///< [in] 生成器
    const VlScope* parent ///< [in] 親のスコープ
  ) : ElbFunc(elab),
      mParent{parent}
  {
  }

  /// @brief デストラクタ
  ~ElbFunc1() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // 外部インターフェイス
  //////////////////////////////////////////////////////////////////////

  /// @brief 親のスコープを返す．
  const VlScope*
  parent() const
  {
    return mParent;
  }

  /// @brief 親のスコープを表す文字列を返す．
  ///
  /// name() 内で用いる．
  std::string
  parent_str() const
  {
    return obj_str(mParent);
  }


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 親のスコープ
  const VlScope* mParent{nullptr};

};

END_NAMESPACE_YM_VERILOG

#endif // ELBFUNC_H
