#ifndef EIPORT1_H
#define EIPORT1_H

/// @file EiPort1.h
/// @brief EiPort1 のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "EiPort.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class EiPort EiPort.h "EiPort.h"
/// @brief 要素を一つだけ持つ EiPort の派生クラス
//////////////////////////////////////////////////////////////////////
class EiPort1 :
  public EiPort
{
public:

  /// @brief コンストラクタ
  EiPort1(
    const FileRegion& loc,  ///< [in] ファイル位置
    const VlModule* parent, ///< [in] 親のモジュール
    SizeType index,         ///< [in] ポート番号
    const ConnElem& elem    ///< [in] 下位の接続
  ) : EiPort(loc, parent, index),
      mElem{elem}
  {
  }

  /// @brief デストラクタ
  ~EiPort1() {}


public:
  //////////////////////////////////////////////////////////////////////
  // VlPort の仮想関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 入出力の区別を得る．
  VpiDir
  direction() const override;

  /// @brief ビット幅を返す．
  SizeType
  bit_size() const override;

  /// @brief 要素数を返す．
  SizeType
  elem_num() const override;

  /// @breif 要素を返す．
  const ConnElem&
  elem(
    SizeType index ///< [in] インデックス ( 0 <= index < elem_num() )
  ) const override;

  /// @breif 要素のリストを返す．
  std::vector<ConnElem>
  elem_list() const override;


public:
  //////////////////////////////////////////////////////////////////////
  // 設定用の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief high_conn を接続する．
  void
  set_high_conn(
    const VlNetLhs& high_conn,
    bool conn_by_name
  ) override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素の情報
  ConnElem mElem;

};

END_NAMESPACE_YM_VERILOG

#endif // EIPORT_H
