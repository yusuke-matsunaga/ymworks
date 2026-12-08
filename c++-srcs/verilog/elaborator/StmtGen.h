#ifndef STMTGEN_H
#define STMTGEN_H

/// @file StmtGen.h
/// @brief StmtGen のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "ym/vl/Ast.h"
#include "ElbProxy.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class StmtGen StmtGen.h "StmtGen.h"
/// @brief ElbStmt を生成するクラス
//////////////////////////////////////////////////////////////////////
class StmtGen :
  public ElbProxy
{
public:

  /// @brief コンストラクタ
  StmtGen(
    Elaborator& elab ///< [in] 生成器
  ) : ElbProxy(elab)
  {
  }

  /// @brief デストラクタ
  ~StmtGen() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // StmtGen の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief スコープに関係するステートメントの実体化を行う．
  void
  phase1_stmt(
    const VlScope* parent,   ///< [in] 親のスコープ
    const AstStmt& ast_stmt, ///< [in] 対象のステートメント
    bool cf = false          ///< [in] constant function 中のステートメントの時 true
  );

  /// @brief ステートメントの実体化を行う．
  ///
  /// ast_stmt が nullptr の時は nullptr を返す．
  const VlStmt*
  instantiate_stmt(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス
    const ElbEnv& env,        ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );


private:
  //////////////////////////////////////////////////////////////////////
  // 下請け関数
  //////////////////////////////////////////////////////////////////////

  /// @brief disable statement の実体化を行う．
  const VlStmt*
  instantiate_disable(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief enable の実体化を行う．
  const VlStmt*
  instantiate_enable(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,        ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief system enable 文の実体化を行う．
  const VlStmt*
  instantiate_sysenable(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief delay / event control statement の実体化を行う．
  const VlStmt*
  instantiate_ctrlstmt(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// 代入文のインスタンス化を行う．
  const VlStmt*
  instantiate_assign(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt,  ///< [in] 対象のステートメント
    bool block                ///< [in] ブロッキング代入の時 true
  );

  /// @brief instantiate_assign() の下請け関数
  void
  instantiate_assign_sub(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const AstStmt& ast_stmt,  ///< [in] 対象のステートメント
    const VlExpr* lhs,        ///< [in] 左辺式
    const VlExpr* rhs,        ///< [in] 右辺式
    bool block,               ///< [in] ブロッキング代入の時 true
    const VlControl* control  ///< [in] コントロール
  );

  /// @brief コントロールを生成する．
  const VlControl*
  instantiate_control(
    const VlScope* parent,        ///< [in] 親のスコープ
    const ElbEnv& env,	          ///< [in] 親のプロセス (or nullptr)
    const AstControl& ast_control ///< [in] パース木のコントロール定義
  );

  /// @brief event statement の実体化を行う．
  const VlStmt*
  instantiate_eventstmt(
    const VlScope* parent,      ///< [in] 親のスコープ
    const VlProcess* process,   ///< [in] 親のプロセス (or nullptr)
    const AstStmt& ast_stmt     ///< [in] 対象のステートメント
  );

  /// @brief null statement の実体化を行う．
  const VlStmt*
  instantiate_nullstmt(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief if 文の生成を行う．
  const VlStmt*
  instantiate_if(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief case 文の実体化を行う．
  const VlStmt*
  instantiate_case(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief wait 文の実体化を行う．
  const VlStmt*
  instantiate_wait(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief forever 文のインスタンス化を行う．
  const VlStmt*
  instantiate_forever(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief repeat 文のインスタンス化を行う．
  const VlStmt*
  instantiate_repeat(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief while 文のインスタンス化を行う．
  const VlStmt*
  instantiate_while(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief for 文のインスタンス化を行う．
  const VlStmt*
  instantiate_for(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief procedural continuous assign 文のインスタンス化を行う．
  const VlStmt*
  instantiate_pca(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief deassign 文のインスタンス化を行う．
  const VlStmt*
  instantiate_deassign(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief force 文のインスタンス化を行う．
  const VlStmt*
  instantiate_force(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief release 文のインスタンス化を行う．
  const VlStmt*
  instantiate_release(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief parallel block のインスタンス化を行う．
  const VlStmt*
  instantiate_parblock(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief sequential block のインスタンス化を行う．
  const VlStmt*
  instantiate_seqblock(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

#if 0
  /// @brief ブロックスコープ内の宣言要素の生成を行う．
  void
  phase2_namedblock(
    const VlScope* parent,
    AstDeclHeadList ast_head_list
  );
#endif

  /// @brief 名前つき parallel block のインスタンス化を行う．
  const VlStmt*
  instantiate_namedparblock(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief 名前つき sequential block のインスタンス化を行う．
  const VlStmt*
  instantiate_namedseqblock(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief Stmt のリストのインスタンス化を行う．
  ///
  /// ast_stmt はブロック系のステートメント
  std::vector<const VlStmt*>
  instantiate_stmt_list(
    const VlScope* parent,    ///< [in] 親のスコープ
    const VlProcess* process, ///< [in] 親のプロセス (or nullptr)
    const ElbEnv& env,	      ///< [in] 生成時の環境
    const AstStmt& ast_stmt   ///< [in] 対象のステートメント
  );

  /// @brief ステートメントブロックのスコープを生成する．
  const VlScope*
  new_StmtBlockScope(
    const VlScope* parent,  ///< [in] 親のスコープ
    const AstStmt& ast_stmt ///< [in] 対応するパース木の要素
  );

};

END_NAMESPACE_YM_VERILOG

#endif // STMTGEN_H
