
/// @file TagDict.cc
/// @brief TagDict の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "elaborator/TagDict.h"
#include "TagDictCell.h"
#include "ym/vl/VlNamedObj.h"
#include "ym/vl/VlContAssign.h"
#include "ym/vl/VlDecl.h"
#include "ym/vl/VlDeclArray.h"
#include "ym/vl/VlModule.h"
#include "ym/vl/VlScope.h"
#include "ym/vl/VlParamAssign.h"
#include "ym/vl/VlPrimitive.h"
#include "ym/vl/VlProcess.h"
#include "ym/vl/VlTaskFunc.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス TagDict
//////////////////////////////////////////////////////////////////////

// @brief コンストラクタ
TagDict::TagDict()
{
}

// @brief デストラクタ
TagDict::~TagDict()
{
}

// @brief 内容を空にする
void
TagDict::clear()
{
  for ( auto p: mHash ) {
    delete p.second;
  }
  mHash.clear();
}

// @brief Cell を登録する．
void
TagDict::put_cell(
  const VlScope* parent,
  int tag,
  TagDictCell* cell
)
{
  Key key{parent, tag};
  mHash.emplace(key, cell);
}

// @brief タグから該当する Cell を探す．
TagDictCell*
TagDict::find_cell(
  const VlScope* parent,
  int tag
) const
{
  Key key{parent, tag};
  if ( mHash.count(key) > 0 ) {
    return mHash.at(key);
  }
  return nullptr;
}


//////////////////////////////////////////////////////////////////////
// TagDictCell
//////////////////////////////////////////////////////////////////////

// 宣言要素を追加する．
void
TagDictCell::add_decl(
  const VlDecl* obj
)
{
  throw std::logic_error{"TagDictCell::add_decl()"};
}

// 宣言要素のリストを得る．
const std::vector<const VlDecl*>&
TagDictCell::decl_list()
{
  throw std::logic_error{"TagDictCell::decl_list()"};
}

// 宣言要素配列を追加する．
void
TagDictCell::add_declarray(
  const VlDeclArray* obj
)
{
  throw std::logic_error{"TagDictCell::add_declarray()"};
}

// 宣言要素配列のリストを得る．
const std::vector<const VlDeclArray*>&
TagDictCell::declarray_list()
{
  throw std::logic_error{"TagDictCell::declarray_list()"};
}

// defparam を追加する．
void
TagDictCell::add_defparam(
  const VlDefParam* obj
)
{
  throw std::logic_error{"TagDictCell::add_defparam()"};
}

// defparam のリストを得る．
const std::vector<const VlDefParam*>&
TagDictCell::defparam_list()
{
  throw std::logic_error{"TagDictCell::defparam_list()"};
}

// param assign を追加する．
void
TagDictCell::add_paramassign(
  const VlParamAssign* obj
)
{
  throw std::logic_error{"TagDictCell::add_paramassign()"};
}

// param assign のリストを得る．
const std::vector<const VlParamAssign*>&
TagDictCell::paramassign_list()
{
  throw std::logic_error{"TagDictCell::paramassign_list()"};
}

// module array を追加する．
void
TagDictCell::add_modulearray(
  const VlModuleArray* obj
)
{
  throw std::logic_error{"TagDictCell::add_modulearray()"};
}

// module array のリストを得る．
const std::vector<const VlModuleArray*>&
TagDictCell::modulearray_list()
{
  throw std::logic_error{"TagDictCell::modulearray_list()"};
}

// module を追加する．
void
TagDictCell::add_module(
  const VlModule* obj
)
{
  throw std::logic_error{"TagDictCell::add_module()"};
}

// module のリストを得る．
const std::vector<const VlModule*>&
TagDictCell::module_list()
{
  throw std::logic_error{"TagDictCell::module_list()"};
}

// primitive array を追加する．
void
TagDictCell::add_primarray(
  const VlPrimArray* obj
)
{
  throw std::logic_error{"TagDictCell::add_primarray()"};
}

// primitive array のリストを得る．
const std::vector<const VlPrimArray*>&
TagDictCell::primarray_list()
{
  throw std::logic_error{"TagDictCell::primarray_list()"};
}

// primitive を追加する．
void
TagDictCell::add_primitive(
  const VlPrimitive* obj
)
{
  throw std::logic_error{"TagDictCell::add_primitive()"};
}

// primitive のリストを得る．
const std::vector<const VlPrimitive*>&
TagDictCell::primitive_list()
{
  throw std::logic_error{"TagDictCell::primitive_list()"};
}

// @brief タスク/関数を追加する．
void
TagDictCell::add_taskfunc(
  const VlTaskFunc* obj
)
{
  throw std::logic_error{"TagDictCell::add_taskfunc"};
}

// @brief タスク/関数のリストを得る．
const std::vector<const VlTaskFunc*>&
TagDictCell::taskfunc_list()
{
  throw std::logic_error{"TagDictCell::taskfunc_list()"};
}

// continuous assignment を追加する．
void
TagDictCell::add_contassign(
  const VlContAssign* obj
)
{
  throw std::logic_error{"TagDictCell::add_contassign()"};
}

// continuous assignment のリストを得る．
const std::vector<const VlContAssign*>&
TagDictCell::contassign_list()
{
  throw std::logic_error{"TagDictCell::contassign_list()"};
}

// process を追加する．
void
TagDictCell::add_process(
  const VlProcess* process
)
{
  throw std::logic_error{"TagDictCell::add_process"};
}

// process のリストを得る．
const std::vector<const VlProcess*>&
TagDictCell::process_list()
{
  throw std::logic_error{"TagDictCell::process_list()"};
}

// internal scope を追加する．
void
TagDictCell::add_internalscope(
  const VlScope* obj
)
{
  throw std::logic_error{"TagDictCell::add_internalscope()"};
}

// internal scope のリストを得る．
const std::vector<const VlScope*>&
TagDictCell::internalscope_list()
{
  throw std::logic_error{"TagDictCell::internalscope_list()"};
}


//////////////////////////////////////////////////////////////////////
// internal scope 用のセル
//////////////////////////////////////////////////////////////////////
class CellScope :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellScope(
    const VlScope* obj
  );

  /// @brief 要素の追加
  void
  add_internalscope(
    const VlScope* obj
  ) override;

  /// @brief 要素のリストを返す．
  const std::vector<const VlScope*>&
  internalscope_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlScope*> mList;

};

// @brief コンストラクタ
CellScope::CellScope(
  const VlScope* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellScope::add_internalscope(
  const VlScope* obj
)
{
  mList.push_back(obj);
}

// @brief 要素のリストを得る．
const std::vector<const VlScope*>&
CellScope::internalscope_list()
{
  return mList;
}

// @brief internal scope を追加する．
// @param[in] obj 登録する要素
void
TagDict::add_internalscope(
  const VlScope* obj
)
{
  auto parent = obj->parent_scope();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiInternalScope);
  if ( cell != nullptr ) {
    cell->add_internalscope(obj);
  }
  else {
    auto cell = new CellScope(obj);
    put_cell(parent, vpiInternalScope, cell);
  }
}

// @brief internal scope のリストを取り出す．
const std::vector<const VlScope*>&
TagDict::find_internalscope_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiInternalScope);
  if ( cell != nullptr ) {
    return cell->internalscope_list();
  }
  // 空のダミー
  static std::vector<const VlScope*> dummy_list;
  return dummy_list;
}


//////////////////////////////////////////////////////////////////////
// 宣言要素用のセル
//////////////////////////////////////////////////////////////////////
class CellDecl :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellDecl(
    const VlDecl* obj
  );

  /// @brief 要素の追加
  void
  add_decl(
    const VlDecl* obj
  ) override;

  /// @brief 宣言要素のリストを得る．
  const std::vector<const VlDecl*>&
  decl_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlDecl*> mList;

};

// @brief コンストラクタ
CellDecl::CellDecl(
  const VlDecl* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellDecl::add_decl(
  const VlDecl* obj
)
{
  mList.push_back(obj);
}

// @brief 宣言のリストを得る．
const std::vector<const VlDecl*>&
CellDecl::decl_list()
{
  return mList;
}

// @brief 宣言要素を追加する．
void
TagDict::add_decl(
  int tag,
  const VlDecl* obj
)
{
  auto parent = obj->parent_scope();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, tag);
  if ( cell != nullptr ) {
    cell->add_decl(obj);
  }
  else {
    auto cell = new CellDecl(obj);
    put_cell(parent, tag, cell);
  }
}

// @brief タグから該当する宣言要素のリストを返す．
const std::vector<const VlDecl*>&
TagDict::find_decl_list(
  const VlScope* parent,
  int tag
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, tag);
  if ( cell != nullptr ) {
    return cell->decl_list();
  }
  // 空のダミー
  static std::vector<const VlDecl*> dummy;
  return dummy;
}


//////////////////////////////////////////////////////////////////////
// 宣言要素用のセル
//////////////////////////////////////////////////////////////////////
class CellDeclArray :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellDeclArray(
    const VlDeclArray* obj
  );

  /// @brief 要素の追加
  void
  add_declarray(
    const VlDeclArray* obj
  ) override;

  /// @brief 宣言のリストを得る．
  const std::vector<const VlDeclArray*>&
  declarray_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlDeclArray*> mList;

};

// @brief コンストラクタ
CellDeclArray::CellDeclArray(
  const VlDeclArray* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellDeclArray::add_declarray(
  const VlDeclArray* obj
)
{
  mList.push_back(obj);
}

// @brief 宣言素のリストを得る．
const std::vector<const VlDeclArray*>&
CellDeclArray::declarray_list()
{
  return mList;
}

// @brief 宣言要素を追加する．
void
TagDict::add_declarray(
  int tag,
  const VlDeclArray* obj
)
{
  auto parent = obj->parent_scope();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, tag);
  if ( cell != nullptr ) {
    cell->add_declarray(obj);
  }
  else {
    auto cell = new CellDeclArray(obj);
    put_cell(parent, tag, cell);
  }
}

// @brief タグから該当する宣言要素のリストを返す．
const std::vector<const VlDeclArray*>&
TagDict::find_declarray_list(
  const VlScope* parent,
  int tag
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, tag);
  if ( cell != nullptr ) {
    return cell->declarray_list();
  }
  // 空のダミー
  static std::vector<const VlDeclArray*> dummy;
  return dummy;
}


//////////////////////////////////////////////////////////////////////
// defparam 用のセル
//////////////////////////////////////////////////////////////////////
class CellDefParam :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellDefParam(
    const VlDefParam* obj
  );

  /// @brief 要素の追加
  void
  add_defparam(
    const VlDefParam* obj
  ) override;

  /// @brief defparam のを得る．
  const std::vector<const VlDefParam*>&
  defparam_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlDefParam*> mList;

};

// @brief コンストラクタ
CellDefParam::CellDefParam(
  const VlDefParam* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellDefParam::add_defparam(
  const VlDefParam* obj
)
{
  mList.push_back(obj);
}

// @brief defparam のリストを得る．
const std::vector<const VlDefParam*>&
CellDefParam::defparam_list()
{
  return mList;
}

// @brief defparam を追加する．
void
TagDict::add_defparam(
  const VlDefParam* obj
)
{
  auto parent = obj->parent_module();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiDefParam);
  if ( cell != nullptr ) {
    cell->add_defparam(obj);
  }
  else {
    auto cell = new CellDefParam(obj);
    put_cell(parent, vpiDefParam, cell);
  }
}

// @brief defparam のリストを取り出す．
const std::vector<const VlDefParam*>&
TagDict::find_defparam_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiDefParam);
  if ( cell != nullptr ) {
    return cell->defparam_list();
  }
  // 空のダミー
  static std::vector<const VlDefParam*> dummy;
  return dummy;
}


//////////////////////////////////////////////////////////////////////
// param assign 用のセル
//////////////////////////////////////////////////////////////////////
class CellParamAssign :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellParamAssign(
    const VlParamAssign* obj
  );

  /// @brief 要素の追加
  void
  add_paramassign(
    const VlParamAssign* obj
  ) override;

  /// @brief param assign のリストを得る．
  const std::vector<const VlParamAssign*>&
  paramassign_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlParamAssign*> mList;

};

// @brief コンストラクタ
CellParamAssign::CellParamAssign(
  const VlParamAssign* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellParamAssign::add_paramassign(
  const VlParamAssign* obj
)
{
  mList.push_back(obj);
}

// @brief param assign のリストを得る．
const std::vector<const VlParamAssign*>&
CellParamAssign::paramassign_list()
{
  return mList;
}

// @brief param assign を追加する．
void
TagDict::add_paramassign(
  const VlParamAssign* obj
)
{
  auto parent = obj->parent_module();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiParamAssign);
  if ( cell != nullptr ) {
    cell->add_paramassign(obj);
  }
  else {
    auto cell = new CellParamAssign(obj);
    put_cell(parent, vpiParamAssign, cell);
  }
}

// @brief param assign のリストを取り出す．
const std::vector<const VlParamAssign*>&
TagDict::find_paramassign_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiParamAssign);
  if ( cell != nullptr ) {
    return cell->paramassign_list();
  }
  // 空のダミー
  static std::vector<const VlParamAssign*> dummy;
  return dummy;
}


//////////////////////////////////////////////////////////////////////
// module array 用のセル
//////////////////////////////////////////////////////////////////////
class CellModuleArray :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellModuleArray(
    const VlModuleArray* obj
  );

  /// @brief 要素の追加
  void
  add_modulearray(
    const VlModuleArray* obj
  ) override;

  /// @brief module array のリストを得る．
  const std::vector<const VlModuleArray*>&
  modulearray_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlModuleArray*> mList;

};

// @brief コンストラクタ
CellModuleArray::CellModuleArray(
  const VlModuleArray* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellModuleArray::add_modulearray(
  const VlModuleArray* obj
)
{
  mList.push_back(obj);
}

// @brief module array のリストを得る．
const std::vector<const VlModuleArray*>&
CellModuleArray::modulearray_list()
{
  return mList;
}

// @brief module array を追加する．
void
TagDict::add_modulearray(
  const VlModuleArray* obj
)
{
  auto parent = obj->parent_scope();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiModuleArray);
  if ( cell != nullptr ) {
    cell->add_modulearray(obj);
  }
  else {
    auto cell = new CellModuleArray(obj);
    put_cell(parent, vpiModuleArray, cell);
  }
}

// @brief module array のリストを取り出す．
const std::vector<const VlModuleArray*>&
TagDict::find_modulearray_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiModuleArray);
  if ( cell != nullptr ) {
    return cell->modulearray_list();
  }
  // 空のダミー
  static std::vector<const VlModuleArray*> dummy;
  return dummy;
}


//////////////////////////////////////////////////////////////////////
// module 用のセル
//////////////////////////////////////////////////////////////////////
class CellModule :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellModule(
    const VlModule* obj
  );

  /// @brief 要素の追加
  void
  add_module(
    const VlModule* obj
  ) override;

  /// @brief module のリストを得る．
  const std::vector<const VlModule*>&
  module_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlModule*> mList;

};

// @brief コンストラクタ
CellModule::CellModule(
  const VlModule* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellModule::add_module(
  const VlModule* obj
)
{
  mList.push_back(obj);
}

// @brief module のリストを得る．
const std::vector<const VlModule*>&
CellModule::module_list()
{
  return mList;
}

// @brief module を追加する．
void
TagDict::add_module(
  const VlModule* obj
)
{
  auto parent = obj->parent_scope();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiModule);
  if ( cell != nullptr ) {
    cell->add_module(obj);
  }
  else {
    auto cell = new CellModule(obj);
    put_cell(parent, vpiModule, cell);
  }
}

// @brief module のリストを取り出す．
const std::vector<const VlModule*>&
TagDict::find_module_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiModule);
  if ( cell != nullptr ) {
    return cell->module_list();
  }
  // 空のダミー
  static std::vector<const VlModule*> dummy;
  return dummy;
}


//////////////////////////////////////////////////////////////////////
// primitive array 用のセル
//////////////////////////////////////////////////////////////////////
class CellPrimArray :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellPrimArray(
    const VlPrimArray* obj
  );

  /// @brief 要素の追加
  void
  add_primarray(
    const VlPrimArray* obj
  ) override;

  /// @brief primitive array のリストを得る．
  const std::vector<const VlPrimArray*>&
  primarray_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlPrimArray*> mList;

};

// @brief コンストラクタ
CellPrimArray::CellPrimArray(
  const VlPrimArray* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellPrimArray::add_primarray(
  const VlPrimArray* obj
)
{
  mList.push_back(obj);
}

// @brief primitive array のリストを得る．
const std::vector<const VlPrimArray*>&
CellPrimArray::primarray_list()
{
  return mList;
}

// @brief primitive array を追加する．
void
TagDict::add_primarray(
  const VlPrimArray* obj
)
{
  auto parent = obj->parent_scope();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiPrimitiveArray);
  if ( cell != nullptr ) {
    cell->add_primarray(obj);
  }
  else {
    auto cell = new CellPrimArray(obj);
    put_cell(parent, vpiPrimitiveArray, cell);
  }
}

// @brief primitive array のリストを取り出す．
const std::vector<const VlPrimArray*>&
TagDict::find_primarray_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiPrimitiveArray);
  if ( cell != nullptr ) {
    return cell->primarray_list();
  }
  // 空のダミー
  static std::vector<const VlPrimArray*> dummy;
  return dummy;
}


//////////////////////////////////////////////////////////////////////
// primitive 用のセル
//////////////////////////////////////////////////////////////////////
class CellPrimitive :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellPrimitive(
    const VlPrimitive* obj
  );

  /// @brief 要素の追加
  void
  add_primitive(
    const VlPrimitive* obj
  ) override;

  /// @brief primitive のリストを得る．
  const std::vector<const VlPrimitive*>&
  primitive_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlPrimitive*> mList;

};

// @brief コンストラクタ
CellPrimitive::CellPrimitive(
  const VlPrimitive* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellPrimitive::add_primitive(
  const VlPrimitive* obj
)
{
  mList.push_back(obj);
}

// @brief primitive のリストを得る．
const std::vector<const VlPrimitive*>&
CellPrimitive::primitive_list()
{
  return mList;
}

// @brief primitive を追加する．
void
TagDict::add_primitive(
  const VlPrimitive* obj
)
{
  auto parent = obj->parent_scope();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiPrimitive);
  if ( cell != nullptr ) {
    cell->add_primitive(obj);
  }
  else {
    auto cell = new CellPrimitive(obj);
    put_cell(parent, vpiPrimitive, cell);
  }
}

// @brief primitive のリストを取り出す．
const std::vector<const VlPrimitive*>&
TagDict::find_primitive_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiPrimitive);
  if ( cell != nullptr ) {
    return cell->primitive_list();
  }
  // 空のダミー
  static std::vector<const VlPrimitive*> dummy;
  return dummy;
}


//////////////////////////////////////////////////////////////////////
// タスク用のセル
//////////////////////////////////////////////////////////////////////
class CellTaskFunc :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellTaskFunc(
    const VlTaskFunc* obj
  );

  /// @brief 要素の追加
  void
  add_taskfunc(
    const VlTaskFunc* obj
  ) override;

  /// @brief 要素のリストを得る．
  const std::vector<const VlTaskFunc*>&
  taskfunc_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlTaskFunc*> mList;

};

// @brief コンストラクタ
CellTaskFunc::CellTaskFunc(
  const VlTaskFunc* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellTaskFunc::add_taskfunc(
  const VlTaskFunc* obj
)
{
  mList.push_back(obj);
}

// @brief 要素のリストを得る．
const std::vector<const VlTaskFunc*>&
CellTaskFunc::taskfunc_list()
{
  return mList;
}

// @brief タスクを追加する．
void
TagDict::add_task(
  const VlTaskFunc* obj
)
{
  auto parent = obj->parent_scope();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiTask);
  if ( cell != nullptr ) {
    cell->add_taskfunc(obj);
  }
  else {
    auto cell = new CellTaskFunc(obj);
    put_cell(parent, vpiTask, cell);
  }
}

// @brief タスクのリストを取り出す．
const std::vector<const VlTaskFunc*>&
TagDict::find_task_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiTask);
  if ( cell != nullptr ) {
    return cell->taskfunc_list();
  }
  // 空のダミー
  static std::vector<const VlTaskFunc*> dummy;
  return dummy;
}

// @brief function を追加する．
void
TagDict::add_function(
  const VlTaskFunc* obj
)
{
  auto parent = obj->parent_scope();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiFunction);
  if ( cell != nullptr ) {
    cell->add_taskfunc(obj);
  }
  else {
    auto cell = new CellTaskFunc(obj);
    put_cell(parent, vpiFunction, cell);
  }
}

// @brief function のリストを取り出す．
const std::vector<const VlTaskFunc*>&
TagDict::find_function_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiFunction);
  if ( cell != nullptr ) {
    return cell->taskfunc_list();
  }
  // 空のダミー
  static std::vector<const VlTaskFunc*> dummy;
  return dummy;
}


//////////////////////////////////////////////////////////////////////
// continuous assignment 用のセル
//////////////////////////////////////////////////////////////////////
class CellContAssign :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellContAssign(
    const VlContAssign* obj
  );

  /// @brief 要素の追加
  void
  add_contassign(
    const VlContAssign* obj
  ) override;

  /// @brief 要素のリストを得る．
  const std::vector<const VlContAssign*>&
  contassign_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlContAssign*> mList;

};

// @brief コンストラクタ
CellContAssign::CellContAssign(
  const VlContAssign* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellContAssign::add_contassign(
  const VlContAssign* obj
)
{
  mList.push_back(obj);
}

// @brief 要素のリストを得る．
const std::vector<const VlContAssign*>&
CellContAssign::contassign_list()
{
  return mList;
}

// @brief continuous assignment を追加する．
void
TagDict::add_contassign(
  const VlContAssign* obj
)
{
  auto parent = obj->module();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiContAssign);
  if ( cell != nullptr ) {
    cell->add_contassign(obj);
  }
  else {
    auto cell = new CellContAssign(obj);
    put_cell(parent, vpiContAssign, cell);
  }
}

// @brief continuous assignment のリストを取り出す．
const std::vector<const VlContAssign*>&
TagDict::find_contassign_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiContAssign);
  if ( cell != nullptr ) {
    return cell->contassign_list();
  }
  // 空のダミー
  static std::vector<const VlContAssign*> dummy;
  return dummy;
}


//////////////////////////////////////////////////////////////////////
// process 用のセル
//////////////////////////////////////////////////////////////////////
class CellProcess :
  public TagDictCell
{
public:

  /// @brief コンストラクタ
  CellProcess(
    const VlProcess* obj
  );

  /// @brief 要素の追加
  void
  add_process(
    const VlProcess* obj
  ) override;

  /// @brief 要素のリストを得る．
  const std::vector<const VlProcess*>&
  process_list() override;


private:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  // 要素のリスト
  std::vector<const VlProcess*> mList;

};

// @brief コンストラクタ
CellProcess::CellProcess(
  const VlProcess* obj
) : mList{obj}
{
}

// @brief 要素の追加
void
CellProcess::add_process(
  const VlProcess* obj
)
{
  mList.push_back(obj);
}

// @brief 要素のリストを得る．
const std::vector<const VlProcess*>&
CellProcess::process_list()
{
  return mList;
}

// @brief process を追加する．
void
TagDict::add_process(
  const VlProcess* obj
)
{
  auto parent = obj->parent_scope();

  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiProcess);
  if ( cell != nullptr ) {
    cell->add_process(obj);
  }
  else {
    auto cell = new CellProcess(obj);
    put_cell(parent, vpiProcess, cell);
  }
}

// @brief process のリストを取り出す．
const std::vector<const VlProcess*>&
TagDict::find_process_list(
  const VlScope* parent
) const
{
  // 該当の Cell が存在するか調べる．
  auto cell = find_cell(parent, vpiProcess);
  if ( cell != nullptr ) {
    return cell->process_list();
  }
  // 空のダミー
  static std::vector<const VlProcess*> dummy;
  return dummy;
}

END_NAMESPACE_YM_VERILOG
