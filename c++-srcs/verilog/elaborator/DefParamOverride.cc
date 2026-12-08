
/// @file DefParamOverride.cc
/// @brief DefParamOverride の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "DefParamOverride.h"
#include "elaborator/ElbError.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス DefParamOverride
//////////////////////////////////////////////////////////////////////

// @brief 処理を行う．
bool
DefParamOverride::run(
  const VlScope* ulimit
)
{
  // この時点では階層展開が済んでいないため存在しない名前の場合があるので
  // 即エラーとはせずに false を返す．

  auto handle = elb_mgr().find_obj_up(mModule, mAstDefParam, ulimit);
  if ( handle == nullptr ) {
    // 見つからなかった．
    // エラーとは限らない
    return false;
  }

  auto param = handle->parameter();
  if ( param == nullptr ) {
    // 対象がパラメータではなかった．
    try {
      log_mgr().error_not_a_parameter(__FILE__, __LINE__,
				      mAstDefParam.file_region(),
				      mAstDefParam.decompile_name());
    }
    catch ( const ElbError& error ) {
      // ただし無視する．
    }

    // もうこれ以降は処理したくないので true を返す．
    return true;
  }

  if ( param->is_local_param() ) {
    // 対象が localparam だった(書き換えできない)
    try {
      log_mgr().error_localparam_override(__FILE__, __LINE__, mAstDefParam);
    }
    catch ( const ElbError& error ) {
      // ただし無視する．
    }

    // もうこれ以降は処理したくないので true を返す．
    return true;
  }

  auto ast_rhs_expr = mAstDefParam.expr();
  auto value = evaluate_expr(mModule, ast_rhs_expr);

  log_mgr().info_defparam(__FILE__, __LINE__,
			  mAstDefParam.file_region(),
			  param, ast_rhs_expr);
  param->set_init_expr(ast_rhs_expr, value);

  auto dp = elb_mgr().new_DefParam(mModule,
				   mAstItem,
				   mAstDefParam,
				   param, ast_rhs_expr, value);

  return true;
}

END_NAMESPACE_YM_VERILOG
