
/// @file Elaborator.cc
/// @brief Elaborator の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "elaborator/Elaborator.h"

#include "UdpGen.h"
#include "ModuleGen.h"
#include "ItemGen.h"
#include "AttrGen.h"
#include "DefParamOverride.h"
#include "ElbFunc.h"

#include "ym/vl/AstModule.h"
#include "ym/vl/AstItem.h"
#include "ym/vl/VlTaskFunc.h"
#include "ym/vl/VlUdpDefn.h"

#include "ym/ClibCellLibrary.h"

#include "parser/AstMgr.h"

#include "elaborator/ElbModule.h"
#include "elaborator/ElbModuleArray.h"
#include "elaborator/ElbGfRoot.h"
#include "elaborator/ElbDecl.h"
#include "elaborator/ElbParameter.h"
#include "elaborator/ElbPrimitive.h"
#include "elaborator/ElbProcess.h"
#include "elaborator/ElbGenvar.h"
#include "elaborator/ElbError.h"

#include "ym/MsgMgr.h"


BEGIN_NAMESPACE_YM_VERILOG

BEGIN_NONAMESPACE

// mFuncDict 用のキー生成関数
inline
std::string
gen_funckey(
  const AstModule& module,
  const std::string& name
)
{
  return std::string{module.name()} + " " + name;
}

END_NONAMESPACE

// @brief コンストラクタ
Elaborator::Elaborator(
  ElbMgr& elb_mgr,
  LogMgr& log_mgr,
  const ClibCellLibrary& cell_library
) : mDone{false},
    mElbMgr{elb_mgr},
    mLogMgr{log_mgr},
    mCellLibrary{cell_library}
{
  mAllowEmptyIORange = true;
}

// @brief デストラクタ
Elaborator::~Elaborator()
{
}

// @brief エラボレーションを行う．
bool
Elaborator::operator()(
  const AstMgr& ast_mgr,
  std::uint32_t debug
)
{
  if ( mDone ) {
    throw std::logic_error{"mDone"};
  }

  mDebug = debug;
  { // ElbMgr のデバッグフラグを作る．
    std::uint32_t elb_debug = 0;
    if ( debug & DEBUG_FIND_SCOPE ) {
      elb_debug |= ElbMgr::DEBUG_FIND;
    }
    if ( debug & DEBUG_OBJDICT ) {
      elb_debug |= ElbMgr::DEBUG_ADD;
    }
    mElbMgr.set_debug(elb_debug);
  }

  auto& ast_udp_list = ast_mgr.udp_list();
  auto& ast_module_list = ast_mgr.module_list();

  // attribute instance の生成
  for ( const auto& attr_info: ast_mgr.all_attr_list() ) {
    instantiate_attribute(attr_info);
  }

  log_mgr().debug(__FILE__, __LINE__,
		  FileRegion(),
		  "ELAB_UDP",
		  "\"instantiate_udp\" starts.");

  // UDP の生成
  for ( auto ast_udp: ast_udp_list ) {
    try {
      UdpGen gen(*this);
      gen.instantiate_udp(ast_udp);
    }
    catch ( const ElbError& error ) {
      // 処理を続ける．
    }
  }

  // モジュールテンプレートの辞書を作る．
  // と同時に UDP 名とモジュール名の重複チェックを行う．
  // と同時に関数定義の辞書を作る．
  for ( auto ast_module: ast_module_list ) {
    try {
      auto name = ast_module.name();
      auto prev_udp = mElbMgr.find_udp(name);
      if ( prev_udp != nullptr ) {
	log_mgr().error_module_redefined(__FILE__, __LINE__,
					 ast_module,
					 prev_udp->file_region());
      }
      else if ( mModuleDict.count(name) > 0 ) {
	auto prev_module = mModuleDict.at(name);
	log_mgr().error_module_redefined(__FILE__, __LINE__,
					 ast_module,
					 prev_module.file_region());
      }
      else {
	// モジュール名をキーにして登録する．
	mModuleDict.emplace(name, ast_module);
      }
      // 関数の辞書を作る．
      for ( auto item: ast_module.item_list() ) {
	if ( item.type() == AstItem::Func ) {
	  auto key = gen_funckey(ast_module, item.name());
	  if ( mFuncDict.count(key) > 0 ) {
	    auto prev_func = mFuncDict.at(key);
	    log_mgr().error_function_redefined(__FILE__, __LINE__,
					       item,
					       prev_func.file_region());
	  }
	  mFuncDict.emplace(key, item);
	}
      }
    }
    catch ( const ElbError& error ) {
      // 無視して処理を続ける．
    }
  }

  if ( log_mgr().error_num() > 0 ) {
    return false;
  }

  // トップレベル階層の生成
  /// toplevel は実体を持たない仮想的なスコープ
  auto toplevel = mElbMgr.new_Toplevel();

  // トップモジュールの生成
  for ( auto ast_module: ast_module_list ) {
    if ( !ast_mgr.check_def_name(ast_module.name()) ) {
      // 他のモジュールから参照されていないモジュールをトップモジュールとみなす．
      ModuleGen gen(*this);
      gen.phase1_topmodule(toplevel, ast_module);
    }
  }

  // 残りの要素の生成

  // Phase 1
  // トップモジュールから名前空間を表す骨組みを作る．
  // 最下位レベルのモジュールに行き着くか配列型のモジュールインスタンス
  // で止る．
  //
  // * その時点で適用可能な defparam 文を適用する．
  // * 配列型 module instance および generate 文から骨組みの生成を行う．
  // これを繰り返す．
  for ( ; ; ) {
    // defparam 文で適用できるものがあれば適用する．
    log_mgr().debug(__FILE__, __LINE__,
		    FileRegion(),
		    "ELAB_DEFPARAM",
		    "\"instantiate_defparam\" starts.");

    // 未処理の defparam 文を処理する．
    // 処理された要素は mDefParamList から削除される．
    // 中にはまだ名前空間が構築されていないものもあるので mDefParamList
    // が空にならない場合もある．
    for ( auto p = mDefParamList.begin(); p != mDefParamList.end(); ) {
      // リストの中で要素の削除を行うので反復子の扱いがちょっと複雑
      auto q = p;
      ++ p;

      auto& defparam_override = *q;
      if ( defparam_override->run(nullptr) ) {
	// オーバーライドがうまく行ったらこの要素は捨てる．
	mDefParamList.erase(q);
      }
    }

    // その結果にもとづいてモジュール配列インスタンスや
    // generate block の生成を行う．
    log_mgr().debug(__FILE__, __LINE__,
		    FileRegion(),
		    "ELAB_PHASE1",
		    "Phase 1 starts.");

    if ( mPhase1FuncList.empty() ) {
      // 処理する要素が残っていない．
      break;
    }

    // Phase1Func の実行中に新しいファンクタが追加されるので
    // 追加用のリストと評価用のリストを分離している．
    auto func_list = std::move(mPhase1FuncList);
    for ( auto& func: func_list ) {
      if ( debug_phase1() ) {
	std::cerr << std::endl
		  << func->name()
		  << std::endl;
      }

      func->run();

      if ( debug_phase1() ) {
	std::cerr << func->name()
		  << " end"
		  << std::endl;
      }
    }
  }

  // 適用できなかった defparam 文のチェック
  for ( auto& defparam_override: mDefParamList ) {
    try {
      auto ast_defparam = defparam_override->ast_defparam();
      log_mgr().error_defparam_unresolved(__FILE__, __LINE__,
					  ast_defparam);
    }
    catch ( const ElbError& error ) {
      // 処理は続行する．
    }
  }

  // Phase 2
  // 配列要素やビット要素の生成を行う．
  log_mgr().debug(__FILE__, __LINE__,
		  FileRegion(),
		  "ELAB_PHASE2",
		  "Phase 2 starts.");

  for ( auto& func: mPhase2FuncList ) {
    if ( debug_phase2() ) {
      std::cerr << std::endl
		<< func->name()
		<< std::endl;
    }

    func->run();

    if ( debug_phase2() ) {
      std::cerr << func->name()
		<< " end"
		<< std::endl;
    }
  }

  // Phase 3
  // 名前の解決(リンク)を行う．
  log_mgr().debug(__FILE__, __LINE__,
		  FileRegion(),
		  "ELAB_PHASE3",
		  "Phase 3 starts.");

  for ( auto& func: mPhase3FuncList ) {
    if ( debug_phase3() ) {
      std::cerr << std::endl
		<< func->name()
		<< std::endl;
    }

    func->run();

    if ( debug_phase3() ) {
      std::cerr << func->name()
		<< " end"
		<< std::endl;
    }
  }

  // ブロッキング代入とノンブロッキング代入の混在がないかチェックする．
  //DriverChecker dc

  return log_mgr().error_num() == 0;
}

// 後で処理する defparam 文を登録する．
void
Elaborator::add_defparam(
  const VlModule* module,
  const AstItem& ast_item
)
{
  for ( auto ast_defparam: ast_item.defparam_list() ) {
    auto ptr = new DefParamOverride(*this, module, ast_item, ast_defparam);
    mDefParamList.push_back(std::unique_ptr<DefParamOverride>{ptr});
  }
}

// @brief phase1 で行う処理を登録する．
void
Elaborator::add_phase1func(
  std::unique_ptr<ElbFunc>&& func
)
{
  mPhase1FuncList.push_back(std::move(func));
}

// @brief phase2 で行う処理を登録する．
void
Elaborator::add_phase2func(
  std::unique_ptr<ElbFunc>&& func
)
{
  mPhase2FuncList.push_back(std::move(func));
}

// @brief phase3 で行う処理を登録する．
void
Elaborator::add_phase3func(
  std::unique_ptr<ElbFunc>&& func
)
{
  mPhase3FuncList.push_back(std::move(func));
}

// @brief 関数定義を探す．
AstItem
Elaborator::find_funcdef(
  const VlModule* module,
  const std::string& name
) const
{
  auto ast_module = find_moduledef(module->def_name());
  if ( ast_module.is_valid() ) {
    auto key = gen_funckey(ast_module, name);
    if ( mFuncDict.count(key) > 0 ) {
      return mFuncDict.at(key);
    }
  }
  return AstItem();
}

// @brief constant function を取り出す．
const VlTaskFunc*
Elaborator::find_constant_function(
  const VlScope* parent,
  const std::string& name
) const
{
  if ( mCfDict.count(name) > 0 ) {
    return mCfDict.at(name);
  }

  return nullptr;
}

// @brief オブジェクトを探す．
ObjHandle*
Elaborator::find_obj(
  const VlScope* parent,
  const std::string& name
) const
{
  return mElbMgr.find_obj(parent, name);
}

// @brief インスタンス化の印を付ける．
void
Elaborator::set_instance_mark(
  const AstModule& ast_module
)
{
  mModuleMark.insert(ast_module.key());
}

// @brief インスタンス化の印を消す．
void
Elaborator::clear_instance_mark(
  const AstModule& ast_module
)
{
  mModuleMark.erase(ast_module.key());
}

// @brief インスタンス化の印を調べる．
bool
Elaborator::check_instance_mark(
  const AstModule& ast_module
) const
{
  return mModuleMark.count(ast_module.key()) > 0;
}

// @brief 構文木要素に対応する属性リストを返す．
const std::vector<const VlAttribute*>&
Elaborator::attribute_list(
  const AstBase& ast_obj
) const
{
  auto key = ast_obj.key();
  if ( mAttrDict.count(key) > 0 ) {
    return mAttrDict.at(key);
  }
  // 空リストの実体
  static std::vector<const VlAttribute*> dummy_list;
  return dummy_list;

}

// @brief AstAttr から VlAttribute を生成する．
std::vector<const VlAttribute*>
Elaborator::instantiate_attribute(
  const PtAttrInfo& attr_info
)
{
  auto key = attr_info.key();
  if ( mAttrDict.count(key) > 0 ) {
    // 生成済みならそれを返す．
    return mAttrDict.at(key);
  }

  // また未生成なので作る．
  AttrGen gen(*this);
  auto attr_list = gen.instantiate_attribute(attr_info);
  // attr_list が空でも処理済みの意味で追加する．
  mAttrDict.emplace(key, attr_list);
  return attr_list;
}

END_NAMESPACE_YM_VERILOG
