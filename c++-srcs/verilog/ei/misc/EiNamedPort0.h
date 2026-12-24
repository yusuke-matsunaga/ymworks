#ifndef EINAMEDPORT0_H
#define EINAMEDPORT0_H

/// @file EiNamedPort0.h
/// @brief EiNamedPort0 のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "EiPort0.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class EiNamedPort0 EiNamedPort0.h "EiNamedPort0.h"
/// @brief 名前を持つ EiPort0
//////////////////////////////////////////////////////////////////////
class EiNamedPort0 :
  public EiPort0
{
public:

  /// @brief コンストラクタ
  EiNamedPort0(
    const FileRegion& loc,  ///< [in] ファイル位置
    const VlModule* parent, ///< [in] 親のモジュール
    const char* name,       ///< [in] 名前
    SizeType index          ///< [in] ポート番号
  ) : EiPort0(loc, parent, index),
      mName{name}
  {
  }

  /// @brief デストラクタ
  ~EiNamedPort0() {}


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

#endif // EINAMEDPORT0_H
