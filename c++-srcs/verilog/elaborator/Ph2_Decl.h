#ifndef PH2_DECL_H
#define PH2_DECL_H

/// @file Ph2_Decl.h
/// @brief Ph2_Decl のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph2_Decl Ph2_Decl.h "Ph2_Decl.h"
/// @brief generate ブロック内の宣言要素の Phase2用ファンクタ
//////////////////////////////////////////////////////////////////////
class Ph2_Decl :
  public ElbFunc1
{
public:

  /// @brief コンストラクタ
  Ph2_Decl(
    Elaborator& elab,                    ///< [in] 生成器
    const VlScope* parent,               ///< [in] 親のスコープ
    const AstDeclHeadList& ast_decl_list ///< [in] パース木の宣言要素リスト
  ) : ElbFunc1(elab, parent),
      mAstDeclList{ast_decl_list}
  {
  }

  /// @brief デストラクタ
  ~Ph2_Decl() = default;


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

  // パース木の宣言要素リスト
  AstDeclHeadList mAstDeclList;

};

END_NAMESPACE_YM_VERILOG

#endif // PH2_DECL_H
