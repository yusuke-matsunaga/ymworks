
/// @file Ph2_UdpHead.cc
/// @brief Ph2_UdpHead の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ItemGen.h"
#include "Ph2_UdpHead.h"
#include "ym/vl/VlUdpDefn.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス ItemGen
//////////////////////////////////////////////////////////////////////

// @brief UDP header の Phase2 用の処理を登録する．
void
ItemGen::phase2_udphead(
  const VlScope* parent,
  const AstItem& ast_head,
  const VlUdpDefn* udpdefn
)
{
  auto ptr = new Ph2_UdpHead(elaborator(), parent, ast_head, udpdefn);
  add_phase2func(std::unique_ptr<ElbFunc>{ptr});
}


//////////////////////////////////////////////////////////////////////
// クラス Ph2_UdpHead
//////////////////////////////////////////////////////////////////////

// @brief ヘッダを作る．
ElbPrimHead*
Ph2_UdpHead::gen_head()
{
  SizeType param_size = ast_item().paramassign_list().size();
  auto ast_delay = ast_item().delay();
  bool has_delay = ( ast_delay.is_valid() || param_size == 1 );
  auto prim_head = elb_mgr().new_UdpHead(parent(),
					 ast_item(),
					 mUdpDefn,
					 has_delay);
  if ( has_delay ) {
    phase3_udp_delay(prim_head, ast_item());
  }
  return prim_head;
}

// @brief instance のチェックを行う．
void
Ph2_UdpHead::check_inst(
  const AstInst& ast_inst
)
{
  auto port_num = ast_inst.port_list().size();
  if ( port_num > 0 && ast_inst.port_list().front().name() != nullptr ) {
    log_mgr().error_named_port_in_udp_instance(__FILE__, __LINE__, ast_inst);
  }

  if ( mUdpDefn->port_num() != port_num ) {
    log_mgr().error_port_num_mismatch(__FILE__, __LINE__, ast_inst);
  }
}

// @brief デバッグ用の名前を返す．
std::string
Ph2_UdpHead::name()
{
  std::ostringstream buf;
  buf << "Ph2_UdpHead::run( "
      << parent_str()
      << ", "
      << mUdpDefn->def_name()
      << " )";
  return buf.str();
}

END_NAMESPACE_YM_VERILOG
