#ifndef YM_VL_VLPORT_H
#define YM_VL_VLPORT_H

/// @file ym/vl/VlPort.h
/// @brief VlPort のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/vl/VlObj.h"
#include "ym/vl/VlFwd.h"
#include "ym/vl/VlNetLhs.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class VlPort VlPort.h "ym/vl/VlPort.h"
/// @brief ポートを表すクラス
/// IEEE Std 1364-2001 26.6.5 Ports
///
/// ポートには内部の接続を表す low_conn と外部の接続を表す high_conn
/// がある．
/// 実際には複数のIO端子をまとめて一つのポートにすることができるので，
/// 一つのIO端子に関する情報を ConnElem で表す．
/// low_conn はIO端子に対応するので VlNetLhsElem を用いる．
/// high_conn は複数要素の連結(をさらに分割したもの)の場合があるので
/// VlNetLhs を用いる．
//////////////////////////////////////////////////////////////////////
class VlPort :
  public VlObj
{
public:
  //////////////////////////////////////////////////////////////////////
  // ポートの接続要素を表す構造体
  //////////////////////////////////////////////////////////////////////
  struct ConnElem
  {
    VpiDir direction{VpiDir::NoDirection}; ///< 入出力のタイプ
    VlNetLhsElem low_conn;                 ///< 下位の接続先
    VlNetLhs high_conn;                    ///< 上位の接続先
  };


public:
  //////////////////////////////////////////////////////////////////////
  // VlPort に固有の仮想関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 入出力の区別を得る．
  /// @retval VpiDir::Input 入力
  /// @retval VpiDir::Output 出力
  /// @retval VpiDir::Inout 入出力
  /// @retval VpiDir::MixedIO ビットごとに異なる混合タイプ
  /// @retval VpiDir::NoDirection 方向の属性なし．
  virtual
  VpiDir
  direction() const = 0;

  /// @brief ビット幅を返す．
  virtual
  SizeType
  bit_size() const = 0;

  /// @brief 名前による接続を持つとき true を返す．
  virtual
  bool
  is_conn_by_name() const = 0;

  /// @brief 明示的に名前がついているとき true を返す．
  virtual
  bool
  has_explicit_name() const = 0;

  /// @brief 名前を返す．
  virtual
  std::string
  name() const = 0;

  /// @brief 親のモジュールを取出す
  virtual
  const VlModule*
  module() const = 0;

  /// @brief ポートリストの何番目のポートかを表すインデックスを返す．
  virtual
  SizeType
  port_index() const = 0;

  /// @brief 要素数を返す．
  virtual
  SizeType
  elem_num() const = 0;

  /// @breif 要素を返す．
  virtual
  const ConnElem&
  elem(
    SizeType index ///< [in] インデックス ( 0 <= index < elem_num() )
  ) const = 0;

  /// @breif 要素のリストを返す．
  virtual
  std::vector<ConnElem>
  elem_list() const = 0;

};

END_NAMESPACE_YM_VERILOG

#endif // YM_VL_VLPORT_H
