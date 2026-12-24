#ifndef EINAMEDPORT1_H
#define EINAMEDPORT1_H

/// @file EiNamedPort1.h
/// @brief EiNamedPort1 のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "EiPort1.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class EiNamedPort1 EiNamedPort1.h "EiNamedPort1.h"
/// @brief 名前を持つ EiPort1
//////////////////////////////////////////////////////////////////////
class EiNamedPort1 :
  public EiPort1
{
public:

  /// @brief コンストラクタ
  EiNamedPort1(
    const FileRegion& loc,   ///< [in] ファイル位置
    const VlModule* parent,  ///< [in] 親のモジュール
    const char* name,        ///< [in] 名前
    SizeType index,          ///< [in] ポート番号
    const VlPort::Elem& elem ///< [in] 下位の接続
  ) : EiPort1(loc, parent, index, elem),
      mName{name}
  {
  }

  /// @brief デストラクタ
  ~EiNamedPort1() {}


public:
  //////////////////////////////////////////////////////////////////////
  // VlPort の仮想関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 明示的に名前がついているとき true を返す．
  bool
  has_explicit_name() const override;

  /// @brief 名前を返す．
  std::string
  name() const override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 名前
  // この文字列領域は AstMgr が管理しているはず
  const char* mName;

};

END_NAMESPACE_YM_VERILOG

#endif // EINAMEDPORT1_H
