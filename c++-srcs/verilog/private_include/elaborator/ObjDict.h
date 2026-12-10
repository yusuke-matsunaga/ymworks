#ifndef OBJDICT_H
#define OBJDICT_H

/// @file ObjDict.h
/// @brief ObjDict のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ObjHandle.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class ObjDict ObjDict.h "ObjDict.h"
/// @brief VlNamedObj を格納するハッシュ表
//////////////////////////////////////////////////////////////////////
class ObjDict
{
public:

  /// @brief コンストラクタ
  ObjDict();

  /// @brief デストラクタ
  ~ObjDict();


public:
  //////////////////////////////////////////////////////////////////////
  // ObjDict の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 内容を空にする．
  void
  clear();

  /// @brief スコープを追加する．
  void
  add(
    const VlScope* obj
  );

  /// @brief 要素を追加する．
  void
  add(
    const VlTaskFunc* obj
  );

  /// @brief 要素を追加する．
  void
  add(
    ElbDecl* obj
  );

  /// @brief 要素を追加する．
  void
  add(
    const VlDeclArray* obj
  );

  /// @brief 要素を追加する．
  void
  add(
    ElbParameter* obj
  );

  /// @brief 要素を追加する．
  void
  add(
    const VlModule* obj
  );

  /// @brief 要素を追加する．
  void
  add(
    const VlModuleArray* obj
  );

  /// @brief 要素を追加する．
  void
  add(
    const VlPrimArray* obj
  );

  /// @brief 要素を追加する．
  void
  add(
    const VlPrimitive* obj
  );

  /// @brief 要素を追加する．
  void
  add(
    ElbGfRoot* obj
  );

  /// @brief 要素を追加する．
  void
  add(
    ElbGenvar* obj
  );

  /// @brief 名前から該当する要素を検索する．
  /// @note なければ nullptr を返す．
  ObjHandle*
  find(
    const VlScope* parent,
    const std::string& name
  ) const;

  /// @brief 内容を出力する．
  void
  print(
    std::ostream& s ///< [in] 出力ストリーム
  ) const;

  /// @brief デバッグフラグを得る．
  std::uint32_t
  debug() const
  {
    return mDebug;
  }

  /// @brief デバッグフラグを設定する．
  void
  set_debug(
    std::uint32_t debug
  )
  {
    mDebug = debug;
  }


private:
  //////////////////////////////////////////////////////////////////////
  // 下請け関数
  //////////////////////////////////////////////////////////////////////

  /// @brief ハンドルを追加する．
  void
  add_handle(
    ObjHandle* handle
  );

  /// @brief add() のデバッグフラグを返す．
  bool
  debug_add() const
  {
    if ( mDebug & DEBUG_ADD ) {
      return true;
    }
    return false;
  }

  /// @brief find() のデバッグフラグを返す．
  bool
  debug_find() const
  {
    if ( mDebug & DEBUG_FIND ) {
      return true;
    }
    return false;
  }


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // ObjHandle を納めるハッシュ表
  std::unordered_set<ObjHandle*, ObjHandleHash, ObjHandleEq> mHash;

  // デバッグフラグ
  std::uint32_t mDebug{0};


public:

  // デバッグフラグの値
  static
  const std::uint32_t DEBUG_NONE = 0x00000000;
  static
  const std::uint32_t DEBUG_ADD  = 0x00000001;
  static
  const std::uint32_t DEBUG_FIND = 0x00000010;
  static
  const std::uint32_t DEBUG_ALL  = 0xFFFFFFFF;

};


END_NAMESPACE_YM_VERILOG

#endif // OBJDICT_H
