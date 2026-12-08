#ifndef PH3_LINK_H
#define PH3_LINK_H

/// @file Ph3_Link.h
/// @brief Ph3_Link のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph3_Link Ph3_Link.h "Ph3_Link.h"
/// @brief instance の接続関係を作るファンクタの基底クラス
//////////////////////////////////////////////////////////////////////
class Ph3_Link :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph3_Link(
    Elaborator& elab,        ///< [in] 生成器
    const AstInst& ast_inst  ///< [in] インスタンス定義
  ) : ElbFunc(elab),
      mAstInst{ast_inst}
  {
  }

  /// @brief デストラクタ
  ~Ph3_Link() = default;


protected:
  //////////////////////////////////////////////////////////////////////
  // 継承クラスから用いられる関数
  //////////////////////////////////////////////////////////////////////

  /// @brief rhs が接続する暗黙のネットを作る．
  const VlDecl*
  new_dst_net(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstExpr& ast_expr, ///< [in] 元の構文木要素
    const VlExpr* rhs        ///< [in] 右辺式
  );

  /// @brief lhs に接続する暗黙のネットを作る．
  const VlDecl*
  new_src_net(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstExpr& ast_expr, ///< [in] 元の構文木要素
    const VlExpr* lhs        ///< [in] 左辺式
  );

  /// @brief パース木のインスタンス定義を得る．
  const AstInst&
  ast_inst() const
  {
    return mAstInst;
  }


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // パース木のインスタンス定義
  AstInst mAstInst;

};

END_NAMESPACE_YM_VERILOG

#endif // PH3_LINK_H
