
/// @file VlMgr.cc
/// @brief VlMgr の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/vl/VlMgr.h"

#include "parser/Parser.h"
#include "parser/AstMgr.h"
#include "elaborator/Elaborator.h"
#include "elaborator/ElbMgr.h"
#include "elaborator/ElbUserSystf.h"
#include "common/LogMgr.h"


BEGIN_NAMESPACE_YM_VERILOG

// @brief コンストラクタ
VlMgr::VlMgr() :
  mAstMgr{new AstMgr},
  mElbMgr{new ElbMgr},
  mLogMgr{new LogMgr}
{
}

// @brief デストラクタ
VlMgr::~VlMgr()
{ // AstMgr と ElbMgr の定義が必要なので
} // ヘッダファイル中でインラインにはできない．

// @brief 内容をクリアする．
void
VlMgr::clear()
{
  mAstMgr->clear();
  mElbMgr->clear();
}

// @brief ファイルを読み込む．
bool
VlMgr::read_file(
  const std::string& filename,
  const PathList& searchpath,
  const std::vector<VlLineWatcher*> watcher_list
)
{
  Parser parser(*mAstMgr, *mLogMgr);

  return parser.read_file(filename, searchpath, watcher_list);
}

// @brief 登録されているモジュールのリストを返す．
const std::vector<AstModule>&
VlMgr::ast_module_list() const
{
  return mAstMgr->module_list();
}

// @brief 登録されている UDP のリストを返す．
// @return 登録されている UDP のリスト
const std::vector<AstUdp>&
VlMgr::ast_udp_list() const
{
  return mAstMgr->udp_list();
}

// @brief attribute instance のリストを表す構文木要素を返す．
std::vector<AstAttrInst>
VlMgr::ast_attr_list(
  const AstBase& ast_obj
) const
{
  return mAstMgr->find_attr_list(ast_obj);
}

// @brief エラボレーションを行う．
SizeType
VlMgr::elaborate(
  const ClibCellLibrary& cell_library
)
{
  Elaborator elab(*mElbMgr, *mLogMgr, cell_library);

  elab(*mAstMgr);

  mCellLibrary = cell_library;

  return mLogMgr->error_num();
}

// @brief UDP 定義のリストを返す．
const std::vector<const VlUdpDefn*>&
VlMgr::udp_list() const
{
  return mElbMgr->udp_list();
}

// @brief 名前から UDP 定義を取出す．
const VlUdpDefn*
VlMgr::find_udp(
  const char* name
) const
{
  return mElbMgr->find_udp(name);
}

// @brief topmodule のリストを返す．
const std::vector<const VlModule*>&
VlMgr::topmodule_list() const
{
  return mElbMgr->topmodule_list();
}

// @brief 名前から UserSystf を取出す．
const VlUserSystf*
VlMgr::find_user_systf(
  const char* name
) const
{
  return mElbMgr->find_user_systf(name);
}

// @brief スコープに属する internal scope のリストを取り出す．
const std::vector<const VlScope*>&
VlMgr::find_internalscope_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_internalscope_list(parent);
}

// @brief スコープとタグから宣言要素を取り出す．
const std::vector<const VlDecl*>&
VlMgr::find_decl_list(
  const VlScope* parent,
  int tag
) const
{
  return mElbMgr->find_decl_list(parent, tag);
}

// @brief スコープとタグから宣言要素の配列を取り出す．
const std::vector<const VlDeclArray*>&
VlMgr::find_declarray_list(
  const VlScope* parent,
  int tag
) const
{
  return mElbMgr->find_declarray_list(parent, tag);
}

// @brief スコープに属する defparam のリストを取り出す．
const std::vector<const VlDefParam*>&
VlMgr::find_defparam_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_defparam_list(parent);
}

// @brief スコープに属する param assign のリストを取り出す．
const std::vector<const VlParamAssign*>&
VlMgr::find_paramassign_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_paramassign_list(parent);
}

// @brief スコープに属する module のリストを取り出す．
const std::vector<const VlModule*>&
VlMgr::find_module_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_module_list(parent);
}

// @brief スコープに属する module arrayのリストを取り出す．
const std::vector<const VlModuleArray*>&
VlMgr::find_modulearray_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_modulearray_list(parent);
}

// @brief スコープに属する primitive のリストを取り出す．
const std::vector<const VlPrimitive*>&
VlMgr::find_primitive_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_primitive_list(parent);
}

// @brief スコープに属する primitive array のリストを取り出す．
const std::vector<const VlPrimArray*>&
VlMgr::find_primarray_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_primarray_list(parent);
}

// @brief スコープに属するタスクのリストを取り出す．
const std::vector<const VlTaskFunc*>&
VlMgr::find_task_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_task_list(parent);
}

// @brief スコープに属する関数のリストを取り出す．
const std::vector<const VlTaskFunc*>&
VlMgr::find_function_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_function_list(parent);
}

// @brief スコープに属する continuous assignment のリストを取り出す．
const std::vector<const VlContAssign*>&
VlMgr::find_contassign_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_contassign_list(parent);
}

// @brief スコープに属する process のリストを取り出す．
const std::vector<const VlProcess*>&
VlMgr::find_process_list(
  const VlScope* parent
) const
{
  return mElbMgr->find_process_list(parent);
}

// @brief 属性リストを得る．
const std::vector<const VlAttribute*>&
VlMgr::find_attr(
  const VlObj* obj
) const
{
  return mElbMgr->find_attr(obj);
}

// @brief 内部スコープに関する処理を行う．
void
VlMgr::foreach_internalscope(
  const VlScope* scope,
  std::function<void(const VlScope*)> op
) const
{
  auto& obj_list = find_internalscope_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief 宣言要素に関する処理を行う．
void
VlMgr::foreach_decl(
  const VlScope* scope,
  int tag,
  std::function<void(const VlDecl*)> op
) const
{
  auto& obj_list = find_decl_list(scope, tag);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief 宣言要素の配列に関する処理を行う．
void
VlMgr::foreach_declarray(
  const VlScope* scope,
  int tag,
  std::function<void(const VlDeclArray*)> op
) const
{
  auto& obj_list = find_declarray_list(scope, tag);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief defparam に関する処理を行う．
void
VlMgr::foreach_defparam(
  const VlScope* scope,
  std::function<void(const VlDefParam*)> op
) const
{
  auto& obj_list = find_defparam_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief パラメータ割り当てに関する処理を行う．
void
VlMgr::foreach_paramassign(
  const VlScope* scope,
  std::function<void(const VlParamAssign*)> op
) const
{
  auto& obj_list = find_paramassign_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief モジュールインスタンスに関する処理を行う．
void
VlMgr::foreach_module(
  const VlScope* scope,
  std::function<void(const VlModule*)> op
) const
{
  auto& obj_list = find_module_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief モジュール配列インスタンスに関する処理を行う．
void
VlMgr::foreach_modulearray(
  const VlScope* scope,
  std::function<void(const VlModuleArray*)> op
) const
{
  auto& obj_list = find_modulearray_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief プリミティブインスタンスに関する処理を行う．
void
VlMgr::foreach_primitive(
  const VlScope* scope,
  std::function<void(const VlPrimitive*)> op
) const
{
  auto& obj_list = find_primitive_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief プリミティブ配列インスタンスに関する処理を行う．
void
VlMgr::foreach_primarray(
  const VlScope* scope,
  std::function<void(const VlPrimArray*)> op
) const
{
  auto& obj_list = find_primarray_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief タスクに関する処理を行う．
void
VlMgr::foreach_task(
  const VlScope* scope,
  std::function<void(const VlTaskFunc*)> op
) const
{
  auto& obj_list = find_task_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief 関数に関する処理を行う．
void
VlMgr::foreach_function(
  const VlScope* scope,
  std::function<void(const VlTaskFunc*)> op
) const
{
  auto& obj_list = find_function_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief continuous assignment に関する処理を行う．
void
VlMgr::foreach_contassign(
  const VlScope* scope,
  std::function<void(const VlContAssign*)> op
) const
{
  auto& obj_list = find_contassign_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

// @brief process に関する処理を行う．
void
VlMgr::foreach_process(
  const VlScope* scope,
  std::function<void(const VlProcess*)> op
) const
{
  auto& obj_list = find_process_list(scope);
  for ( auto obj: obj_list ) {
    op(obj);
  }
}

END_NAMESPACE_YM_VERILOG
