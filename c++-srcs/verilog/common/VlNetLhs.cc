
/// @file VlNetLhs.cc
/// @brief VlNetLhs の実装ファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ym/vl/VlNetLhs.h"
#include "ym/vl/VlValueType.h"
#include "ym/vl/VlExpr.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
// クラス VlNetLhsElem
//////////////////////////////////////////////////////////////////////

// @brief 対象のビット幅を返す．
SizeType
VlNetLhsElem::bit_size() const
{
  if ( width == 0 ) {
    return primary->bit_size();
  }
  return width;
}


//////////////////////////////////////////////////////////////////////
// クラス VlNetLhs
//////////////////////////////////////////////////////////////////////

// @brief 式の値のタイプを返す．
VlValueType
VlNetLhs::value_type() const
{
  auto size = bit_size();
  return VlValueType(false, true, size);
}

// @brief Verilog-HDL の文字列を得る．
std::string
VlNetLhs::decompile() const
{
  auto n = elem_num();
  std::ostringstream buf;
  const char* comma = "";
  if ( n >= 2 ) {
    buf << "{";
  }
  for ( auto& elem: elem_list() ) {
    buf << comma;
    comma = ", ";
    buf << elem.primary->decompile();
    auto width = elem.width;
    if ( width == 1 ) {
      buf << "["
	  << elem.offset
	  << "]";
    }
    else if ( width >= 2 ) {
      auto lsb = elem.offset;
      auto msb = lsb + width;
      buf << "["
	  << msb
	  << ":"
	  << lsb
	  << "]";
    }
  }
  if ( n >= 2 ) {
    buf << "}";
  }
  return buf.str();
}

// @brief 式のビット幅を返す．
SizeType
VlNetLhs::bit_size() const
{
  SizeType size = 0;
  for ( auto& elem: elem_list() ) {
    auto width = elem.width;
    if ( width == 0 ) {
      size += elem.primary->bit_size();
    }
    else {
      size += width;
    }
  }
  return size;
}

END_NAMESPACE_YM_VERILOG
