#ifndef PH2_PRIMHEAD_H
#define PH2_PRIMHEAD_H

/// @file Ph2_PrimHead.h
/// @brief Ph2_PrimHead のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "Ph2_HeadBase.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph2_PrimHead Ph2_PrimHead.h "Ph2_PrimHead.h"
/// @brief primitive header の Phase2 用ファンクタ
//////////////////////////////////////////////////////////////////////
class Ph2_PrimHead :
  public Ph2_HeadBase
{
public:

  /// @brief コンストラクタ
  Ph2_PrimHead(
    Elaborator& elab,       ///< [in] 生成器
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  ) : Ph2_HeadBase(elab, parent, ast_item),
      mPrimType{ast_item.prim_type()}
  {
  }

  /// @brief デストラクタ
  ~Ph2_PrimHead() = default;


private:
  //////////////////////////////////////////////////////////////////////
  // Ph2_HeadBase の仮想関数
  //////////////////////////////////////////////////////////////////////

  /// @brief ヘッダを作る．
  ElbPrimHead*
  gen_head() override;

  /// @brief instance のチェックを行う．
  void
  check_inst(
    const AstInst& ast_inst ///< [in] パース木のインスタンス定義
  ) override;


private:
  //////////////////////////////////////////////////////////////////////
  // 内部で用いられる関数
  //////////////////////////////////////////////////////////////////////

  /// @brief gate の遅延値の Phase3 用の処理を登録する．
  void
  phase3_gate_delay(
    ElbPrimHead* prim_head,   ///< [in] ゲートプリミティブのヘッダ
    const AstDelay& ast_delay ///< [in] パース木の遅延式
  );

  /// @brief デバッグ用の名前を返す．
  std::string
  name() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // プリミティブタイプ
  VpiPrimType mPrimType;

};

END_NAMESPACE_YM_VERILOG

#endif // PH2_PRIMHEAD_H
