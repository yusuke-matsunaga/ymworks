#ifndef ELABORATOR_H
#define ELABORATOR_H

/// @file Elaborator.h
/// @brief Elaborator のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ym/vl/Ast.h"
#include "ym/vl/VlFwd.h"
#include "ym/vl/VlTaskFunc.h"
#include "ym/ClibCellLibrary.h"
#include "ym/ClibCell.h"
#include "common/LogMgr.h"
#include "parser/PtAttrInfo.h"
#include "ElbFwd.h"


BEGIN_NAMESPACE_YM_VERILOG

class AstMgr;
class ElbMgr;
class ElbFunc;
class ElbError;
class ModuleGen;
class ItemGen;
class DefParamOverride;

//////////////////////////////////////////////////////////////////////
/// @class Elaborator Elaborator.h "Elaborator.h"
/// @brief elaboration を行うクラス
/// 基本的には 内部に状態を持たないファンクタークラス
/// 実際には elaboration 途中でオブジェクトを保持しておくハッシュ表
/// などを持つ．最終結果は引数の ElbMgr に格納される．
//////////////////////////////////////////////////////////////////////
class Elaborator
{
  friend class ElbProxy;

public:

  /// @brief コンストラクタ
  Elaborator(
    ElbMgr& elb_mgr,                    ///< [in] Elbオブジェクトを管理するクラス
    LogMgr& log_mgr,                    ///< [in] ログマネージャ
    const ClibCellLibrary& cell_library ///< [in] セルライブラリ
  );

  /// @brief デストラクタ
  ~Elaborator();


public:
  //////////////////////////////////////////////////////////////////////
  // 外部インターフェイス
  //////////////////////////////////////////////////////////////////////

  /// @brief エラボレーションを行う．
  /// @return 成功したら true を返す．
  ///
  /// この関数は一度しか呼べない．
  bool
  operator()(
    const AstMgr& ast_mgr,           ///< [in] パース木を管理するクラス
    std::uint32_t debug = DEBUG_NONE ///< [in] デバッグフラグ
  );


private:
  //////////////////////////////////////////////////////////////////////
  // elaboration で用いられる下請け関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 後で処理する defparam 文を登録する．
  void
  add_defparam(
    const VlModule* module, ///< [in] アイテムテンプレートのヘッダ (defparam を持つ)
    const AstItem& ast_item ///< [in] defparam 文のヘッダ
  );

  /// @brief phase1 で行う処理を登録する．
  void
  add_phase1func(
    std::unique_ptr<ElbFunc>&& func
  );

  /// @brief phase2 で行う処理を登録する．
  void
  add_phase2func(
    std::unique_ptr<ElbFunc>&& func
  );

  /// @brief phase3 で行う処理を登録する．
  void
  add_phase3func(
    std::unique_ptr<ElbFunc>&& func
  );


private:
  //////////////////////////////////////////////////////////////////////
  // 要素を検索する関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 名前からモジュール定義を取り出す．
  /// @return name という名のモジュール定義
  /// @return なければ nullptr を返す．
  AstModule
  find_moduledef(
    const std::string& name ///< [in] 名前
  ) const
  {
    if ( mModuleDict.count(name) == 0 ) {
      return AstModule();
    }
    return mModuleDict.at(name);
  }

  /// @brief 関数定義を探す．
  AstItem
  find_funcdef(
    const VlModule* module, ///< [in] 親のモジュール
    const std::string& name ///< [in] 関数名
  ) const;

  /// @brief constant function を取り出す．
  /// @return parent というスコープ内の name という関数を返す．
  /// @return なければ nullptr を返す．
  const VlTaskFunc*
  find_constant_function(
    const VlScope* parent,  ///< [in] 検索対象のスコープ
    const std::string& name ///< [in] 名前
  ) const;

  /// @brief オブジェクトを探す．
  ///
  /// 見つからなかった時は nullptr を返す．
  ObjHandle*
  find_obj(
    const VlScope* parent,  ///< [in] 検索対象のスコープ
    const std::string& name ///< [in] 名前
  ) const;

  /// @brief セルの探索
  /// @return name という名のセルを返す．
  ///
  /// なければ不正値を返す．
  ClibCell
  find_cell(
    const std::string& name ///< [in] セル名
  ) const
  {
    return mCellLibrary.cell(name);
  }

  /// @brief 構文木要素に対応する属性リストを返す．
  const std::vector<const VlAttribute*>&
  attribute_list(
    const AstBase& ast_obj ///< [in] 元となる構文木要素
  ) const;


public:
  //////////////////////////////////////////////////////////////////////
  // 要素を生成・登録する関数
  //////////////////////////////////////////////////////////////////////

  /// @brief トップレベルのスコープを生成する
  const VlScope*
  new_Toplevel();

  /// @brief constant function を登録する．
  void
  reg_constant_function(
    const VlTaskFunc* func ///< [in] 関数
  )
  {
    mCfDict.emplace(func->name(), func);
  }

  /// @brief AstAttr から VlAttribute を生成する．
  std::vector<const VlAttribute*>
  instantiate_attribute(
    const PtAttrInfo& attr_info ///< [in] 属性リストの情報
  );


public:
  //////////////////////////////////////////////////////////////////////
  // 内部のデータメンバに対するアクセス
  //////////////////////////////////////////////////////////////////////

  /// @brief ElbMgr を得る．
  ElbMgr&
  elb_mgr()
  {
    return mElbMgr;
  }

  /// @brief LogMgr を得る．
  LogMgr&
  log_mgr()
  {
    return mLogMgr;
  }


public:
  //////////////////////////////////////////////////////////////////////
  // デバッグフラグの値の取得
  //////////////////////////////////////////////////////////////////////

  /// @brief デバッグフラグの値を得る．
  std::uint32_t
  debug_flags() const
  {
    return mDebug;
  }

  /// @breif DeclGen のデバッグフラグを得る．
  bool
  debug_declgen() const
  {
    if ( mDebug & DEBUG_DECLGEN ) {
      return true;
    }
    return false;
  }

  /// @breif ItemGen のデバッグフラグを得る．
  bool
  debug_itemgen() const
  {
    if ( mDebug & DEBUG_ITEMGEN ) {
      return true;
    }
    return false;
  }

  /// @breif StmtGen のデバッグフラグを得る．
  bool
  debug_stmtgen() const
  {
    if ( mDebug & DEBUG_STMTGEN ) {
      return true;
    }
    return false;
  }

  /// @breif ExprGen のデバッグフラグを得る．
  bool
  debug_exprgen() const
  {
    if ( mDebug & DEBUG_EXPRGEN ) {
      return true;
    }
    return false;
  }

  /// @brief find_scope のデバッグフラグを得る．
  bool
  debug_find_scope() const
  {
    if ( mDebug & DEBUG_FIND_SCOPE ) {
      return true;
    }
    return false;
  }

  // @brief phase1 のデバッグフラグを得る．
  bool
  debug_phase1() const
  {
    if ( mDebug & DEBUG_PHASE1 ) {
      return true;
    }
    return false;
  }

  // @brief phase2 のデバッグフラグを得る．
  bool
  debug_phase2() const
  {
    if ( mDebug & DEBUG_PHASE2 ) {
      return true;
    }
    return false;
  }

  // @brief phase3 のデバッグフラグを得る．
  bool
  debug_phase3() const
  {
    if ( mDebug & DEBUG_PHASE3 ) {
      return true;
    }
    return false;
  }


private:
  //////////////////////////////////////////////////////////////////////
  // モジュールのインスタンス化に関する操作
  //////////////////////////////////////////////////////////////////////

  /// @brief インスタンス化の印を付ける．
  void
  set_instance_mark(
    const AstModule& ast_module
  );

  /// @brief インスタンス化の印を消す．
  void
  clear_instance_mark(
    const AstModule& ast_module
  );

  /// @brief インスタンス化の印を調べる．
  bool
  check_instance_mark(
    const AstModule& ast_module
  ) const;



private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // エラボレーションを行ったことを示すフラグ
  bool mDone;

  // 生成したオブジェクトを管理するクラス
  ElbMgr& mElbMgr;

  // ログマネージャ
  LogMgr& mLogMgr;

  // セルライブラリ
  ClibCellLibrary mCellLibrary;

  // インスタンス展開中のフラグ
  std::unordered_set<PtrIntType> mModuleMark;

  // 関数定義の辞書
  std::unordered_map<std::string, AstItem> mFuncDict;

  // constant function の辞書
  std::unordered_map<std::string, const VlTaskFunc*> mCfDict;

  // モジュールテンプレートの辞書
  std::unordered_map<std::string, AstModule> mModuleDict;

  // attribute instance の辞書
  std::unordered_map<PtrIntType, std::vector<const VlAttribute*>> mAttrDict;

  // defparam 用のファンクタのリスト
  std::vector<std::unique_ptr<DefParamOverride>> mDefParamList;

  // phase1 で処理するファンクタのリスト
  std::vector<std::unique_ptr<ElbFunc>> mPhase1FuncList;

  // phase2 で処理するファンクタのリスト
  std::vector<std::unique_ptr<ElbFunc>> mPhase2FuncList;

  // phase3 で処理するファンクタのリスト
  std::vector<std::unique_ptr<ElbFunc>> mPhase3FuncList;

  // デバッグフラグ
  std::uint32_t mDebug{0};

  // デバッグフラグ用の値
  static
  const std::uint32_t DEBUG_NONE       = 0x00000000;
  static
  const std::uint32_t DEBUG_DECLGEN    = 0x00000001;
  static
  const std::uint32_t DEBUG_ITEMGEN    = 0x00000002;
  static
  const std::uint32_t DEBUG_STMTGEN    = 0x00000004;
  static
  const std::uint32_t DEBUG_EXPRGEN    = 0x00000008;
  static
  const std::uint32_t DEBUG_FIND_SCOPE = 0x00000010;
  static
  const std::uint32_t DEBUG_OBJDICT    = 0x00000020;
  static
  const std::uint32_t DEBUG_PHASE1     = 0x00000100;
  static
  const std::uint32_t DEBUG_PHASE2     = 0x00000200;
  static
  const std::uint32_t DEBUG_PHASE3     = 0x00000400;
  static
  const std::uint32_t DEBUG_ALL        = 0xFFFFFFFF;


protected:
  //////////////////////////////////////////////////////////////////////
  // コンパイルオプション
  //////////////////////////////////////////////////////////////////////

  // IOに範囲がなく宣言のみに範囲を持つ場合を許すとき true
  bool mAllowEmptyIORange;

};

END_NAMESPACE_YM_VERILOG

#endif // ELABORATOR_H
