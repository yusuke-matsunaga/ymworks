#ifndef ITEMGEN_H
#define ITEMGEN_H

/// @file ItemGen.h
/// @brief ItemGen のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ym/vl/Ast.h"
#include "ym/clib.h"
#include "ElbProxy.h"
#include "elaborator/ElbFwd.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class ItemGen ItemGen.h "ItemGen.h"
/// @brief 構成要素を生成するクラス
//////////////////////////////////////////////////////////////////////
class ItemGen :
  public ElbProxy
{
public:

  /// @brief コンストラクタ
  ItemGen(
    Elaborator& elab ///< [in] 生成器
  ) : ElbProxy(elab)
  {
  }

  /// @brief デストラクタ
  ~ItemGen() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // ItemGen の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief スコープに関係する要素を実体化する．
  void
  phase1_items(
    const VlScope* parent,           ///< [in] 親のスコープ
    const AstItemList& ast_item_list ///< [in] 要素定義のリスト
  );

  /// @brief constant function の生成を行う．
  const VlTaskFunc*
  instantiate_constant_function(
    const VlScope* parent,      ///< [in] 親のスコープ
    const AstItem& ast_function ///< [in] 関数定義
  );


private:
  //////////////////////////////////////////////////////////////////////
  // 下請け関数
  //////////////////////////////////////////////////////////////////////

  /// @brief スコープに関係する要素を実体化する．
  void
  phase1_item(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  );

  /// @brief task/function の生成を行う．
  void
  phase1_taskfunc(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] パース木のタスク/関数定義
  );

  /// @brief ElbTaskFunc を作る．
  ElbTaskFunc*
  new_taskfunc(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] パース木のタスク/関数定義
  );

  /// @brief module/Udp instance の生成を行う
  void
  phase1_muheader(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_head ///< [in] ヘッダ
  );

  /// @brief module instance ヘッダの生成を行う．
  void
  phase1_module_head(
    const VlScope* parent,      ///< [in] 親のスコープ
    const AstItem& ast_head,    ///< [in] ヘッダ
    const AstModule& ast_module ///< [in] モジュールの構文木要素
  );

  /// @brief module instance の生成を行う．
  void
  phase1_module_inst(
    const VlScope* parent,      ///< [in] 親のスコープ
    const AstItem& ast_head,    ///< [in] ヘッダ
    const AstInst& ast_inst,    ///< [in] インスタンス記述
    const AstModule& ast_module ///< [in] モジュールの構文木要素
  );

  /// @brief UDP instance の生成を行う．
  void
  phase1_udp(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_head, ///< [in] ヘッダ
    const VlUdpDefn* udpdefn ///< [in] UDP
  );

  /// @brief cell instance の生成を行う．
  void
  phase1_cell(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_head, ///< [in] ヘッダ
    const ClibCell& cell     ///< [in] セル
  );

  /// @brief AstGenBlock に対応するインスタンスの生成を行う
  void
  phase1_genblock(
    const VlScope* parent,      ///< [in] 親のスコープ
    const AstItem& ast_genblock ///< [in] generate block 定義
  );

  /// @brief generate if に対応するインスタンスの生成を行う
  void
  phase1_genif(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_genif ///< [in] generate if 定義
  );

  /// @brief generate case に対応するインスタンスの生成を行う
  void
  phase1_gencase(
    const VlScope* parent,     ///< [in] 親のスコープ
    const AstItem& ast_gencase ///< [in] generate case 定義
  );

  /// @brief generate for に対応するインスタンスの生成を行う
  void
  phase1_genfor(
    const VlScope* parent,    ///< [in] 親のスコープ
    const AstItem& ast_genfor ///< [in] generate for 定義
  );

  /// @brief generate block の要素でスコープに関連するものの生成を行う．
  ///
  /// と同時の残りの処理をキューに積む．
  void
  phase1_genitem(
    const VlScope* parent,                ///< [in] 親のスコープ
    const AstDeclHeadList& ast_decl_list, ///< [in] パース木の宣言の配列
    const AstItemList& ast_item_list      ///< [in] パース木の要素の配列
  );

  /// @brief module array の Phase1 用の処理を登録する．
  void
  phase1_module_array(
    const VlScope* parent,       ///< [in] 親のスコープ
    const AstModule& ast_module, ///< [in] モジュール定義
    const AstItem& ast_head,     ///< [in] ヘッダ
    const AstInst& ast_inst      ///< [in] インスタンス定義
  );

  /// @brief generate 文 の Phase1 用の処理を登録する．
  void
  phase1_generate(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  );

  /// @brief primitive header の Phase2 用の処理を登録する．
  void
  phase2_primhead(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  );

  /// @brief UDP header の Phase2 用の処理を登録する．
  void
  phase2_udphead(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_head, ///< [in] ヘッダ
    const VlUdpDefn* udpdefn ///< [in] UDP
  );

  /// @brief cell header の Phase2 用の処理を登録する．
  void
  phase2_cellhead(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_head, ///< [in] ヘッダ
    const ClibCell& cell     ///< [in] セル
  );

  /// @brief task/function の Phase2 用の処理を登録する．
  void
  phase2_taskfunc(
    ElbTaskFunc* taskfunc,  ///< [in] タスク/関数本体
    const AstItem& ast_item ///< [in] パース木の関数定義
  );

  /// @brief module の Phase3 用の処理を登録する．
  void
  phase3_module(
    ElbModule* module,           ///< [in] モジュール
    const AstModule& ast_module, ///< [in] モジュール定義
    const AstInst& ast_inst      ///< [in] インスタンス定義
  );

  /// @brief continuous assignment の Phase3 用の処理を登録する．
  void
  phase3_cont_assign(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  );

  /// @brief process の Phase3 用の処理を登録する．
  void
  phase3_process(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  );

  /// @brief task/function の Phase3 用の処理を登録する．
  void
  phase3_taskfunc(
    ElbTaskFunc* taskfunc,  ///< [in] タスク/関数本体
    const AstItem& ast_item ///< [in] パース木の関数定義
  );

  /// @brief デバッグフラグを返す．
  bool
  debug()
  {
    return elaborator().debug_itemgen();
  }

};

END_NAMESPACE_YM_VERILOG

#endif // ITEMGEN_H
