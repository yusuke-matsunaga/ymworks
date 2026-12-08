
/// @file ItemGen_module_inst.cc
/// @brief ElbMgr の実装ファイル(モジュールインスタンスの実体化)
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "ElbEnv.h"
#include "ElbFunc.h"
#include "ElbParamCon.h"
#include "ym/vl/BitVector.h"
#include "ym/vl/AstModule.h"
#include "ym/vl/AstPort.h"
#include "ym/vl/AstItem.h"
#include "ym/vl/AstInst.h"
#include "ym/vl/AstExpr.h"
#include "ym/vl/VlPort.h"
#include "elaborator/ElbModule.h"
#include "elaborator/ElbModuleArray.h"
#include "elaborator/ElbExpr.h"
#include "elaborator/ElbPrimary.h"
#include "elaborator/RangeVal.h"
#include "elaborator/ElbError.h"

#include "ym/MsgMgr.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// インスタンス関係の instantiate 関数 (変な日本語)
//////////////////////////////////////////////////////////////////////

// @brief module instance のスコープ生成を行う．
void
ItemGen::phase1_muheader(
  const VlScope* parent,
  const AstItem& ast_head
)
{
  auto defname = ast_head.name();

  // モジュールを探す
  auto ast_module = find_moduledef(defname);
  if ( ast_module.is_valid() ) {
    // モジュール定義が見つかった．
    phase1_module_head(parent, ast_head, ast_module);
    return;
  }

  // 次に udp を探す．
  auto udpdefn = elb_mgr().find_udp(defname);
  if ( udpdefn != nullptr ) {
    phase1_udp(parent, ast_head, udpdefn);
    return;
  }

  // 正式な仕様にはないが，セルライブラリを探す．
  auto cell = find_cell(defname);
  if ( cell.is_valid() ) {
    phase1_cell(parent, ast_head, cell);
    return;
  }

  // どれもなければエラー
  log_mgr().error_not_found(__FILE__, __LINE__,
			    ast_head.file_region(),
			    defname);
}

// @brief module instance のヘッダの生成を行う．
void
ItemGen::phase1_module_head(
  const VlScope* parent,
  const AstItem& ast_head,
  const AstModule& ast_module
)
{
  if ( check_instance_mark(ast_module) ) {
    // 依存関係が循環している．
    log_mgr().error_cyclic_dependency(__FILE__, __LINE__, ast_module);
  }

  for ( auto ast_inst: ast_head.inst_list() ) {
    try {
      phase1_module_inst(parent, ast_head, ast_inst, ast_module);
    }
    catch ( const ElbError& error ) {
      // 無視して処理を続ける．
    }
  }
}

// @brief module instance の生成を行う．
void
ItemGen::phase1_module_inst(
  const VlScope* parent,
  const AstItem& ast_head,
  const AstInst& ast_inst,
  const AstModule& ast_module
)
{
  auto name = ast_inst.name();
  if ( name == nullptr ) {
    // 名無しのモジュールインスタンスはない
    log_mgr().error_noname_module(__FILE__, __LINE__, ast_inst);
  }
  // 名前が重複していないかチェックする．
  check_name(parent, name, ast_inst.file_region());

  auto ast_range = ast_inst.range();
  if ( ast_range.is_valid() ) {
    // 配列型は今すぐにはインスタンス化できない．
    add_phase1func(phase1_module_array(parent, ast_module, ast_head, ast_inst));
  }
  else {
    // 単一の要素
    auto module1 = elb_mgr().new_Module(parent,
					ast_module,
					ast_head,
					ast_inst);

    // attribute instance の生成
    auto attr_list = attribute_list(ast_module, ast_head);
    elb_mgr().reg_attr(module1, attr_list);

    {
      std::ostringstream buf;
      buf << "\"" << module1->full_name() << "\" has been created.";
      MsgMgr::put_msg(__FILE__, __LINE__,
		      ast_inst.file_region(),
		      MsgType::Info,
		      "ELAB",
		      buf.str());
    }

    // パラメータ割り当て式の生成
    auto param_con_list = gen_param_con_list(parent, ast_head);
    phase1_module_item(module1, ast_module, param_con_list);

    add_phase3func(phase3_module(module1, ast_module, ast_inst));
  }
}

// @brief UDP instance の生成を行う．
void
ItemGen::phase1_udp(
  const VlScope* parent,
  const AstItem& ast_head,
  const VlUdpDefn* udpdefn
)
{
  // この場合, mParamList は空でなければならない．
  // 問題は delay が mParamList に見える場合があるということ．
  auto pa_list = ast_head.paramassign_list();
  auto param_size = pa_list.size();
  auto ast_delay = ast_head.delay();
  if ( param_size > 0 && pa_list.front().name() != nullptr ) {
    log_mgr().error_udp_with_paramassign(__FILE__, __LINE__, ast_head);
  }
  if ( (ast_delay.is_valid() && param_size > 0) || param_size > 1 ) {
    log_mgr().error_udp_with_paramassign(__FILE__, __LINE__, ast_head);
  }
  // 順序付き paramassign が一つだけの場合は delay の場合があるので
  // ここではエラーにしない．

  // 今すぐには処理できないのでキューに積む．
  add_phase2func(phase2_udphead(parent, ast_head, udpdefn));
}

// @brief cell instance の生成を行う．
void
ItemGen::phase1_cell(
  const VlScope* parent,
  const AstItem& ast_head,
  const ClibCell& cell
)
{
  // この場合, parameter 割り当てリストは空でなければならない．
  auto pa_list = ast_head.paramassign_list();
  if ( pa_list.size() > 0 ) {
    log_mgr().error_cell_with_paramassign(__FILE__, __LINE__, ast_head);
  }

  // 今すぐには処理できないのでキューに積む．
  add_phase2func(phase2_cellhead(parent, ast_head, cell));
}

END_NAMESPACE_YM_VERILOG
