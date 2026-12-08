#ifndef DEFPARAMOVERRIDE_H
#define DEFPARAMOVERRIDE_H

/// @file DefParamOverride.h
/// @brief DefParamOverride のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbProxy.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class DefParamOverride DefParamOverride.h "DefParamOverride.h"
/// @brief defparam override を行うファンクタ
//////////////////////////////////////////////////////////////////////
class DefParamOverride :
  public ElbProxy
{
public:

  /// @brief コンストラクタ
  DefParamOverride(
    Elaborator& elab,               ///< [in] 生成器
    const VlModule* module,         ///< [in] 対象のモジュール
    const AstItem& ast_item,        ///< [in] パース木の要素定義(defparam文のヘッダ)
    const AstDefParam& ast_defparam ///< [in] パース木のdefparam定義
  ) : ElbProxy(elab),
      mModule{module},
      mAstItem{ast_item},
      mAstDefParam{ast_defparam}
  {
  }

  /// @brief デストラクタ
  ~DefParamOverride() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // 外部インターフェイス
  //////////////////////////////////////////////////////////////////////

  /// @brief 処理を行う．
  bool
  run(
    const VlScope* ulimit ///< [in] スコープの上界
  );

  /// @brief パース木の defparam 定義を返す．
  const AstDefParam&
  ast_defparam() const
  {
    return mAstDefParam;
  }


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 対象のモジュール
  const VlModule* mModule;

  // パース木の defparam ヘッダ
  AstItem mAstItem;

  // パース木の defparam 定義
  AstDefParam mAstDefParam;

};

END_NAMESPACE_YM_VERILOG

#endif // DEFPARAMOVERRIDE_H
