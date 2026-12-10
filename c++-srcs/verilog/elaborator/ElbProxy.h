#ifndef ELBPROXY_H
#define ELBPROXY_H

/// @file ElbProxy.h
/// @brief ElbProxy のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ym/vl/VlValue.h"
#include "ym/vl/Ast.h"
#include "ym/ClibCellLibrary.h"
#include "ym/ClibCell.h"
#include "elaborator/Elaborator.h"
#include "elaborator/ElbMgr.h"


BEGIN_NAMESPACE_YM_VERILOG

class BitVector;
class ElbEnv;
struct RangeVal;
class ElbError;
class ElbParamCon;
class ElbScope;
class ElbPrimary;
class AstAttrInfo;

//////////////////////////////////////////////////////////////////////
/// @class ElbProxy ElbProxy.h "ElbProxy.h"
/// @brief Elaborator の代理クラス
/// @note このクラスを継承して用いる．
//////////////////////////////////////////////////////////////////////
class ElbProxy
{
protected:

  /// @brief コンストラクタ
  ElbProxy(
    Elaborator& elab ///< [in] 生成器
  );

  /// @brief デストラクタ
  ~ElbProxy();


protected:
  //////////////////////////////////////////////////////////////////////
  // コンパイルオプション
  //////////////////////////////////////////////////////////////////////

  /// @brief 対応する宣言に範囲があり，IO宣言に範囲がない記述を認めるか
  bool
  allow_empty_io_range();


protected:
  //////////////////////////////////////////////////////////////////////
  // 検索用の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 名前からモジュール定義を取り出す．
  /// @return name という名のモジュール定義
  /// @return なければ nullptr を返す．
  AstModule
  find_moduledef(
    const std::string& name ///< [in] 名前
  ) const
  {
    return mElaborator.find_moduledef(name);
  }

  /// @brief 関数定義を探す．
  AstItem
  find_funcdef(
    const VlModule* module, ///< [in] 親のモジュール
    const std::string& name      ///< [in] 関数名
  ) const
  {
    return mElaborator.find_funcdef(module, name);
  }

  /// @brief オブジェクトを探す．
  ///
  /// 見つからなかった時は nullptr を返す．
  ObjHandle*
  find_obj(
    const VlScope* parent,  ///< [in] 検索対象のスコープ
    const std::string& name ///< [in] 名前
  ) const
  {
    return mElaborator.find_obj(parent, name);
  }

  /// @brief constant function を取り出す．
  /// @return parent というスコープ内の name という関数を返す．
  /// @return なければ nullptr を返す．
  const VlTaskFunc*
  find_constant_function(
    const VlScope* parent, ///< [in] 検索対象のスコープ
    const std::string& name     ///< [in] 名前
  ) const
  {
    return mElaborator.find_constant_function(parent, name);
  }

  /// @brief セルの探索
  /// @return name という名のセルを返す．
  ///
  /// なければ不正値を返す．
  ClibCell
  find_cell(
    const std::string& name ///< [in] セル名
  ) const
  {
    return mElaborator.find_cell(name);
  }


protected:
  //////////////////////////////////////////////////////////////////////
  // 要素を登録する関数
  //////////////////////////////////////////////////////////////////////

  /// @brief constant function を登録する．
  void
  reg_constant_function(
    const VlTaskFunc* func ///< [in] 関数
  )
  {
    mElaborator.reg_constant_function(func);
  }


protected:
  //////////////////////////////////////////////////////////////////////
  // モジュールのインスタンス化に関する操作
  //////////////////////////////////////////////////////////////////////

  /// @brief インスタンス化の印を付ける．
  void
  set_instance_mark(
    const AstModule& ast_module
  )
  {
    mElaborator.set_instance_mark(ast_module);
  }

  /// @brief インスタンス化の印を消す．
  void
  clear_instance_mark(
    const AstModule& ast_module
  )
  {
    mElaborator.clear_instance_mark(ast_module);
  }

  /// @brief インスタンス化の印を調べる．
  bool
  check_instance_mark(
    const AstModule& ast_module
  ) const
  {
    return mElaborator.check_instance_mark(ast_module);
  }


protected:
  //////////////////////////////////////////////////////////////////////
  // elaboration で用いられる下請け関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 後で処理する defparam 文を登録する．
  void
  add_defparam(
    const VlModule* module, ///< [in] 親のモジュール
    const AstItem& ast_item ///< [in] パース木の要素定義(defparam文のヘッダ)
  )
  {
    mElaborator.add_defparam(module, ast_item);
  }

  /// @brief phase1 で行う処理を登録する．
  void
  add_phase1func(
    std::unique_ptr<ElbFunc>&& func ///< [in] phase1 で行う処理を表すファンクタ
  )
  {
    mElaborator.add_phase1func(std::move(func));
  }

  /// @brief phase2 で行う処理を登録する．
  void
  add_phase2func(
    std::unique_ptr<ElbFunc>&& func ///< [in] phase2 で行う処理を表すファンクタ
  )
  {
    mElaborator.add_phase2func(std::move(func));
  }

  /// @brief phase3 で行う処理を登録する．
  void
  add_phase3func(
    std::unique_ptr<ElbFunc>&& func ///< [in] phase3 で行う処理を表すファンクタ
  )
  {
    mElaborator.add_phase3func(std::move(func));
  }


protected:
  //////////////////////////////////////////////////////////////////////
  // ElbModule の生成関係の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief module の中身のうちスコープに関係するインスタンス化を行う．
  void
  phase1_module_item(
    ElbModule* module,                        ///< [in] モジュール
    const AstModule& ast_module,              ///< [in] モジュール定義
    const std::vector<ElbParamCon>& param_con_list ///< [in] パラメータ割り当ての情報
  );


public:
  //////////////////////////////////////////////////////////////////////
  // 宣言要素のインスタンス化関係の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief parameter と genvar を実体化する．
  void
  phase1_decl(
    const VlScope* parent, ///< [in] 親のスコープ
    const AstDeclHeadList& ast_head_list, ///< [in] 宣言ヘッダのリスト
    bool force_to_local    ///< [in] true なら parameter を localparam にする．
  );

  /// @brief 宣言要素の Phase2 用の処理を登録する．
  void
  phase2_decl(
    const VlScope* parent,               ///< [in] 親のスコープ
    const AstDeclHeadList& ast_decl_list ///< [in] パース木の宣言要素のリスト
  );

  /// @brief IO宣言要素を実体化する．
  void
  instantiate_iodecl(
    ElbModule* module,                 ///< [in] 親のモジュール
    const AstIOHeadList& ast_head_list ///< [in] IO宣言ヘッダの配列
  );

  /// @brief IO宣言要素を実体化する．
  void
  instantiate_iodecl(
    ElbTaskFunc* taskfunc,             ///< [in] 親のタスク/関数
    const AstIOHeadList& ast_head_list ///< [in] IO宣言ヘッダの配列
  );

  /// @brief 宣言要素のリストをインスタンス化する．
  void
  instantiate_decl(
    const VlScope* parent,               ///< [in] 親のスコープ
    const AstDeclHeadList& ast_head_list ///< [in] 宣言ヘッダの配列
  );


protected:
  //////////////////////////////////////////////////////////////////////
  // 構成要素 (module item) のインスタンス化関係の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief スコープに関係する要素を実体化する．
  void
  phase1_items(
    const VlScope* parent, ///< [in] 親のスコープ
    const AstItemList& ast_item_list ///< [in] 要素定義の配列
  );

  /// @brief constant function の生成を行う．
  const VlTaskFunc*
  instantiate_constant_function(
    const VlScope* parent,    ///< [in] 親のスコープ
    const AstItem& ast_function ///< [in] 関数定義
  );


protected:
  //////////////////////////////////////////////////////////////////////
  // ステートメントのインスタンス化関係の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief スコープに関係するステートメントの実体化を行う．
  void
  phase1_stmt(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstStmt& ast_stmt, ///< [in] 対象のステートメント
    bool cf = false          ///< [in] constant function 中のステートメントの時 true
  );

  /// @brief ステートメントの実体化を行う．
  const VlStmt*
  instantiate_stmt(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス
    const ElbEnv& env,        ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );


protected:
  //////////////////////////////////////////////////////////////////////
  // 式のインスタンス化関係の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief AstExpr から ElbExpr を生成する
  /// @return 生成された ElbExpr のポインタを返す．
  ///
  /// 不適切な式ならばエラーメッセージを出力し nullptr を返す．
  ElbExpr*
  instantiate_expr(
    const VlScope* parent,  ///< [in] 親のスコープ
    const ElbEnv& env,      ///< [in] 生成時の環境
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief AstExpr から定数式の ElbExpr を生成する
  /// @return 生成された ElbExpr のポインタを返す．
  ///
  /// 不適切な式ならばエラーメッセージを出力し nullptr を返す．
  ElbExpr*
  instantiate_constant_expr(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief AstExpr からイベント式の ElbExpr を生成する
  /// @return 生成された ElbExpr のポインタを返す．
  ///
  /// 不適切な式ならばエラーメッセージを出力し nullptr を返す．
  ElbExpr*
  instantiate_event_expr(
    const VlScope* parent,  ///< [in] 親のスコープ
    const ElbEnv& env,      ///< [in] 生成時の環境
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief AstExpr からシステム関数の引数を生成する．
  /// @return 生成された ElbExpr のポインタを返す．
  ///
  /// 不適切な式ならばエラーメッセージを出力し nullptr を返す．
  ElbExpr*
  instantiate_arg(
    const VlScope* parent,  ///< [in] 親のスコープ
    const ElbEnv& env,      ///< [in] 生成時の環境
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief AstExpr から左辺式を生成する
  /// @return 生成された ElbPrimary のリストを返す．
  ///
  /// 不適切な式ならばエラーメッセージを出力し nullptr を返す．
  const VlExpr*
  instantiate_lhs(
    const VlScope* parent,  ///< [in] 親のスコープ
    const ElbEnv& env,      ///< [in] 生成時の環境
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief AstExpr から継続的代入文の左辺式を生成する
  /// @return 生成された ElbPrimary のリストを返す．
  ///
  /// 不適切な式ならばエラーメッセージを出力し nullptr を返す．
  const VlExpr*
  instantiate_net_lhs(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief AstExpr から右辺式を生成する
  /// @return 生成された ElbExpr のポインタを返す．
  ///
  /// 不適切な式ならばエラーメッセージを出力し nullptr を返す．
  ElbExpr*
  instantiate_rhs(
    const VlScope* parent,      ///< [in] 親のスコープ
    const ElbEnv& env,          ///< [in] 生成時の環境
    const AstExpr& ast_expr,    ///< [in] 式を表すパース木
    const VlValueType& lhs_type ///< [in] 左辺式の型
  );

  /// @brief AstExpr(primary) から named_event を生成する．
  ElbExpr*
  instantiate_namedevent(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief AstDelay から ElbExpr を生成する．
  const VlDelay*
  instantiate_delay(
    const VlScope* parent,    ///< [in] 親のスコープ
    const AstDelay& ast_delay ///< [in] 遅延を表すパース木
  );

  /// @brief AstOrderedCon から ElbExpr を生成する．
  ///
  /// これは AstInst の前にある # つきの式がパラメータ割り当てなのか
  /// 遅延なのかわからないので AstOrderedCon で表していることによる．
  const VlDelay*
  instantiate_delay(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_head ///< [in] 順序付きわりあて式
  );

  /// @brief 定数式の値を評価する．
  /// @return 評価した値を返す．
  ///
  /// * 定数式でなければ EvalError 例外を送出する．
  VlValue
  evaluate_expr(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief 定数式を評価し int 値を返す．
  /// @return 評価した値を返す．
  ///
  /// * 定数式でなければ EvalError 例外を送出する．
  /// * 評価結果が int でなければ EvalError 例外を送出する．
  int
  evaluate_int(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief 定数式ならばを評価し int 値を返す．
  /// @return 評価した値を返す．
  ///
  /// * 評価結果が int でなければ EvalError 例外を送出する．
  int
  evaluate_int_if_const(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstExpr& ast_expr, ///< [in] 式を表すパース木
    bool& is_const           ///< [out] 定数式の時に true を返す．
  );

  /// @brief 定数式を評価しスカラー値を返す．
  /// @return 評価した値を返す．
  ///
  /// * 定数式でなければ EvalError 例外を送出する．
  /// * いかなる型でもスカラー値に変換可能
  VlScalarVal
  evaluate_scalar(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief 定数式を評価し bool 値を返す．
  /// @return 評価した値を返す．
  ///
  /// * 定数式でなければ EvalError 例外を送出する．
  /// * いかなる型でも bool 値に変換可能
  bool
  evaluate_bool(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief 定数式を評価しビットベクタ値を返す．
  /// @return 評価した値を返す．
  ///
  /// * 定数式でなければ EvalError 例外を送出する．
  /// * 評価結果がビットベクタ型でなければ EvalError 例外を送出する．
  BitVector
  evaluate_bitvector(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstExpr& ast_expr ///< [in] 式を表すパース木
  );

  /// @brief 範囲を表す式を評価する．
  /// @param[return] 範囲の MSB と LSB の値のペアを返す．
  ///
  /// * 定数式でなければ EvalError 例外を送出する．
  /// * 評価結果が int でなければ EvalError 例外を送出する．
  RangeVal
  evaluate_range(
    const VlScope* parent,    ///< [in] 親のスコープ
    const AstRange& ast_range ///< [in] 範囲を表すパーす木
  );

  /// @brief 範囲を表す式を評価する．
  /// @param[return] 範囲の MSB と LSB の値のペアを返す．
  ///
  /// * ast_part->mode() が VpiRangeMode::Const でなければ例外を送出する．
  /// * 定数式でなければ EvalError 例外を送出する．
  /// * 評価結果が int でなければ EvalError 例外を送出する．
  RangeVal
  evaluate_range(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstPart& ast_part ///< [in] 範囲指定を表すパーす木
  );


protected:
  //////////////////////////////////////////////////////////////////////
  // その他
  //////////////////////////////////////////////////////////////////////

  /// @brief パラメータ割り当て情報を作る．
  std::vector<ElbParamCon>
  gen_param_con_list(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_head ///< [in] 構文木のヘッダ要素
  );


protected:
  //////////////////////////////////////////////////////////////////////
  // attribute instance の生成関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 構文木要素に対応する属性リストを返す．
  const std::vector<const VlAttribute*>&
  attribute_list(
    const AstBase& ast_obj ///< [in] 元となる構文木要素
  );

  /// @brief 構文木要素に対応する属性リストを返す．
  std::vector<const VlAttribute*>
  attribute_list(
    const AstBase& ast_obj1,
    const AstBase& ast_obj2
  );


protected:
  //////////////////////////////////////////////////////////////////////
  // チェック関数
  //////////////////////////////////////////////////////////////////////

  /// @brief 同名のオブジェクトが定義されていないか調べる．
  ///
  /// エラーの場合には ElbError 例外を送出する．
  void
  check_name(
    const VlScope* parent,        ///< [in] 親のスコープ
    const char* name,             ///< [in] 名前
    const FileRegion& file_region ///< [in] name のファイル位置
  );


protected:
  //////////////////////////////////////////////////////////////////////
  // メンバに対するアクセス
  //////////////////////////////////////////////////////////////////////

  /// @brief Elaborator を返す．
  Elaborator&
  elaborator()
  {
    return mElaborator;
  }

  /// @brief ElbMgr を返す．
  ElbMgr&
  elb_mgr()
  {
    return mElbMgr;
  }

  /// @brief LogMgr を返す．
  LogMgr&
  log_mgr()
  {
    return mLogMgr;
  }


protected:
  //////////////////////////////////////////////////////////////////////
  // 派生クラスから用いられるユーティリティ関数
  //////////////////////////////////////////////////////////////////////

  static
  std::string
  obj_str(
    const VlNamedObj* obj
  )
  {
    std::ostringstream buf;
    buf << obj->full_name()
	<< " ["
	<< std::hex << reinterpret_cast<PtrIntType>(obj) << std::dec
	<< "]";
    return buf.str();
  }


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 本当の生成器
  Elaborator& mElaborator;

  // 生成したオブジェクトを管理するマネージャクラス
  ElbMgr& mElbMgr;

  // ログマネージャ
  LogMgr& mLogMgr;

};

END_NAMESPACE_YM_VERILOG

#endif // ELBPROXY_H
