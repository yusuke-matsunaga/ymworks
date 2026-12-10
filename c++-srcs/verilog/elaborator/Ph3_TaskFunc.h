#ifndef PH3_TASKFUNC_H
#define PH3_TASKFUNC_H

/// @file Ph3_TaskFunc.h
/// @brief Ph3_TaskFunc のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_TaskFunc Ph3_TaskFunc.h "Ph3_TaskFunc.h"
/// @brief task/function の Phase3 用ファンクタ
//////////////////////////////////////////////////////////////////////
class Ph3_TaskFunc :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph3_TaskFunc(
    Elaborator& elab,       ///< [in] 生成器
    ElbTaskFunc* task_func, ///< [in] タスク/関数本体
    const AstItem& ast_item ///< [in] パース木の関数定義
  ) : ElbFunc(elab),
      mTaskFunc{task_func},
      mAstItem{ast_item}
  {
  }

  /// @brief デストラクタ
  ~Ph3_TaskFunc() = default;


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

  // タスク/関数本体
  ElbTaskFunc* mTaskFunc{nullptr};

  // パース木の要素定義
  AstItem mAstItem;

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_TASKFUNC_H
