#ifndef PH1_MODULEARRAY_H
#define PH1_MODULEARRAY_H

/// @file Ph1_ModuleArray.h
/// @brief Ph1_ModuleArray のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph1_ModuleArray Ph1_ModuleArray.h "Ph1_ModuleArray.h"
/// @brief module array の Phase1 用ファンクタ
//////////////////////////////////////////////////////////////////////
class Ph1_ModuleArray :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph1_ModuleArray(
    Elaborator& elab,            ///< [in] 生成器
    const VlScope* parent,       ///< [in] 親のスコープ
    const AstModule& ast_module, ///< [in] モジュール定義
    const AstItem& ast_head,     ///< [in] ヘッダ
    const AstInst& ast_inst      ///< [in] インスタンス定義
  ) : ElbFunc(elab),
      mParent{parent},
      mAstModule{ast_module},
      mAstItem{ast_head},
      mAstInst{ast_inst}
  {
  }

  /// @brief デストラクタ
  ~Ph1_ModuleArray() = default;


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

  /// @brief Ph3_ModuleArray を作る．
  std::unique_ptr<ElbFunc>
  phase3_module_array(
    ElbModuleArray* module_array, ///< [in] モジュール配列
    const AstModule& ast_module,  ///< [in] モジュール定義
    const AstInst& ast_inst       ///< [in] インスタンス定義
  );


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 親のスコープ
  const VlScope* mParent{nullptr};

  // パース木のモジュール定義
  AstModule mAstModule;

  // パース木の要素定義(ヘッダ)
  AstItem mAstItem;

  // パース木のインスタンス定義
  AstInst mAstInst;

};

END_NAMESPACE_YM_VERILOG

#endif // PH1_MODULEARRAY_H
