#ifndef PH2_CELLHEAD_H
#define PH2_CELLHEAD_H

/// @file Ph2_CellHead.h
/// @brief Ph2_CellHead のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "Ph2_HeadBase.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph2_CellHead Ph2_CellHead.h "Ph2_CellHead.h"
/// @brief cell header の Phase2 用ファンクタ
//////////////////////////////////////////////////////////////////////
class Ph2_CellHead :
  public Ph2_HeadBase
{
public:

  /// @brief コンストラクタ
  Ph2_CellHead(
    Elaborator& elab,        ///< [in] 生成器
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_item, ///< [in] 要素定義
    const ClibCell& cell     ///< [in] セル
  ) : Ph2_HeadBase(elab, parent, ast_item),
      mCell{cell}
  {
  }

  /// @brief デストラクタ
  ~Ph2_CellHead() = default;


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

  /// @brief デバッグ用の名前を返す．
  std::string
  name() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // セル
  ClibCell mCell;

};

END_NAMESPACE_YM_VERILOG

#endif // PH2_CELLHEAD_H
