
/// @file ElbProxy.cc
/// @brief ElbProxy の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ElbProxy.h"
#include "ElbEnv.h"
#include "ElbParamCon.h"
#include "ModuleGen.h"
#include "DeclGen.h"
#include "ItemGen.h"
#include "StmtGen.h"
#include "ExprGen.h"
#include "ExprEval.h"

#include "elaborator/ElbModule.h"
#include "elaborator/ElbExpr.h"
#include "elaborator/ElbPrimary.h"
#include "ym/vl/AstExpr.h"


BEGIN_NAMESPACE_YM_VERILOG

// @brief コンストラクタ
ElbProxy::ElbProxy(
  Elaborator& elab
) : mElaborator{elab},
    mElbMgr{elab.elb_mgr()},
    mLogMgr{elab.log_mgr()}
{
}

// @brief デストラクタ
ElbProxy::~ElbProxy()
{
}

// @brief 対応する宣言に範囲があり，IO宣言に範囲がない記述を認めるか
bool
ElbProxy::allow_empty_io_range()
{
  return mElaborator.mAllowEmptyIORange;
}

// @brief module の中身のうちスコープに関係するインスタンス化を行う．
void
ElbProxy::phase1_module_item(
  ElbModule* module,
  const AstModule& ast_module,
  const std::vector<ElbParamCon>& param_con_list
)
{
  ModuleGen gen(elaborator());
  gen.phase1_module_item(module, ast_module, param_con_list);
}

// @brief parameter と genvar を実体化する．
void
ElbProxy::phase1_decl(
  const VlScope* parent,
  const AstDeclHeadList& ast_head_list,
  bool force_to_local
)
{
  DeclGen gen(elaborator());
  gen.phase1_decl(parent, ast_head_list, force_to_local);
}

// @brief IO宣言要素を実体化する．
void
ElbProxy::instantiate_iodecl(
  ElbModule* module,
  const AstIOHeadList& ast_head_list
)
{
  DeclGen gen(elaborator());
  gen.instantiate_iodecl(module, ast_head_list);
}

// @brief IO宣言要素を実体化する．
void
ElbProxy::instantiate_iodecl(
  ElbTaskFunc* taskfunc,
  const AstIOHeadList& ast_head_list
)
{
  DeclGen gen(elaborator());
  gen.instantiate_iodecl(taskfunc, ast_head_list);
}

// @brief 宣言要素のリストをインスタンス化する．
void
ElbProxy::instantiate_decl(
  const VlScope* parent,
  const AstDeclHeadList& ast_head_list
)
{
  DeclGen gen(elaborator());
  gen.instantiate_decl(parent, ast_head_list);
}

// @brief スコープに関係する要素を実体化する．
void
ElbProxy::phase1_items(
  const VlScope* parent,
  const AstItemList& ast_item_list
)
{
  ItemGen gen(elaborator());
  gen.phase1_items(parent, ast_item_list);
}

// @brief constant function の生成を行う．
const VlTaskFunc*
ElbProxy::instantiate_constant_function(
  const VlScope* parent,
  const AstItem& ast_function
)
{
  ItemGen gen(elaborator());
  return gen.instantiate_constant_function(parent, ast_function);
}

// @brief スコープに関係するステートメントの実体化を行う．
void
ElbProxy::phase1_stmt(
  const VlScope* parent,
  const AstStmt& ast_stmt,
  bool cf
)
{
  StmtGen gen(elaborator());
  gen.phase1_stmt(parent, ast_stmt, cf);
}

// @brief ステートメントの実体化を行う．
const VlStmt*
ElbProxy::instantiate_stmt(
  const VlScope* parent,
  const VlProcess* process,
  const ElbEnv& env,
  const AstStmt& ast_stmt
)
{
  StmtGen gen(elaborator());
  return gen.instantiate_stmt(parent, process, env, ast_stmt);
}

// @brief AstExpr から ElbiExpr を生成する
ElbExpr*
ElbProxy::instantiate_expr(
  const VlScope* parent,
  const ElbEnv& env,
  const AstExpr& ast_expr
)
{
  ExprGen gen(elaborator());
  return gen.instantiate_expr(parent, env, ast_expr);
}

// @brief AstExpr から定数式の ElbExpr を生成する
ElbExpr*
ElbProxy::instantiate_constant_expr(
  const VlScope* parent,
  const AstExpr& ast_expr
)
{
  ExprGen gen(elaborator());
  return gen.instantiate_constant_expr(parent, ast_expr);
}

// @brief AstExpr からイベント式の ElbiExpr を生成する
ElbExpr*
ElbProxy::instantiate_event_expr(
  const VlScope* parent,
  const ElbEnv& env,
  const AstExpr& ast_expr
)
{
  ExprGen gen(elaborator());
  return gen.instantiate_event_expr(parent, env, ast_expr);
}

// @brief AstExpr からシステム関数の引数を生成する．
ElbExpr*
ElbProxy::instantiate_arg(
  const VlScope* parent,
  const ElbEnv& env,
  const AstExpr& ast_expr
)
{
  ExprGen gen(elaborator());
  return gen.instantiate_arg(parent, env, ast_expr);
}

// @brief AstExpr から左辺式を生成する
const VlExpr*
ElbProxy::instantiate_lhs(
  const VlScope* parent,
  const ElbEnv& env,
  const AstExpr& ast_expr
)
{
  ExprGen gen(elaborator());
  return gen.instantiate_lhs(parent, env, ast_expr);
}

// @brief AstExpr から継続的代入文の左辺式を生成する
const VlExpr*
ElbProxy::instantiate_net_lhs(
  const VlScope* parent,
  const AstExpr& ast_expr
)
{
  ExprGen gen(elaborator());
  return gen.instantiate_net_lhs(parent, ast_expr);
}

// @brief AstExpr から右辺式を生成する
ElbExpr*
ElbProxy::instantiate_rhs(
  const VlScope* parent,
  const ElbEnv& env,
  const AstExpr& ast_expr,
  const VlValueType& lhs_type
)
{
  ExprGen gen(elaborator());
  auto expr = gen.instantiate_expr(parent, env, ast_expr);
  // lhs の型を expr に設定する．
  expr->set_reqsize(lhs_type);
  return expr;
}

// @brief AstExpr(primary) から named_event を生成する．
ElbExpr*
ElbProxy::instantiate_namedevent(
  const VlScope* parent,
  const AstExpr& ast_expr
)
{
  ExprGen gen(elaborator());
  return gen.instantiate_namedevent(parent, ast_expr);
}

// @brief AstDelay から ElbExpr を生成する．
const VlDelay*
ElbProxy::instantiate_delay(
  const VlScope* parent,
  const AstDelay& ast_delay
)
{
  ExprGen gen(elaborator());
  return gen.instantiate_delay(parent, ast_delay);
}

// @brief AstOrderedCon から ElbExpr を生成する．
const VlDelay*
ElbProxy::instantiate_delay(
  const VlScope* parent,
  const AstItem& ast_head
)
{
  ExprGen gen(elaborator());
  return gen.instantiate_delay(parent, ast_head);
}

// @brief 定数式の値を評価する．
VlValue
ElbProxy::evaluate_expr(
  const VlScope* parent,
  const AstExpr& ast_expr
)
{
  ExprEval eval(elaborator());
  return eval.evaluate_expr(parent, ast_expr);
}

// @brief 定数式を評価し int 値を返す．
int
ElbProxy::evaluate_int(
  const VlScope* parent,
  const AstExpr& ast_expr
)
{
  ExprEval eval(elaborator());
  return eval.evaluate_int(parent, ast_expr);
}

// @brief 定数式ならばを評価し int 値を返す．
int
ElbProxy::evaluate_int_if_const(
  const VlScope* parent,
  const AstExpr& ast_expr,
  bool& is_const
)
{
  ExprEval eval(elaborator());
  return eval.evaluate_int_if_const(parent, ast_expr, is_const);
}

// @brief 定数式を評価しスカラー値を返す．
VlScalarVal
ElbProxy::evaluate_scalar(
  const VlScope* parent,
  const AstExpr& ast_expr
)
{
  ExprEval eval(elaborator());
  return eval.evaluate_scalar(parent, ast_expr);
}

// @brief 定数式を評価し bool 値を返す．
bool
ElbProxy::evaluate_bool(
  const VlScope* parent,
  const AstExpr& ast_expr
)
{
  ExprEval eval(elaborator());
  return eval.evaluate_bool(parent, ast_expr);
}

// @brief 定数式を評価しビットベクタ値を返す．
BitVector
ElbProxy::evaluate_bitvector(
  const VlScope* parent,
  const AstExpr& ast_expr
)
{
  ExprEval eval(elaborator());
  return eval.evaluate_bitvector(parent, ast_expr);
}

// @brief 範囲を表す式を評価する．
RangeVal
ElbProxy::evaluate_range(
  const VlScope* parent,
  const AstRange& ast_range
)
{
  ExprEval eval(elaborator());
  return eval.evaluate_range(parent, ast_range);
}

// @brief 範囲を表す式を評価する．
RangeVal
ElbProxy::evaluate_range(
  const VlScope* parent,
  const AstPart& ast_part
)
{
  ExprEval eval(elaborator());
  return eval.evaluate_range(parent, ast_part);
}

// @brief パラメータ割り当て情報を作る．
std::vector<ElbParamCon>
ElbProxy::gen_param_con_list(
  const VlScope* parent,
  const AstItem& ast_head
)
{
  std::vector<ElbParamCon> param_con_list;
  auto pa_list = ast_head.paramassign_list();
  for ( auto ast_con: pa_list ) {
    auto ast_expr = ast_con.expr();
    auto value = evaluate_expr(parent, ast_expr);
    param_con_list.push_back({ast_con, ast_expr, value});
  }
  return param_con_list;
}

// @brief 構文木要素に対応する属性リストを返す．
const std::vector<const VlAttribute*>&
ElbProxy::attribute_list(
  const AstBase& ast_obj
)
{
  return elaborator().attribute_list(ast_obj);
}

// @brief 構文木要素に対応する属性リストを返す．
std::vector<const VlAttribute*>
ElbProxy::attribute_list(
  const AstBase& ast_obj1,
  const AstBase& ast_obj2
)
{
  // ans はリファレンスではなく実体のコピー
  auto ans = attribute_list(ast_obj1);
  const auto& ans1 = attribute_list(ast_obj2);
  ans.insert(ans.end(), ans1.begin(), ans1.end());
  return ans;
}

// @brief 同名のオブジェクトが定義されていないか調べる．
void
ElbProxy::check_name(
  const VlScope* parent,
  const char* name,
  const FileRegion& file_region
)
{
  if ( name == nullptr ) {
    return;
  }
  auto prev_obj = find_obj(parent, name);
  if ( prev_obj != nullptr ) {
    log_mgr().error_dup_name(__FILE__, __LINE__,
			     file_region,
			     name,
			     prev_obj->file_region());
  }
}

END_NAMESPACE_YM_VERILOG
