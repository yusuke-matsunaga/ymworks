
/// @file Ph2_CellHead.cc
/// @brief Ph2_CellHead の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "Ph2_CellHead.h"
#include "elaborator/ElbError.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief cell header の Phase2 用の処理を登録する．
void
ItemGen::phase2_cellhead(
  const VlScope* parent,
  const AstItem& ast_head,
  const ClibCell& cell
)
{
  auto ptr = new Ph2_CellHead(elaborator(), parent, ast_head, cell);
  add_phase2func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph2_CellHead
//////////////////////////////////////////////////////////////////////

// @brief ヘッダを作る．
ElbPrimHead*
Ph2_CellHead::gen_head()
{
  auto prim_head = elb_mgr().new_CellHead(parent(), ast_item(), mCell);
  return prim_head;
}

// @brief instance のチェックを行う．
void
Ph2_CellHead::check_inst(
  const AstInst& ast_inst
)
{
  // ポート数のチェックを行う．
  SizeType port_num = ast_inst.port_list().size();
  if ( port_num > 0 && ast_inst.port_list().front().name() != nullptr ) {
    // 名前による結合
    for ( auto ast_con: ast_inst.port_list() ) {
      auto pin_name = ast_con.name();
      auto pin = mCell.pin(pin_name);
      if ( pin.is_invalid() ) {
	log_mgr().error_pin_name_not_found(__FILE__, __LINE__, ast_con);
      }
    }
  }
  else {
    if ( mCell.pin_num() != port_num ) {
      log_mgr().error_port_num_mismatch(__FILE__, __LINE__, ast_inst);
    }
  }
}

// @brief デバッグ用の名前を返す．
std::string
Ph2_CellHead::name()
{
  std::ostringstream buf;
  buf << "Ph2_CellHead::run( "
      << parent_str()
      << ", "
      << mCell.name()
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
