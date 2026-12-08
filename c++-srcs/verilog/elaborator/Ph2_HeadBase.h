#ifndef PH2_HEADBASE_H
#define PH2_HEADBASE_H

/// @file Ph2_HeadBase.h
/// @brief Ph2_HeadBase のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ElbFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph2_HeadBase Ph2_HeadBase.h "Ph2_HeadBase.h"
/// @brief instance header の Phase2 用ファンクタの基底クラス
//////////////////////////////////////////////////////////////////////
class Ph2_HeadBase :
  public ElbFunc
{
public:

  /// @brief コンストラクタ
  Ph2_HeadBase(
    Elaborator& elab,       ///< [in] 生成器
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  ) : ElbFunc(elab),
      mParent{parent},
      mAstItem{ast_item}
  {
  }

  /// @brief デストラクタ
  ~Ph2_HeadBase() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // 外部インターフェイス
  //////////////////////////////////////////////////////////////////////

  /// @brief 処理を行う．
  void
  run() override;


protected:
  //////////////////////////////////////////////////////////////////////
  // 継承クラスから用いられる関数
  //////////////////////////////////////////////////////////////////////

  /// @brief ヘッダを作る．
  virtual
  ElbPrimHead*
  gen_head() = 0;

  /// @brief instance のチェックを行う．
  virtual
  void
  check_inst(
    const AstInst& ast_inst ///< [in] パース木のインスタンス定義
  ) = 0;

  /// @brief 親のスコープを返す．
  const VlScope*
  parent() const
  {
    return mParent;
  }

  /// @brief パース木の要素定義を返す．
  const AstItem&
  ast_item() const
  {
    return mAstItem;
  }


private:
  //////////////////////////////////////////////////////////////////////
  // 内部で用いられる関数
  //////////////////////////////////////////////////////////////////////

  /// @brief instance 生成の共通処理
  void
  instantiate_inst(
    const AstInst& ast_inst, ///< [in] パース木のインスタンス定義
    ElbPrimHead* prim_head   ///< [in] ヘッダ
  );

  /// @brief Ph3_PrimArray を作る．
  std::unique_ptr<ElbFunc>
  phase3_prim_array(
    ElbPrimArray* prim_array, ///< [in] プリミティブ配列
    const AstInst& ast_inst   ///< [in] インスタンス定義
  );

  /// @brief Ph3_Primitive を作る．
  std::unique_ptr<ElbFunc>
  phase3_primitive(
    ElbPrimitive* primitive, ///< [in] プリミティブ配列
    const AstInst& ast_inst  ///< [in] インスタンス定義
  );


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 親のスコープ
  const VlScope* mParent{nullptr};

  // パース木の要素定義
  AstItem mAstItem;

};

END_NAMESPACE_YM_VERILOG

#endif // PH2_HEADBASE_H
