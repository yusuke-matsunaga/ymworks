
/// @file ModuleGen.cc
/// @brief ElbMgr の実装ファイル (module のインスタンス化関係)
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ModuleGen.h"
#include "ElbParamCon.h"
#include "ElbFunc.h"

#include "ym/vl/AstPort.h"
#include "ym/vl/AstInst.h"
#include "ym/vl/AstPart.h"
#include "ym/vl/VlIODecl.h"
#include "elaborator/ElbModule.h"
#include "elaborator/ElbDecl.h"
#include "elaborator/ElbDeclRef.h"
#include "elaborator/ElbSelecter.h"
#include "elaborator/ElbParameter.h"
#include "elaborator/ElbExpr.h"
#include "elaborator/RangeVal.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ModuleGen
//////////////////////////////////////////////////////////////////////

// top module 用の骨組みを作る．
void
ModuleGen::phase1_topmodule(
  const VlScope* toplevel,
  const AstModule& ast_module
)
{
  const auto& file_region = ast_module.file_region();
  auto name = ast_module.name();

  log_mgr().info_topmodule(__FILE__, __LINE__,
			   file_region,
			   name);

  auto prev_obj = find_obj(toplevel, name);
  if ( prev_obj != nullptr ) {
    // トップモジュール名はモジュール定義名なので重複しないはず．
    // (というか重複していたらそれ以前にエラーになっている)
    throw std::logic_error{"prev_obj != nullptr"};
  }

  // モジュール本体の生成
  auto module = elb_mgr().new_Module(toplevel,
				     ast_module,
				     AstItem(),
				     AstInst());

  // attribute instance の生成
  const auto& attr_list = attribute_list(ast_module);
  elb_mgr().reg_attr(module, attr_list);

  log_mgr().info_module(__FILE__, __LINE__, module);

  // 中身のうちスコープに関係する要素の生成
  phase1_module_item(module, ast_module, std::vector<ElbParamCon>());
}

// @brief module の中身のうちスコープに関係する要素のインスタンス化をする．
void
ModuleGen::phase1_module_item(
  ElbModule* module,
  const AstModule& ast_module,
  const std::vector<ElbParamCon>& param_con_list
)
{
  // ループチェック用のフラグを立てる．
  set_instance_mark(ast_module);

  // パラメータポートを実体化する．
  auto has_paramportdecl = !ast_module.paramport_list().empty();
  if ( has_paramportdecl ) {
    phase1_decl(module, ast_module.paramport_list(), false);
  }

  // parameter と genvar を実体化する．
  phase1_decl(module, ast_module.declhead_list(), has_paramportdecl);

  // パラメータの割り当てを作る．
  bool named_con = (!param_con_list.empty() &&
		    param_con_list[0].mAstCon.name() != nullptr);
  // パラメータポートリストの名前を現れた順番に paramport_list に入れる．
  std::vector<const char*> paramport_list;
  if ( named_con ) {
    // 名前による割り当て
    for ( const auto& param_con: param_con_list ) {
      auto ast_con = param_con.mAstCon;
      paramport_list.push_back(ast_con.name());
    }
  }
  else {
    // 順序による割り当て
    if ( has_paramportdecl ) {
      for ( auto ast_param: ast_module.paramport_list() ) {
	for ( auto ast_item: ast_param.item_list() ) {
	  paramport_list.push_back(ast_item.name());
	}
      }
    }
    else {
      for ( auto ast_decl: ast_module.declhead_list() ) {
	if ( ast_decl.type() == AstDeclHead::Param ) {
	  for ( auto ast_item: ast_decl.item_list() ) {
	    paramport_list.push_back(ast_item.name());
	  }
	}
      }
    }
    if ( paramport_list.size() < param_con_list.size() ) {
      // 実際のパラメータの数より割り当てリストの要素数が多い．
      auto last = param_con_list[paramport_list.size()];
      log_mgr().error_too_many_params(__FILE__, __LINE__,
				      last.mAstCon.file_region());
    }
  }

  // param_con を paramport_list の名前と結びつける．
  // named_con の場合には冗長なことをやっている．
  SizeType index = 0;
  for ( const auto& param_con: param_con_list ) {
    auto ast_con = param_con.mAstCon;
    auto name = paramport_list[index]; ++ index;
    auto handle = find_obj(module, name);
    if ( handle == nullptr || handle->type() != VpiObjType::Parameter ) {
      log_mgr().error_param_not_found(__FILE__, __LINE__, ast_con);
    }

    auto param = handle->parameter();
    if ( param == nullptr ) {
      // handle->type() == VpiObjType::Parameter なので起こらないはず．
      throw std::logic_error{"param == nullptr"};
    }

    auto expr = param_con.mExpr;
    auto value = param_con.mValue;
    param->set_init_expr(expr, value);
    // 仮想的な パラメータ割り当て文があるものとみなす．
    auto loc = ast_con.file_region();
    auto pa = elb_mgr().new_NamedParamAssign(module, loc,
					     param, expr, value);
  }

  // それ以外の要素を実体化する．
  phase1_items(module, ast_module.item_list());

  // phase2 で行う処理を登録しておく．
  add_phase2func(ph2_module(module, ast_module));

  // ループチェック用のフラグを下ろす．
  clear_instance_mark(ast_module);
}

END_NAMESPACE_YM_VERILOG
