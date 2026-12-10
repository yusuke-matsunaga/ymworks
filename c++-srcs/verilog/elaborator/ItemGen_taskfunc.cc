
/// @file ItemGen_taskfunc.cc
/// @brief ElbMgr の実装ファイル(タスク/関数の実体化)
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2005-2010, 2014, 2020 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "ElbEnv.h"
#include "ElbFunc.h"

#include "ym/vl/AstItem.h"
#include "elaborator/ElbDecl.h"
#include "elaborator/ElbTaskFunc.h"
#include "elaborator/RangeVal.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// task/function 関係の instantiate 関数
//////////////////////////////////////////////////////////////////////

// @brief task/function の生成を行う．
void
ItemGen::phase1_taskfunc(
  const VlScope* parent,
  const AstItem& ast_item
)
{
  if ( debug() ) {
    std::cerr << std::endl
	      << "phase1_taskfunc( "
	      << parent->full_name()
	      << " ["
	      << std::hex << reinterpret_cast<PtrIntType>(parent) << std::dec
	      << "], "
	      << ast_item.name() << " )" << std::endl
	      << std::endl;
  }

  auto taskfunc = new_taskfunc(parent, ast_item);

  // 宣言要素の生成(phase1 では parameter と genvar のみ)
  phase1_decl(taskfunc, ast_item.declhead_list(), false);

  // attribute instance の生成
  auto attr_list = attribute_list(ast_item);
  elb_mgr().reg_attr(taskfunc, attr_list);

  log_mgr().info_taskfunc(__FILE__, __LINE__, taskfunc);

  // 本体のステートメント内部のスコープの生成
  auto ast_body = ast_item.body();
  phase1_stmt(taskfunc, ast_body);

  // 残りの仕事は phase2, phase3 で行う．
  phase2_taskfunc(taskfunc, ast_item);
  phase3_taskfunc(taskfunc, ast_item);

  if ( debug() ) {
    std::cerr << "phase1_taskfunc( "
	      << parent->full_name()
	      << " ["
	      << std::hex << reinterpret_cast<PtrIntType>(parent) << std::dec
	      << "], "
	      << ast_item.name() << " )"
	      << " end"
	      << std::endl;
  }
}

// @brief ElbTaskFunc を作る．
ElbTaskFunc*
ItemGen::new_taskfunc(
  const VlScope* parent,
  const AstItem& ast_item
)
{
  if ( ast_item.type() == AstItem::Task ) {
    return elb_mgr().new_Task(parent, ast_item);
  }

  if ( ast_item.type() == AstItem::Func ) {
    auto ast_range = ast_item.range();
    if ( ast_range.is_valid() ) {
      auto range = evaluate_range(parent, ast_range);
      return elb_mgr().new_Function(parent, ast_item,
				    ast_range, range, false);
    }
    else {
      return elb_mgr().new_Function(parent, ast_item, false);
    }
  }

  throw std::logic_error{"ItemGen::new_taskfunc(): Never be reached"};
}

// @brief constant function の生成を行う．
const VlTaskFunc*
ItemGen::instantiate_constant_function(
  const VlScope* parent,
  const AstItem& ast_function
)
{
  // 基本的には phase1_tf(), phase2_tf(), phase3_tf() と同じことを
  // やっているが，ElbConstantFunctionEnv を用いているところが異なる．
  if ( debug() ) {
    std::cerr << std::endl
	      << "instantiate_constant_function( "
	      << parent->full_name()
	      << " ["
	      << std::hex << reinterpret_cast<PtrIntType>(parent) << std::dec
	      << "] , "
	      << ast_function.name() << " )" << std::endl
	      << std::endl;
  }

  auto ast_range = ast_function.range();

  auto func = (ElbTaskFunc*)nullptr;
  auto scope = (const VlScope*)nullptr;
  auto head = (ElbDeclHead*)nullptr;
  if ( ast_range.is_valid() ) {
    auto range = evaluate_range(parent, ast_range);
    func = elb_mgr().new_Function(parent, ast_function,
				  ast_range, range, true);
    head = elb_mgr().new_DeclHead(func, ast_function,
				  ast_range, range);
  }
  else {
    func = elb_mgr().new_Function(parent, ast_function, true);
    head = elb_mgr().new_DeclHead(func, ast_function);
  }
  if ( func == nullptr ) {
    throw std::logic_error{"func == nullptr"};
  }
  if ( head == nullptr ) {
    throw std::logic_error{"head == nullptr"};
  }

  // 登録しておく．
  reg_constant_function(func);

  // parameter の生成
  phase1_decl(func, ast_function.declhead_list(), false);

  // 宣言要素の生成
  instantiate_decl(func, ast_function.declhead_list());

  // 関数名と同名の変数の生成
  int tag{ (ast_function.data_type() == VpiVarType::None) ? vpiReg : vpiVariables };
  auto decl = elb_mgr().new_Decl(tag, head, ast_function);

  func->set_ovar(decl);

  // 入出力の生成
  instantiate_iodecl(func, ast_function.iohead_list());

  // 本体のステートメント内部のスコープの生成
  auto ast_body = ast_function.body();
  phase1_stmt(func, ast_body, true);

  // 本体のステートメントの生成
  ElbConstantFunctionEnv env(scope);
  auto body = instantiate_stmt(scope, nullptr, env, ast_body);
  if ( body ) {
    func->set_stmt(body);
  }

  if ( debug() ) {
    std::cerr << "instantiate_constant_function( "
	      << parent->full_name()
	      << " ["
	      << std::hex << reinterpret_cast<PtrIntType>(parent) << std::dec
	      << "] , "
	      << ast_function.name() << " )"
	      << " end"
	      << std::endl;
  }

  return func;
}

END_NAMESPACE_YM_VERILOG
