# ===================================================================
# CMAKE のおまじない
# ===================================================================


# ===================================================================
# プロジェクト名，バージョンの設定
# ===================================================================


# ===================================================================
# オプション
# ===================================================================


# ===================================================================
# パッケージの検査
# ===================================================================


# ===================================================================
# ヘッダファイルの生成
# ===================================================================


# ===================================================================
# インクルードパスの設定
# ===================================================================


# ===================================================================
#  マクロの定義
# ===================================================================


# ===================================================================
# サブディレクトリの設定
# ===================================================================


# ===================================================================
#  ソースの設定
# ===================================================================

set ( elaborator_SOURCES
  ${CMAKE_CURRENT_SOURCE_DIR}/AttrGen.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/DeclGen.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/DeclGen_io.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/DeclGen_net.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Elaborator.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/DefParamOverride.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ElbEnv.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ElbProxy.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ExprGen_funccall.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ExprGen_main.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ExprGen_operation.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ExprGen_primary.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ExprGen_lhs.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ExprEval.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/FuncEval.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ItemGen_generate.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ItemGen_main.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ItemGen_module_inst.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ItemGen_taskfunc.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph1_ModuleArray.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph1_Generate.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph2_Module.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph2_Decl.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph2_TaskFunc.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph2_HeadBase.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph2_PrimHead.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph2_UdpHead.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph2_CellHead.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_ContAssign.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_Process.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_GateDelay.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_UdpDelay.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_Link.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_ModuleArray.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_Module.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_PrimArray.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_Primitive.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_NetAssign.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_NetDelay.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/Ph3_TaskFunc.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ModuleGen.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/ObjDict.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/StmtGen_assign.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/StmtGen_block.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/StmtGen_cond.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/StmtGen_main.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/StmtGen_misc.cc
  ${CMAKE_CURRENT_SOURCE_DIR}/UdpGen.cc
  PARENT_SCOPE
  )


# ===================================================================
#  ターゲットの設定
# ===================================================================
