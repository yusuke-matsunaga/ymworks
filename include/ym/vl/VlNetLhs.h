#ifndef YM_VL_VLNETLHS_H
#define YM_VL_VLNETLHS_H

/// @file VlNetLhs.h
/// @brief VlNetLhs のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/vl/VlFwd.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @struct VlNetLhsElem VlNetLhs.h "VlNetLhs.h"
/// @brief ネットの左辺の要素を表す構造体
///
/// - primary は部分選択なしのプライマリ式
/// - 部分選択なしの場合には offset = 0, width = 0 とする．
//////////////////////////////////////////////////////////////////////
struct VlNetLhsElem
{

  /// @brief 対象のビット幅を返す．
  SizeType
  bit_size() const;

  const VlExpr* primary{nullptr}; ///< プライマリ
  SizeType offset{0};             ///< 部分選択のオフセット
  SizeType width{0};              ///< 部分選択のビット幅
};


//////////////////////////////////////////////////////////////////////
/// @class VlNetLhs VlNetLhs.h "VlNetLhs.h"
/// @brief ネットの左辺の要素を表すクラス
///
/// ほぼ std::vector<VlNetLhsElem> だがいくつかの便利関数が追加されている．
//////////////////////////////////////////////////////////////////////
class VlNetLhs
{
public:

  /// @brief 空のコンストラクタ
  VlNetLhs() = default;

  /// @brief 単一要素のコンストラクタ
  explicit
  VlNetLhs(
    const VlExpr* primary
  ) : mElemList{VlNetLhsElem{primary}}
  {
  }

  /// @brief 単一要素のコンストラクタ
  explicit
  VlNetLhs(
    const VlExpr* primary,
    SizeType offset,
    SizeType width
  ) : mElemList{VlNetLhsElem{primary, offset, width}}
  {
  }

  /// @brief 単一要素のコンストラクタ
  explicit
  VlNetLhs(
    const VlNetLhsElem& elem
  ) : mElemList{elem}
  {
  }

  /// @brief 複数要素のコンストラクタ
  VlNetLhs(
    const std::vector<VlNetLhsElem>& elem_list
  ): mElemList{elem_list}
  {
  }

  /// @brief デストラクタ
  ~VlNetLhs() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // 外部インターフェイス
  //////////////////////////////////////////////////////////////////////

  /// @brief 式の値のタイプを返す．
  ///
  /// このタイプで評価する．
  VlValueType
  value_type() const;

  /// @brief Verilog-HDL の文字列を得る．
  std::string
  decompile() const;

  /// @brief 式のビット幅を返す．
  ///
  /// value_type().size() を同じ
  SizeType
  bit_size() const;

  /// @brief 要素数を返す．
  SizeType
  elem_num() const
  {
    return mElemList.size();
  }

  /// @brief 要素を返す．
  const VlNetLhsElem&
  elem(
    SizeType index ///< [in] インデックス ( 0 <= index < elem_num() )
  ) const
  {
    if ( index >= elem_num() ) {
      throw std::out_of_range{"VlNetLhs::elem(index): index is out of range"};
    }
    return mElemList[index];
  }

  /// @brief 要素のリストを返す．
  const std::vector<VlNetLhsElem>&
  elem_list() const
  {
    return mElemList;
  }


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<VlNetLhsElem> mElemList;

};

END_NAMESPACE_YM_VERILOG

#endif // YM_VL_VLNETLHS_H
