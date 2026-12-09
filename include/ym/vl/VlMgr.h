#ifndef YM_VL_VLMGR_H
#define YM_VL_VLMGR_H

/// @file ym/VlMgr.h
/// @brief VlMgr のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ym/vl/Ast.h"
#include "ym/vl/VlFwd.h"
#include "ym/ClibCellLibrary.h"
#include "ym/PathList.h"


BEGIN_NAMESPACE_YM_VERILOG

class AstMgr;
class ElbMgr;
class LogMgr;

//////////////////////////////////////////////////////////////////////
/// @class VlMgr VlMgr.h "ym/vl/VlMgr.h"
/// @brief Verilog-HDL の elaboration 結果を保持するクラス
//////////////////////////////////////////////////////////////////////
class VlMgr
{
public:

  /// @brief コンストラクタ
  VlMgr();

  /// @brief デストラクタ
  ~VlMgr();


public:

  /// @brief 内容をクリアする．
  void
  clear();


public:
  //////////////////////////////////////////////////////////////////////
  // parser 関係のメンバ関数
  //////////////////////////////////////////////////////////////////////

  /// @brief ファイルを読み込む．
  /// @retval true 正常に終了した．
  /// @retval false エラーが起こった．
  /// @sa PathList
  /// @sa VlLineWatcher
  bool
  read_file(
    const std::string& filename,                   ///< [in] 読み込むファイル名
    const PathList& searchpath = {},               ///< [in] サーチパス
    const std::vector<VlLineWatcher*> watcher_list ///< [in] 行番号ウォッチャーのリスト
     = {}
  );

  /// @brief 登録されているモジュールのリストを返す．
  /// @return 登録されているモジュールのリスト
  /// @sa AstModule
  const AstModuleVec&
  ast_module_list() const;

  /// @brief 登録されている UDP のリストを返す．
  /// @return 登録されている UDP のリスト
  /// @sa PtUdp
  const AstUdpVec&
  ast_udp_list() const;

  /// @brief attribute instance のリストを表す構文木要素を返す．
  /// @sa AstAttrInst, AstBase
  ///
  /// 対応する要素がない場合には空リストを返す．
  AstAttrInstVec
  ast_attr_list(
    const AstBase& ast_obj ///< [in] 対象の構文木要素
  ) const;


public:
  //////////////////////////////////////////////////////////////////////
  // elaboration 関係のメンバ関数
  //////////////////////////////////////////////////////////////////////

  /// @brief エラボレーションを行う．
  /// @return エラー数を返す．
  /// @sa ClibCellLibrary
  SizeType
  elaborate(
    const ClibCellLibrary& cell_library ///< [in] セルライブラリ
    = ClibCellLibrary()
  );


public:
  //////////////////////////////////////////////////////////////////////
  // elaboration 後の内容を取得する関数
  //////////////////////////////////////////////////////////////////////

  /// @brief セルライブラリを得る．
  ClibCellLibrary
  cell_library() const
  {
    return mCellLibrary;
  }

  /// @brief UDP 定義のリストを返す．
  /// @sa VlUdpDefn
  const std::vector<const VlUdpDefn*>&
  udp_list() const;

  /// @brief 名前から UDP 定義を取出す．
  /// @return name という名の UDP を返す．
  /// @return なければ nullptr を返す．
  /// @sa VlUdpDefn
  const VlUdpDefn*
  find_udp(
    const char* name ///< [in] 名前
  ) const;

  /// @brief 名前から UDP 定義を取出す．
  /// @return name という名の UDP を返す．
  /// @return なければ nullptr を返す．
  /// @sa VlUdpDefn
  const VlUdpDefn*
  find_udp(
    const std::string& name ///< [in] 名前
  ) const;

  /// @brief topmodule のリストを返す．
  /// @sa VlModule
  const std::vector<const VlModule*>&
  topmodule_list() const;

  /// @brief 名前から UserSystf を取出す．
  /// @return name という名のユーザー定義関数を返す．
  /// @return なければ nullptr を返す．
  /// @sa VlUserSystf
  const VlUserSystf*
  find_user_systf(
    const char* name ///< [in] 名前
  ) const;

  /// @brief 名前から UserSystf を取出す．
  /// @return name という名のユーザー定義関数を返す．
  /// @return なければ nullptr を返す．
  /// @sa VlUserSystf
  const VlUserSystf*
  find_user_systf(
    const std::string& name ///< [in] 名前
  ) const;

  /// @brief スコープに属する internal scope のリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlScope
  const std::vector<const VlScope*>&
  find_internalscope_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief スコープとタグから宣言要素を取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlDecl, VlScope
  ///
  /// parent のスコープ内の tag というタグを持つ要素のリストを返す．
  const std::vector<const VlDecl*>&
  find_decl_list(
    const VlScope* parent, ///< [in] 検索対象のスコープ
    int tag                ///< [in] タグ
  ) const;

  /// @brief スコープとタグから宣言要素の配列を取り出す．
  /// @retrun 結果のリストを返す．
  /// @sa VlDeclArray, VlScope
  ///
  /// parent というスコープ内の tag というタグを持つ要素のリストを返す．
  const std::vector<const VlDeclArray*>&
  find_declarray_list(
    const VlScope* parent, ///< [in] 検索対象のスコープ
    int tag            	   ///< [in] タグ
  ) const;

  /// @brief スコープに属する defparam のリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlDefParam, VlScope
  const std::vector<const VlDefParam*>&
  find_defparam_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief スコープに属する param assign のリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlParamAssign, VlScope
  const std::vector<const VlParamAssign*>&
  find_paramassign_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief スコープに属する module のリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlModule, VlScope
  const std::vector<const VlModule*>&
  find_module_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief スコープに属する module arrayのリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlModuleArray, VlScope
  const std::vector<const VlModuleArray*>&
  find_modulearray_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief スコープに属する primitive のリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlPrimitive, VlScope
  const std::vector<const VlPrimitive*>&
  find_primitive_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief スコープに属する primitive array のリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlPrimArray, VlScope
  const std::vector<const VlPrimArray*>&
  find_primarray_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief スコープに属するタスクのリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlTaskFunc, VlScope
  const std::vector<const VlTaskFunc*>&
  find_task_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief スコープに属する関数のリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlTaskFunc, VlScope
  const std::vector<const VlTaskFunc*>&
  find_function_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief スコープに属する continuous assignment のリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlContAssign, VlScope
  const std::vector<const VlContAssign*>&
  find_contassign_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief スコープに属する process のリストを取り出す．
  /// @return 結果のリストを返す．
  /// @sa VlProcess, VlScope
  const std::vector<const VlProcess*>&
  find_process_list(
    const VlScope* parent ///< [in] 検索対象のスコープ
  ) const;

  /// @brief 属性リストを得る．
  /// @sa VlAttribute, VlObj
  const std::vector<const VlAttribute*>&
  find_attr(
    const VlObj* obj ///< [in] 対象のオブジェクト
  ) const;


public:
  //////////////////////////////////////////////////////////////////////
  // find_XXX() を用いたループ処理
  //////////////////////////////////////////////////////////////////////

  /// @brief 内部スコープに関する処理を行う．
  void
  foreach_internalscope(
    const VlScope* scope,                  ///< [in] 対象のスコープ
    std::function<void(const VlScope*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief 宣言要素に関する処理を行う．
  void
  foreach_decl(
    const VlScope* scope,                 ///< [in] 対象のスコープ
    int tag,                              ///< [in] タグ
    std::function<void(const VlDecl*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief 宣言要素の配列に関する処理を行う．
  void
  foreach_declarray(
    const VlScope* scope,                      ///< [in] 対象のスコープ
    int tag,                                   ///< [in] タグ
    std::function<void(const VlDeclArray*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief defparam に関する処理を行う．
  void
  foreach_defparam(
    const VlScope* scope,                     ///< [in] 対象のスコープ
    std::function<void(const VlDefParam*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief パラメータ割り当てに関する処理を行う．
  void
  foreach_paramassign(
    const VlScope* scope,                        ///< [in] 対象のスコープ
    std::function<void(const VlParamAssign*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief モジュールインスタンスに関する処理を行う．
  void
  foreach_module(
    const VlScope* scope,                   ///< [in] 対象のスコープ
    std::function<void(const VlModule*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief モジュール配列インスタンスに関する処理を行う．
  void
  foreach_modulearray(
    const VlScope* scope,                        ///< [in] 対象のスコープ
    std::function<void(const VlModuleArray*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief プリミティブインスタンスに関する処理を行う．
  void
  foreach_primitive(
    const VlScope* scope,                      ///< [in] 対象のスコープ
    std::function<void(const VlPrimitive*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief プリミティブ配列インスタンスに関する処理を行う．
  void
  foreach_primarray(
    const VlScope* scope,                      ///< [in] 対象のスコープ
    std::function<void(const VlPrimArray*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief タスクに関する処理を行う．
  void
  foreach_task(
    const VlScope* scope,                     ///< [in] 対象のスコープ
    std::function<void(const VlTaskFunc*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief 関数に関する処理を行う．
  void
  foreach_function(
    const VlScope* scope,                     ///< [in] 対象のスコープ
    std::function<void(const VlTaskFunc*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief continuous assignment に関する処理を行う．
  void
  foreach_contassign(
    const VlScope* scope,                       ///< [in] 対象のスコープ
    std::function<void(const VlContAssign*)> op ///< [in] 処理を行う関数
  ) const;

  /// @brief process に関する処理を行う．
  void
  foreach_process(
    const VlScope* scope,                    ///< [in] 対象のスコープ
    std::function<void(const VlProcess*)> op ///< [in] 処理を行う関数
  ) const;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // セルライブラリ
  ClibCellLibrary mCellLibrary;

  // Ast オブジェクトを管理するクラス
  std::unique_ptr<AstMgr> mAstMgr;

  // Elb オブジェクトを管理するクラス
  std::unique_ptr<ElbMgr> mElbMgr;

  // ログを管理するクラス
  std::unique_ptr<LogMgr> mLogMgr;

};

END_NAMESPACE_YM_VERILOG

#endif // YM_VL_VLMGR_H
