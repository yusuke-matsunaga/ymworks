#ifndef PH3_PRIMITIVE_H
#define PH3_PRIMITIVE_H

/// @file Ph3_Primitive.h
/// @brief Ph3_Primitive のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "Ph3_Link.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_Primitive Ph3_Primitive.h "Ph3_Primitive.h"
/// @brief primitive instance の接続関係を作るファンクタ
//////////////////////////////////////////////////////////////////////
class Ph3_Primitive :
  public Ph3_Link
{
public:

  /// @brief コンストラクタ
  Ph3_Primitive(
    Elaborator& elab,        ///< [in] 生成器
    ElbPrimitive* primitive, ///< [in] プリミティブ配列
    const AstInst& ast_inst  ///< [in] インスタンス定義
  ) : Ph3_Link(elab, ast_inst),
      mPrimitive{primitive}
  {
  }

  /// @brief デストラクタ
  ~Ph3_Primitive() = default;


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

  /// @brief gate instance で使われている式の名前解決を行う．
  void
  link_primitive();

  /// @brief cell instance で使われている式の名前解決を行う．
  void
  link_cell(
    const ClibCell& cell     ///< [in] セル
  );

  /// @brief プリミティブのポートの結合を行う．
  void
  link_port(
    SizeType index,          ///< [in] ポート番号
    const AstExpr& ast_expr  ///< [in] 結合する式
  );

  /// @brief プリミティブの入力ポートの結合を行う．
  void
  link_input_port(
    SizeType index,          ///< [in] ポート番号
    const AstExpr& ast_expr  ///< [in] 結合する式
  );

  /// @brief プリミティブの出力ポートの結合を行う．
  void
  link_output_port(
    SizeType index,          ///< [in] ポート番号
    const AstExpr& ast_expr  ///< [in] 結合する式
  );

  /// @brief デバッグ用の名前を返す．
  std::string
  name() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // プリミティブ
  ElbPrimitive* mPrimitive{nullptr};

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_PRIMITIVE_H
