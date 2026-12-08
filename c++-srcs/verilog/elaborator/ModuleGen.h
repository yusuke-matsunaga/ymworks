#ifndef MODULEGEN_H
#define MODULEGEN_H

/// @file ModuleGen.h
/// @brief ModuleGen のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ym/vl/Ast.h"
#include "elaborator/ElbPrimary.h"
#include "ElbProxy.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class ModuleGen ModuleGen.h "ModuleGen.h"
/// @brief ElbModule を生成するクラス
//////////////////////////////////////////////////////////////////////
class ModuleGen :
  public ElbProxy
{
public:

  /// @brief コンストラクタ
  ModuleGen(
    Elaborator& elab ///< [in] 生成器
  ) : ElbProxy(elab)
  {
  }

  /// @brief デストラクタ
  ~ModuleGen() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // ModuleGen の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief top module のインスタンス化を行う．
  void
  phase1_topmodule(
    const VlScope* toplevel,    ///< [in] トップレベルのスコープ
    const AstModule& ast_module ///< [in] モジュール定義
  );

  /// @brief module の中身のうちスコープに関係するインスタンス化を行う．
  void
  phase1_module_item(
    ElbModule* module,                       ///< [in] モジュール
    const AstModule& ast_module,             ///< [in] モジュール定義
    const std::vector<ElbParamCon>& param_con_list ///< [in] パラメータ割り当ての情報
  );


private:
  //////////////////////////////////////////////////////////////////////
  // 下請け関数
  //////////////////////////////////////////////////////////////////////

  /// @brief Ph2_Module を作る．
  std::unique_ptr<ElbFunc>
  ph2_module(
    ElbModule* module,          ///< [in] モジュール
    const AstModule& ast_module ///< [in] モジュール定義
  );

};

END_NAMESPACE_YM_VERILOG

#endif // MODULEGEN_H
