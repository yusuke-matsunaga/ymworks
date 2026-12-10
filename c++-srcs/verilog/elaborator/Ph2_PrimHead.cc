
/// @file Ph2_PrimHead.cc
/// @brief Ph2_PrimHead の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "Ph2_PrimHead.h"
#include "elaborator/ElbError.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief primitive header の Phase2 用の処理を登録する．
void
ItemGen::phase2_primhead(
  const VlScope* parent,
  const AstItem& ast_item
)
{
  auto ptr = new Ph2_PrimHead(elaborator(), parent, ast_item);
  add_phase2func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph2_PrimHead
//////////////////////////////////////////////////////////////////////

// @brief ヘッダを作る．
ElbPrimHead*
Ph2_PrimHead::gen_head()
{
  auto ast_delay = ast_item().delay();
  bool has_delay = ast_delay.is_valid();
  auto prim_head = elb_mgr().new_PrimHead(parent(), ast_item(), has_delay);
  if ( has_delay ) {
    phase3_gate_delay(prim_head, ast_delay);
  }
  return prim_head;
}

// @brief instance のチェックを行う．
void
Ph2_PrimHead::check_inst(
  const AstInst& ast_inst
)
{
  // prim_type からポート数を求める．
  SizeType port_num = ast_inst.port_list().size();
  SizeType output_num;
  SizeType inout_num;
  SizeType input_num;
  switch ( ElbPrimitive::get_port_size(mPrimType, port_num,
				       output_num, inout_num, input_num) ) {
  case -1:
    // ポート結合の数が少ない．
    log_mgr().error_few_gate_conn(__FILE__, __LINE__, ast_inst);

  case 1:
    // ポート結合の数が多い
    log_mgr().error_many_gate_conn(__FILE__, __LINE__, ast_inst);
  }
}

// @brief デバッグ用の名前を返す．
std::string
Ph2_PrimHead::name()
{
  std::ostringstream buf;
  buf << "Ph2_PrimHead::run( "
      << parent_str()
      << ", "
      << mPrimType
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
