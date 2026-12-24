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


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class VlPort VlPort.h "ym/vl/VlPort.h"
/// @brief ポートを表すクラス
/// IEEE Std 1364-2001 26.6.5 Ports
///
/// ポートには内部の接続を表す low_conn と外部の接続を表す high_conn
/// がある．
/// どちらも const VlExpr* だが，実際にはプライマリ型のみが用いられる．
/// もしも元の記述が連結演算などを用いていた場合にはその演算結果を
/// 表す暗黙のネットを生成し，そのネットが接続していると見なす．
//////////////////////////////////////////////////////////////////////
class VlPort :
  public VlObj
{
public:
  //////////////////////////////////////////////////////////////////////
  // ポートの要素を表す構造体
  //
  // low_conn は VlExpr だが実際には固定されたプライマリ型のみ
  //////////////////////////////////////////////////////////////////////
  struct Elem
  {

    const VlExpr* low_conn; ///< 下位の接続先

    VpiDir direction; ///< 入出力のタイプ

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

  /// @brief 上位の接続先を返す．
  virtual
  const VlExpr*
  high_conn() const = 0;

  /// @brief 要素数を返す．
  virtual
  SizeType
  elem_num() const = 0;

  /// @breif 要素を返す．
  virtual
  const Elem&
  elem(
    SizeType index ///< [in] インデックス ( 0 <= index < elem_num() )
  ) const = 0;

};

END_NAMESPACE_YM_VERILOG

#endif // YM_VL_VLPORT_H
