#ifndef PH2_UDPHEAD_H
#define PH2_UDPHEAD_H

/// @file Ph2_UdpHead.h
/// @brief Ph2_UdpHead のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "Ph2_HeadBase.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class Ph2_UdpHead Ph2_UdpHead.h "Ph2_UdpHead.h"
/// @brief UDP instance の Phase2 用ファンクタ
//////////////////////////////////////////////////////////////////////
class Ph2_UdpHead :
  public Ph2_HeadBase
{
public:

  /// @brief コンストラクタ
  Ph2_UdpHead(
    Elaborator& elab,        ///< [in] 生成器
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_head, ///< [in] パース木のヘッダ定義
    const VlUdpDefn* udpdefn ///< [in] UDP定義
  ) : Ph2_HeadBase(elab, parent, ast_head),
      mUdpDefn{udpdefn}
  {
  }

  /// @brief デストラクタ
  ~Ph2_UdpHead() = default;


private:
  //////////////////////////////////////////////////////////////////////
  // Ph2_HeadBase の仮想関数
  //////////////////////////////////////////////////////////////////////

  /// @brief ヘッダを作る．
  ElbPrimHead*
  gen_head() override;

  /// @brief instance のチェックを行う．
  void
  check_inst(
    const AstInst& ast_inst ///< [in] パース木のインスタンス定義
  ) override;


private:
  //////////////////////////////////////////////////////////////////////
  // 内部で用いられる関数
  //////////////////////////////////////////////////////////////////////

  /// @brief UDP の遅延値の Phase3 用の処理を登録する．
  void
  phase3_udp_delay(
    ElbPrimHead* prim_head, ///< [in] ゲートプリミティブのヘッダ
    const AstItem& ast_head ///< [in] パース木のインスタンス定義ヘッダ
  );

  /// @brief デバッグ用の名前を返す．
  std::string
  name() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // UDP定義
  const VlUdpDefn* mUdpDefn{nullptr};

};

END_NAMESPACE_YM_VERILOG

#endif // PH2_UDPHEAD_H
