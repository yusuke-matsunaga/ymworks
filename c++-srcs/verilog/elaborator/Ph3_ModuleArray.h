#ifndef PH3_MODULEARRAY_H
#define PH3_MODULEARRAY_H

/// @file Ph3_ModuleArray.h
/// @brief Ph3_ModuleArray のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "Ph3_Link.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_ModuleArray Ph3_ModuleArray.h "Ph3_ModuleArray.h"
/// @brief module array の接続関係を作るファンクタ
//////////////////////////////////////////////////////////////////////
class Ph3_ModuleArray :
  public Ph3_Link
{
public:

  /// @brief コンストラクタ
  Ph3_ModuleArray(
    Elaborator& elab,             ///< [in] 生成器
    ElbModuleArray* module_array, ///< [in] モジュール配列
    const AstModule& ast_module,  ///< [in] モジュール定義
    const AstInst& ast_inst       ///< [in] インスタンス定義
  ) : Ph3_Link(elab, ast_inst),
      mModuleArray{module_array},
      mAstModule{ast_module}
  {
  }

  /// @brief デストラクタ
  ~Ph3_ModuleArray() = default;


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

  /// @brief module array のポートの結合を行う．
  void
  link_port(
    const VlPort* port,      ///< [in] ポート
    const AstExpr& ast_expr, ///< [in] 接続する式
    bool conn_by_name        ///< [in] 名前による結合の場合 true にする．
  );

  /// @brief デバッグ用の名前を返す．
  std::string
  name() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // モジュール配列
  ElbModuleArray* mModuleArray{nullptr};

  // パース木のモジュール定義
  AstModule mAstModule;

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_MODULEARRAY_H
