
/// @file EiPort.cc
/// @brief EiPort の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "EiPort0.h"
#include "EiPort1.h"
#include "EiPort2.h"
#include "EiNamedPort0.h"
#include "EiNamedPort1.h"
#include "EiNamedPort2.h"
#include "ym/vl/AstPort.h"
#include "ym/vl/VlExpr.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス EiPort
//////////////////////////////////////////////////////////////////////

// @brief オブジェクトを作るクラス関数
EiPort*
EiPort::new_port(
  const FileRegion& loc,
  const VlModule* parent,
  const char* name,
  SizeType index,
  const std::vector<ConnElem>& elem_list
)
{
  auto n = elem_list.size();
  if ( name == nullptr ) {
    if ( n == 0 ) {
      return new EiPort0(loc, parent, index);
    }
    if (n == 1 ) {
      auto& elem = elem_list.front();
      return new EiPort1(loc, parent, index, elem);
    }
    return new EiPort2(loc, parent, index, elem_list);
  }
  else {
    if ( n == 0 ) {
      return new EiNamedPort0(loc, parent, name, index);
    }
    if ( n == 1) {
      auto& elem = elem_list.front();
      return new EiNamedPort1(loc, parent, name, index, elem);
    }
    return new EiNamedPort2(loc, parent, name, index, elem_list);
  }
}

// @brief 型の取得
VpiObjType
EiPort::type() const
{
  return VpiObjType::Port;
}

// @brief ファイル位置の取得
FileRegion
EiPort::file_region() const
{
  return mFileRegion;
}

// @brief 名前による接続を持つとき true を返す．
bool
EiPort::is_conn_by_name() const
{
  return static_cast<bool>(mChunk & 1);
}

// @brief 明示的に名前がついているとき true を返す．
bool
EiPort::has_explicit_name() const
{
  return false;
}

// @brief 名前を返す．
std::string
EiPort::name() const
{
  return "";
}

// @brief 親のモジュールを取出す
const VlModule*
EiPort::module() const
{
  return mModule;
}

// @brief ポートリストの何番目のポートかを表すインデックスを返す．
SizeType
EiPort::port_index() const
{
  return mChunk >> 1;
}


//////////////////////////////////////////////////////////////////////
// クラス EiPort0
//////////////////////////////////////////////////////////////////////

// @brief 入出力の区別を得る．
VpiDir
EiPort0::direction() const
{
  return VpiDir::NoDirection;
}

// @brief ビット幅を返す．
SizeType
EiPort0::bit_size() const
{
  return 0;
}

// @brief 要素数を返す．
SizeType
EiPort0::elem_num() const
{
  return 0;
}

// @breif 要素を返す．
const VlPort::ConnElem&
EiPort0::elem(
  SizeType index
) const
{
  throw std::out_of_range{"EiPort0::elem(index): index is out of range"};
}

// @breif 要素のリストを返す．
std::vector<VlPort::ConnElem>
EiPort0::elem_list() const
{
  return std::vector<ConnElem>{};
}

// @brief high_conn を接続する．
void
EiPort0::set_high_conn(
  const VlNetLhs& high_conn,
  bool conn_by_name
)
{
  // 無視
}


//////////////////////////////////////////////////////////////////////
// クラス EiPort1
//////////////////////////////////////////////////////////////////////

// @brief 入出力の区別を得る．
VpiDir
EiPort1::direction() const
{
  return mElem.direction;
}

// @brief ビット幅を返す．
SizeType
EiPort1::bit_size() const
{
  return mElem.low_conn.bit_size();
}

// @brief 要素数を返す．
SizeType
EiPort1::elem_num() const
{
  return 1;
}

// @breif 要素を返す．
const VlPort::ConnElem&
EiPort1::elem(
  SizeType index
) const
{
  if ( index != 0 ) {
    throw std::out_of_range{"EiPort1::elem(index): index is out of range"};
  }
  return mElem;
}

// @breif 要素のリストを返す．
std::vector<VlPort::ConnElem>
EiPort1::elem_list() const
{
  return std::vector<ConnElem>{mElem};
}

// @brief high_conn を接続する．
void
EiPort1::set_high_conn(
  const VlNetLhs& high_conn,
  bool conn_by_name
)
{
  mElem.high_conn = high_conn;
  set_conn_by_name(conn_by_name);
}


//////////////////////////////////////////////////////////////////////
// クラス EiPort2
//////////////////////////////////////////////////////////////////////

// @brief 入出力の区別を得る．
VpiDir
EiPort2::direction() const
{
  VpiDir dir = VpiDir::NoDirection;
  for ( auto& elem: mElemList ) {
    auto dir1 = elem.direction;
    if ( dir == VpiDir::NoDirection ) {
      dir = dir1;
    }
    else if ( dir != dir1 ) {
      dir = VpiDir::MixedIO;
    }
  }
  return dir;
}

// @brief ビット幅を返す．
SizeType
EiPort2::bit_size() const
{
  SizeType size = 0;
  for ( auto& elem: mElemList ) {
    size += elem.low_conn.bit_size();
  }
  return size;
}

// @brief 要素数を返す．
SizeType
EiPort2::elem_num() const
{
  return mElemList.size();
}

// @breif 要素を返す．
const VlPort::ConnElem&
EiPort2::elem(
  SizeType index
) const
{
  if ( index >= elem_num() ) {
    throw std::logic_error{"EiPort2::elem(index): index is out of range"};
  }
  return mElemList[index];
}

// @breif 要素のリストを返す．
std::vector<VlPort::ConnElem>
EiPort2::elem_list() const
{
  return mElemList;
}

// @brief high_conn を接続する．
void
EiPort2::set_high_conn(
  const VlNetLhs& high_conn,
  bool conn_by_name
)
{
  auto hi_list = high_conn.elem_list();
  auto hi_ptr = hi_list.begin();
  auto hi = *hi_ptr;
  SizeType hi_offset = 0;
  SizeType hi_width = hi.bit_size();
  SizeType lo_offset = 0;
  for ( auto& elem: elem_list() ) {
    auto& lo = elem.low_conn;
    auto width = lo.bit_size();
    std::vector<VlNetLhsElem> dst_elem_list;
    while ( width > 0 ) {
      if ( width <= hi_width ) {
	// hi の [ hi_offset: hi_offset + width ] を追加する．
	hi_offset += width;
	hi_width -= width;
	break;
      }
      // hi の [ hi_offset: ] を追加する．
      width -= hi_width;
      ++ hi_ptr;
      if ( hi_ptr == hi_list.end() ) {
	throw std::logic_error{"EiPort2::set_high_conn(): high_conn mismatch"};
      }
      hi = *hi_ptr;
      hi_offset = 0;
      hi_width = hi.bit_size();
    }
    elem.high_conn = VlNetLhs(dst_elem_list);
  }
  set_conn_by_name(conn_by_name);
}


//////////////////////////////////////////////////////////////////////
// クラス EiNamedPort0
//////////////////////////////////////////////////////////////////////

// @brief 明示的に名前がついているとき true を返す．
bool
EiNamedPort0::has_explicit_name() const
{
  return true;
}

// @brief 名前を返す．
std::string
EiNamedPort0::name() const
{
  return mName;
}


//////////////////////////////////////////////////////////////////////
// クラス EiNamedPort1
//////////////////////////////////////////////////////////////////////

// @brief 明示的に名前がついているとき true を返す．
bool
EiNamedPort1::has_explicit_name() const
{
  return true;
}

// @brief 名前を返す．
std::string
EiNamedPort1::name() const
{
  return mName;
}


//////////////////////////////////////////////////////////////////////
// クラス EiNamedPort2
//////////////////////////////////////////////////////////////////////

// @brief 明示的に名前がついているとき true を返す．
bool
EiNamedPort2::has_explicit_name() const
{
  return true;
}

// @brief 名前を返す．
std::string
EiNamedPort2::name() const
{
  return mName;
}

END_NAMESPACE_YM_VERILOG
