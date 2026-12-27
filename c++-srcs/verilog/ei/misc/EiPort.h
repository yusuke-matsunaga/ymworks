#ifndef EIPORT_H
#define EIPORT_H

/// @file EiPort.h
/// @brief EiPort のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/vl/VlPort.h"
#include "elaborator/ElbFwd.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class EiPort EiPort.h "EiPort.h"
/// @brief VlPort の実装クラスの基底クラス
//////////////////////////////////////////////////////////////////////
class EiPort :
  public VlPort
{
public:

  /// @brief オブジェクトを作るクラス関数
  ///
  /// 実際には名前の有無と要素数で異なる派生クラスを作る．
  static
  EiPort*
  new_port(
    const FileRegion& loc,                 ///< [in] ファイル位置
    const VlModule* parent,                ///< [in] 親のモジュール
    const char* name,                      ///< [in] 名前
    SizeType index,                        ///< [in] ポート番号
    const std::vector<ConnElem>& elem_list ///< [in] 要素のリスト
  );

  /// @brief コンストラクタ
  EiPort(
    const FileRegion& loc,  ///< [in] ファイル位置
    const VlModule* parent, ///< [in] 親のモジュール
    SizeType index          ///< [in] ポート番号
  ) : mFileRegion{loc},
      mModule{parent},
      mChunk{index << 1}
  {
  }

  /// @brief デストラクタ
  ~EiPort() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // VlObj の仮想関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 型の取得
  VpiObjType
  type() const override;

  /// @brief ファイル位置の取得
  FileRegion
  file_region() const override;


public:
  //////////////////////////////////////////////////////////////////////
  // VlPort の仮想関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 名前による接続を持つとき true を返す．
  bool
  is_conn_by_name() const override;

  /// @brief 明示的に名前がついているとき true を返す．
  bool
  has_explicit_name() const override;

  /// @brief 名前を返す．
  std::string
  name() const override;

  /// @brief 親のモジュールを取出す
  const VlModule*
  module() const override;

  /// @brief ポートリストの何番目のポートかを表すインデックスを返す．
  SizeType
  port_index() const override;


public:
  //////////////////////////////////////////////////////////////////////
  // 設定用の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief high_conn を接続する．
  virtual
  void
  set_high_conn(
    const VlNetLhs& high_conn,
    bool conn_by_name
  ) = 0;


protected:
  //////////////////////////////////////////////////////////////////////
  // 継承クラスから用いられる関数
  //////////////////////////////////////////////////////////////////////

  /// @brief conn_by_name フラグをセットする．
  void
  set_conn_by_name(
    bool flag
  )
  {
    if ( flag ) {
      mChunk |= 1ULL;
    }
  }


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // ファイル位置
  FileRegion mFileRegion;

  // 親のモジュール
  const VlModule* mModule{nullptr};

  // ポート番号 + conn_by_name の情報をパックした変数
  //     0: conn_by_name フラグ
  //  1-63: ポート番号
  std::uint64_t mChunk{0};

};

END_NAMESPACE_YM_VERILOG

#endif // EIPORT_H
