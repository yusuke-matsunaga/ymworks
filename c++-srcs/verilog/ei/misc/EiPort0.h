#ifndef EIPORT0_H
#define EIPORT0_H

/// @file EiPort0.h
/// @brief EiPort0 のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "EiPort.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class EiPort0 EiPort0.h "EiPort0.h"
/// @brief 空のポートを表す EiPort の派生クラス
//////////////////////////////////////////////////////////////////////
class EiPort0 :
  public EiPort
{
public:

  /// @brief コンストラクタ
  EiPort0(
    const FileRegion& loc,  ///< [in] ファイル位置
    const VlModule* parent, ///< [in] 親のモジュール
    SizeType index          ///< [in] ポート番号
  ) : EiPort(loc, parent, index)
  {
  }

  /// @brief デストラクタ
  ~EiPort0() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // 外部インターフェイス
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

};

END_NAMESPACE_YM_VERILOG

#endif // EIPORT0_H
