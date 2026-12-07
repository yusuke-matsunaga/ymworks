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

struct DefParamStub;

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
  );

  /// @brief デストラクタ
  ~ItemGen();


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

  /// @brief defparam 文によるパラメータ割り当てを行う．
  /// @return 該当するパラメータが見つかったら true を返す．
  bool
  defparam_override(
    const DefParamStub& stub, ///< [in] defparam 文の情報
    const VlScope* ulimit     ///< [in] スコープの上限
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


private:
  //////////////////////////////////////////////////////////////////////
  // continuous assignment 関係
  //////////////////////////////////////////////////////////////////////

  /// @brief continuous assignment のスタブを作る．
  ElbStub*
  cont_assign_stub(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  )
  {
    return make_stub<ItemGen,
		     const VlScope*,
		     AstItem,
		     const VlScope*,
		     const AstItem&>(this,
				     &ItemGen::instantiate_cont_assign_head,
				     parent, ast_item);
  }

  /// @brief continous assignment ヘッダの生成を行う.
  void
  instantiate_cont_assign_head(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_head ///< [in] ヘッダ
  );

  /// @brief continous assignment に関連した式の名前解決を行う．
  void
  instantiate_cont_assign(
    const VlScope* parent,               ///< [in] 親のスコープ
    const AstContAssign& ast_contassign, ///< [in] パース木の定義
    ElbCaHead* ca_head                   ///< [in] ヘッダ
  );


private:
  //////////////////////////////////////////////////////////////////////
  // process 関係
  //////////////////////////////////////////////////////////////////////

  /// @brief process のスタブを作る．
  ElbStub*
  process_stub(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  )
  {
    return make_stub<ItemGen,
		     const VlScope*,
		     AstItem,
		     const VlScope*,
		     const AstItem&>(this,
				     &ItemGen::instantiate_process,
				     parent, ast_item);
  }

  /// @brief process 文の生成を行う．
  void
  instantiate_process(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] パース木の定義
  );


private:
  //////////////////////////////////////////////////////////////////////
  // task/function 関係
  //////////////////////////////////////////////////////////////////////

  /// @brief task/function の生成を行う．
  void
  phase1_tf(
    const VlScope* parent, ///< [in] 親のスコープ
    const AstItem& ast_tf  ///< [in] タスク/関数定義
  );

  /// @brief phase2_tf() 用のスタブを作る．
  ElbStub*
  make_phase2_tf_stub(
    ElbTaskFunc* taskfunc,  ///< [in] タスク/関数本体
    const AstItem& ast_item ///< [in] パース木の関数定義
  )
  {
    return make_stub<ItemGen,
		     ElbTaskFunc*,
		     AstItem,
		     ElbTaskFunc*,
		     const AstItem&>(this, &ItemGen::phase2_tf,
				     taskfunc, ast_item);
  }

  /// @param[in] task/function 内の宣言要素の生成を行う．
  void
  phase2_tf(
    ElbTaskFunc* taskfunc,  ///< [in] タスク/関数本体
    const AstItem& ast_item ///< [in] パース木の関数定義
  );

  /// @brief phase3_tf() 用のスタブを作る．
  ElbStub*
  make_phase3_tf_stub(
    ElbTaskFunc* taskfunc,  ///< [in] タスク/関数本体
    const AstItem& ast_item ///< [in] パース木の関数定義
  )
  {
    return make_stub<ItemGen,
		     ElbTaskFunc*,
		     AstItem,
		     ElbTaskFunc*,
		     const AstItem&>(this, &ItemGen::phase3_tf,
				     taskfunc, ast_item);
  }

  /// @param[in] task/function 内のステートメントの生成を行う．
  void
  phase3_tf(
    ElbTaskFunc* task,      ///< [in] タスク/関数本体
    const AstItem& ast_item ///< [in] パース木の関数定義
  );


private:
  //////////////////////////////////////////////////////////////////////
  // module/UDP instance のヘッダ
  //////////////////////////////////////////////////////////////////////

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


private:
  //////////////////////////////////////////////////////////////////////
  // module array instance 関係
  //////////////////////////////////////////////////////////////////////

  /// @brief phase1_module_array() 用のスタブを作る．
  ElbStub*
  make_module_array_stub(
    const VlScope* parent,       ///< [in] 親のスコープ
    const AstModule& ast_module, ///< [in] モジュール定義
    const AstItem& ast_head,     ///< [in] ヘッダ
    const AstInst& ast_inst      ///< [in] インスタンス定義
  )
  {
    return make_stub<ItemGen,
		     const VlScope*,
		     AstModule,
		     AstItem,
		     AstInst,
		     const VlScope*,
		     const AstModule&,
		     const AstItem&,
		     const AstInst&>(this, &ItemGen::phase1_module_array,
				     parent, ast_module, ast_head, ast_inst);
  }

  /// @brief module array のインスタンス化を行う．
  void
  phase1_module_array(
    const VlScope* parent,       ///< [in] 親のスコープ
    const AstModule& ast_module, ///< [in] モジュール定義
    const AstItem& ast_head,     ///< [in] ヘッダ
    const AstInst& ast_inst      ///< [in] インスタンス定義
  );


  /// @brief link_module_array() 用のスタブを作る．
  ElbStub*
  make_link_module_array_stub(
    ElbModuleArray* module_array, ///< [in] モジュール配列
    const AstModule& ast_module,  ///< [in] モジュール定義
    const AstInst& ast_inst       ///< [in] インスタンス定義
  )
  {
    return make_stub<ItemGen,
		     ElbModuleArray*,
		     AstModule,
		     AstInst,
		     ElbModuleArray*,
		     const AstModule&,
		     const AstInst&>(this, &ItemGen::link_module_array,
				     module_array, ast_module, ast_inst);
  }

  /// @brief module array instance の入出力端子の接続を行う．
  void
  link_module_array(
    ElbModuleArray* module_array, ///< [in] モジュール配列
    const AstModule& ast_module,  ///< [in] モジュール定義
    const AstInst& ast_inst       ///< [in] インスタンス定義
  );

  /// @brief module array のポートの結合を行う．
  void
  link_module_array_port(
    ElbModuleArray* module_array, ///< [in] モジュール配列
    const VlPort* port,           ///< [in] ポート
    const AstExpr& ast_expr,      ///< [in] 接続する式
    bool conn_by_name             ///< [in] 名前による結合の場合 true にする．
  );

  /// @brief link_module() 用のスタブを作る．
  ElbStub*
  make_link_module_stub(
    ElbModule* module,           ///< [in] モジュール
    const AstModule& ast_module, ///< [in] モジュール定義
    const AstInst& ast_inst      ///< [in] インスタンス定義
  )
  {
    return make_stub<ItemGen,
		     ElbModule*,
		     AstModule,
		     AstInst,
		     ElbModule*,
		     const AstModule&,
		     const AstInst&>(this, &ItemGen::link_module,
				     module, ast_module, ast_inst);
  }


private:
  //////////////////////////////////////////////////////////////////////
  // module instance 関係
  //////////////////////////////////////////////////////////////////////

  /// @brief module instance の入出力端子の接続を行う．
  void
  link_module(
    ElbModule* module,           ///< [in] モジュール
    const AstModule& ast_module, ///< [in] モジュール定義
    const AstInst& ast_inst      ///< [in] インスタンス定義
  );

  /// @brief module instance のポートの結合を行う．
  void
  link_module_port(
    ElbModule* module,       ///< [in] モジュール
    const VlPort* port,      ///< [in] ポート
    const AstExpr& ast_expr, ///< [in] 接続する式
    bool conn_by_name        ///< [in] 名前による結合の場合 true にする．
  );

  /// @brief rhs が接続する暗黙のネットを作る．
  const VlDecl*
  new_dst_net(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstExpr& ast_expr, ///< [in] 元の構文木要素
    const VlExpr* rhs        ///< [in] 右辺式
  );

  /// @brief lhs に接続する暗黙のネットを作る．
  const VlDecl*
  new_src_net(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstExpr& ast_expr, ///< [in] 元の構文木要素
    const VlExpr* lhs        ///< [in] 左辺式
  );


private:
  //////////////////////////////////////////////////////////////////////
  // primitive instance 関係
  //////////////////////////////////////////////////////////////////////

  /// @brief primitive instance のスタブを作る．
  ElbStub*
  primheader_stub(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  )
  {
    return make_stub<ItemGen,
		     const VlScope*,
		     AstItem,
		     const VlScope*,
		     const AstItem&>(this,
				     &ItemGen::instantiate_primheader,
				     parent, ast_item);
  }


  /// @brief primitive instance ヘッダの生成を行う
  void
  instantiate_primheader(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_head ///< [in] ヘッダ
  );

  /// @brief primitive instance のチェックを行う．
  void
  check_priminst(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstInst& ast_inst, ///< [in] パース木のインスタンス定義
    VpiPrimType prim_type    ///< [in] プリミティブタイプ
  );

  /// @brief instantiate_udpheader() 用のスタブを作る．
  ElbStub*
  make_udpheader_stub(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_head, ///< [in] ヘッダ
    const VlUdpDefn* udpdefn ///< [in] UDP
  )
  {
    return make_stub<ItemGen,
		     const VlScope*,
		     AstItem,
		     const VlUdpDefn*,
		     const VlScope*,
		     const AstItem&,
		     const VlUdpDefn*>(this, &ItemGen::instantiate_udpheader,
				       parent, ast_head, udpdefn);
  }

  /// @brief UDP instance ヘッダの生成を行う
  void
  instantiate_udpheader(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_head, ///< [in] パース木のヘッダ定義
    const VlUdpDefn* udpdefn ///< [in] UDP
  );

  /// @brief UDP instance のチェックを行う．
  void
  check_udpinst(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstInst& ast_inst, ///< [in] パース木のインスタンス定義
    const VlUdpDefn* udpdefn ///< [in] UDP
  );

  /// @brief instantiate_cell() 用のスタブを作る．
  ElbStub*
  make_cell_stub(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_head, ///< [in] ヘッダ
    const ClibCell& cell     ///< [in] セル
  )
  {
    return make_stub<ItemGen,
		     const VlScope*,
		     AstItem,
		     ClibCell,
		     const VlScope*,
		     const AstItem&,
		     const ClibCell&>(this, &ItemGen::instantiate_cellhead,
				      parent, ast_head, cell);
  }

  /// @brief セル instance ヘッダの生成を行う
  void
  instantiate_cellhead(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_head, ///< [in] パース木のヘッダ定義
    const ClibCell& cell     ///< [in] セル
  );

  /// @brief セル instance のチェックを行う．
  void
  check_cellinst(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstInst& ast_inst, ///< [in] パース木のインスタンス定義
    const ClibCell& cell     ///< [in] セル
  );

  /// @brief instance 生成の共通処理
  void
  instantiate_inst(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstItem& ast_head, ///< [in] パース木のヘッダ定義
    const AstInst& ast_inst, ///< [in] パース木のインスタンス定義
    ElbPrimHead* prim_head   ///< [in] ヘッダ
  );


private:
  //////////////////////////////////////////////////////////////////////
  // link_XXX_delay()
  //////////////////////////////////////////////////////////////////////

  /// @brief link_gate_delay() 用のスタブを作る．
  ElbStub*
  make_gate_delay_stub(
    ElbPrimHead* prim_head,   ///< [in] ゲートプリミティブのヘッダ
    const AstDelay& ast_delay ///< [in] パース木の遅延式
  )
  {
    return make_stub<ItemGen,
		     ElbPrimHead*,
		     AstDelay,
		     ElbPrimHead*,
		     const AstDelay&>(this, &ItemGen::link_gate_delay,
				      prim_head, ast_delay);
  }

  /// @brief gate delay の生成を行う
  void
  link_gate_delay(
    ElbPrimHead* prim_head,   ///< [in] ゲートプリミティブのヘッダ
    const AstDelay& ast_delay ///< [in] パース木の遅延式
  );

  /// @brief link_udp_delay() 用のスタブを作る．
  ElbStub*
  make_udp_delay_stub(
    ElbPrimHead* prim_head, ///< [in] ゲートプリミティブのヘッダ
    const AstItem& ast_head ///< [in] パース木のインスタンス定義ヘッダ
  )
  {
    return make_stub<ItemGen,
		     ElbPrimHead*,
		     AstItem,
		     ElbPrimHead*,
		     const AstItem&>(this, &ItemGen::link_udp_delay,
				     prim_head, ast_head);
  }

  /// @brief UDP instance に付随する遅延式の生成を行う．
  void
  link_udp_delay(
    ElbPrimHead* prim_head, ///< [in] ゲートプリミティブのヘッダ
    const AstItem& ast_head ///< [in] パース木のインスタンス定義ヘッダ
  );


private:
  //////////////////////////////////////////////////////////////////////
  // primitive array の接続を行う．
  //////////////////////////////////////////////////////////////////////

  /// @brief link_prim_array() 用のスタブを作る．
  ElbStub*
  make_prim_array_stub(
    ElbPrimArray* prim_array, ///< [in] プリミティブ配列
    const AstInst& ast_inst   ///< [in] インスタンス定義
  )
  {
    return make_stub<ItemGen,
		     ElbPrimArray*,
		     AstInst,
		     ElbPrimArray*,
		     const AstInst&>(this, &ItemGen::link_prim_array,
				     prim_array, ast_inst);
  }

  /// @brief gate array instance で使われている式の名前解決を行う．
  void
  link_prim_array(
    ElbPrimArray* prim_array, ///< [in] プリミティブ配列
    const AstInst& ast_inst   ///< [in] インスタンス定義
  );

  /// @brief cell array instance で使われている式の名前解決を行う．
  void
  link_cell_array(
    ElbPrimArray* prim_array, ///< [in] プリミティブ配列
    const AstInst& ast_inst,  ///< [in]インスタンス定義
    const ClibCell& cell     ///< [in] セル
  );

  /// @brief プリミティブ配列のポートの結合を行う．
  void
  link_prim_array_port(
    ElbPrimArray* prim_array, ///< [in] プリミティブ配列
    SizeType index,           ///< [in] ポート番号
    const AstExpr& ast_expr   ///< [in] 結合する式
  );

  /// @brief プリミティブ配列の入力ポートの結合を行う．
  void
  link_prim_array_input_port(
    ElbPrimArray* prim_array, ///< [in] プリミティブ配列
    SizeType index,           ///< [in] ポート番号
    const AstExpr& ast_expr   ///< [in] 結合する式
  );

  /// @brief プリミティブ配列の出力ポートの結合を行う．
  void
  link_prim_array_output_port(
    ElbPrimArray* prim_array, ///< [in] プリミティブ配列
    SizeType index,           ///< [in] ポート番号
    const AstExpr& ast_expr   ///< [in] 結合する式
  );


private:
  //////////////////////////////////////////////////////////////////////
  // primitive の接続を行う．
  //////////////////////////////////////////////////////////////////////

  /// @brief link_primitive 用のスタブを作る．
  ElbStub*
  make_primitive_stub(
    ElbPrimitive* primitive, ///< [in] プリミティブ配列
    const AstInst& ast_inst  ///< [in] インスタンス定義
  )
  {
    return make_stub<ItemGen,
		     ElbPrimitive*,
		     AstInst,
		     ElbPrimitive*,
		     const AstInst&>(this, &ItemGen::link_primitive,
				     primitive, ast_inst);
  }

  /// @brief gate instance で使われている式の名前解決を行う．
  void
  link_primitive(
    ElbPrimitive* primitive, ///< [in] プリミティブ配列
    const AstInst& ast_inst  ///< [in] インスタンス定義
  );

  /// @brief cell instance で使われている式の名前解決を行う．
  void
  link_cell(
    ElbPrimitive* primitive, ///< [in] プリミティブ
    const AstInst& ast_inst, ///< [in] インスタンス定義
    const ClibCell& cell     ///< [in] セル
  );

  /// @brief プリミティブのポートの結合を行う．
  void
  link_primitive_port(
    ElbPrimitive* primitive, ///< [in] プリミティブ
    SizeType index,          ///< [in] ポート番号
    const AstExpr& ast_expr  ///< [in] 結合する式
  );

  /// @brief プリミティブの入力ポートの結合を行う．
  void
  link_primitive_input_port(
    ElbPrimitive* primitive, ///< [in] プリミティブ
    SizeType index,          ///< [in] ポート番号
    const AstExpr& ast_expr  ///< [in] 結合する式
  );

  /// @brief プリミティブの出力ポートの結合を行う．
  void
  link_primitive_output_port(
    ElbPrimitive* primitive, ///< [in] プリミティブ
    SizeType index,          ///< [in] ポート番号
    const AstExpr& ast_expr  ///< [in] 結合する式
  );


private:
  //////////////////////////////////////////////////////////////////////
  // generate 関係
  //////////////////////////////////////////////////////////////////////

  /// @brief phase1_generate のスタブを作る．
  ElbStub*
  generate_stub(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_item ///< [in] 要素定義
  )
  {
    return make_stub<ItemGen,
		     const VlScope*,
		     AstItem,
		     const VlScope*,
		     const AstItem&>(this,
				     &ItemGen::phase1_generate,
				     parent, ast_item);
  }

  /// @brief generate block を実際にインスタンス化を行う．
  void
  phase1_generate(
    const VlScope* parent,      ///< [in] 親のスコープ
    const AstItem& ast_genblock ///< [in] generate block 定義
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

  /// @brief パラメータ割り当て情報を作る．
  std::vector<ElbParamCon>
  gen_param_con_list(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstItem& ast_head ///< [in] 構文木のヘッダ要素
  );

};

END_NAMESPACE_YM_VERILOG

#endif // ITEMGEN_H
