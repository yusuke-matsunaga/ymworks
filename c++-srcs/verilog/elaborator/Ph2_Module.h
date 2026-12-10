#ifndef PH2_MODULE_H
#define PH2_MODULE_H

/// @file Ph2_Module.h
/// @brief Ph2_Module のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph2_Module Ph2_Module.h "Ph2_Module.h"
/// @brief module の Phaes2 用ファンクタ
//////////////////////////////////////////////////////////////////////
class Ph2_Module :
  public ElbFunc
{
public:

  /// @brief ポート参照式の生成結果
  struct PortRefOut {
    ElbPrimary primary; ///< プライマリ
    VpiDir dir;         ///< 方向
  };


public:

  /// @brief コンストラクタ
  Ph2_Module(
    Elaborator& elab,           ///< [in] 生成器
    ElbModule* module,          ///< [in] モジュール
    const AstModule& ast_module ///< [in] パース木のモジュール定義
  ) : ElbFunc(elab),
      mModule{module},
      mAstModule{ast_module}
  {
  }

  /// @brief デストラクタ
  ~Ph2_Module() = default;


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

  /// @brief port の生成を行う．
  void
  instantiate_ports(
    const AstPortList& ast_port_list ///< [in] ポート定義のリスト
  );

  /// @brief ポート参照式の生成を行う．
  PortRefOut
  instantiate_portref(
    const AstExpr& ast_portref ///< [in] パース木の portref 定義
  );

  /// @brief ポート参照式のビット/部分選択子を作る．
  ElbSelecter
  instantiate_selecter(
    const AstExpr& ast_expr, ///< [in] ポート参照式
    const VlDecl* decl       ///< [in] 対象の宣言要素
  );

  /// @brief port の生成を行う(Verilog2001用)．
  void
  instantiate_ports(
    const AstIOHeadList& ast_iohead_list ///< [in] IO宣言のリスト
  );

  /// @brief デバッグ用の名前を返す．
  std::string
  name() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // モジュール
  ElbModule* mModule{nullptr};

  // パース木のモジュール定義
  AstModule mAstModule;

};

END_NAMESPACE_YM_VERILOG

#endif // PH2_MODULE_H
