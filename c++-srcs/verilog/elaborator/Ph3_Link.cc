
/// @file Ph3_Link.cc
/// @brief Ph3_Link の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "Ph3_Link.h"


BEGIN_NAMESPACE_YM_VERILOG

// @brief rhs が接続する暗黙のネットを作る．
const VlDecl*
Ph3_Link::new_dst_net(
  const VlScope* parent,
  const AstExpr& ast_expr,
  const VlExpr* rhs
)
{
  auto parent_module = parent->parent_module();
  auto loc = ast_expr.file_region();
  auto expr_size = rhs->bit_size();
  auto net = elb_mgr().new_ImpNet(parent, loc, expr_size);
  auto net_ref = ElbDeclRef(net);
  auto net_expr = elb_mgr().new_Primary(ast_expr, net_ref);
  elb_mgr().new_ContAssign(parent_module, loc, net_expr, rhs);
  return net;
}

// @brief lhs に接続する暗黙のネットを作る．
const VlDecl*
Ph3_Link::new_src_net(
  const VlScope* parent,
  const AstExpr& ast_expr,
  const VlExpr* lhs
)
{
  auto parent_module = parent->parent_module();
  auto loc = ast_expr.file_region();
  auto expr_size = lhs->bit_size();
  auto net = elb_mgr().new_ImpNet(parent, loc, expr_size);
  auto net_ref = ElbDeclRef(net);
  // lhs が単純なプライマリの場合には冗長になるが
  // 場合分けをするのも面倒なので
  if ( lhs->is_primary() ) {
    // net と lhs を接続する．
    auto net_expr = elb_mgr().new_Primary(ast_expr, net_ref);
    elb_mgr().new_ContAssign(parent_module, loc, lhs, net_expr);
  }
  else {
    // net を分割する．
    auto n = lhs->lhs_elem_num();
    SizeType base = 0;
    for ( SizeType i = 0; i < n; ++ i ) {
      auto lhs1 = lhs->lhs_elem(n - i - 1);
      auto width = lhs1->bit_size();
      auto sel = ElbSelecter::new_CONST(width, base);
      auto net_expr = elb_mgr().new_Primary(ast_expr, net_ref, sel);
      elb_mgr().new_ContAssign(parent_module, loc, lhs1, net_expr);
      base += width;
    }
  }
  return net;
}

END_NAMESPACE_YM_VERILOG
