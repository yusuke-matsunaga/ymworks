#ifndef PH2_TASKFUNC_H
#define PH2_TASKFUNC_H

/// @file Ph2_TaskFunc.h
/// @brief Ph2_TaskFunc のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph2_TaskFunc Ph2_TaskFunc.h "Ph2_TaskFunc.h"
/// @brief task/function の Phase2 用ファンクタ
//////////////////////////////////////////////////////////////////////
class Ph2_TaskFunc :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph2_TaskFunc(
    Elaborator& elab,       ///< [in] 生成器
    ElbTaskFunc* taskfunc,  ///< [in] タスク/関数本体
    const AstItem& ast_item ///< [in] パース木の関数定義
  ) : ElbFunc(elab),
      mTaskFunc{taskfunc},
      mAstItem{ast_item}
  {
  }

  /// @brief デストラクタ
  ~Ph2_TaskFunc() = default;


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

  // task/function
  ElbTaskFunc* mTaskFunc{nullptr};

  // パース木の関数定義
  AstItem mAstItem;

};

END_NAMESPACE_YM_VERILOG

#endif // PH2_TASKFUNC_H
