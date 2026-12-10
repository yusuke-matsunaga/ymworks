#ifndef PH3_PRIMARRAY_H
#define PH3_PRIMARRAY_H

/// @file Ph3_PrimArray.h
/// @brief Ph3_PrimArray のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "Ph3_Link.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_PrimArray Ph3_PrimArray.h "Ph3_PrimArray.h"
/// @brief primitive array の接続関係を作るファンクタ
//////////////////////////////////////////////////////////////////////
class Ph3_PrimArray :
  public Ph3_Link
{
public:

  /// @brief コンストラクタ
  Ph3_PrimArray(
    Elaborator& elab,         ///< [in] 生成器
    ElbPrimArray* prim_array, ///< [in] プリミティブ配列
    const AstInst& ast_inst   ///< [in] インスタンス定義
  ) : Ph3_Link(elab, ast_inst),
      mPrimArray{prim_array}
  {
  }

  /// @brief デストラクタ
  ~Ph3_PrimArray() = default;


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

  /// @brief primitive array instance で使われている式の名前解決を行う．
  void
  link_prim_array();

  /// @brief cell array instance で使われている式の名前解決を行う．
  void
  link_cell_array(
    const ClibCell& cell     ///< [in] セル
  );

  /// @brief プリミティブ配列のポートの結合を行う．
  void
  link_port(
    SizeType index,           ///< [in] ポート番号
    const AstExpr& ast_expr   ///< [in] 結合する式
  );

  /// @brief プリミティブ配列の入力ポートの結合を行う．
  void
  link_input_port(
    SizeType index,           ///< [in] ポート番号
    const AstExpr& ast_expr   ///< [in] 結合する式
  );

  /// @brief プリミティブ配列の出力ポートの結合を行う．
  void
  link_output_port(
    SizeType index,           ///< [in] ポート番号
    const AstExpr& ast_expr   ///< [in] 結合する式
  );

  /// @brief デバッグ用の名前を返す．
  std::string
  name() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // プリミティブ配列
  ElbPrimArray* mPrimArray{nullptr};

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_PRIMARRAY_H
