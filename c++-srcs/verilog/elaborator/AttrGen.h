#ifndef ATTRGEN_H
#define ATTRGEN_H

/// @file AttrGen.h
/// @brief AttrGen のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2025 Yusuke Matsunaga
/// All rights reserved.

#include "ym/verilog.h"
#include "parser/PtAttrInfo.h"
#include "ElbProxy.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class AttrGen AttrGen.h "AttrGen.h"
/// @brief attribute instance を生成するクラス
//////////////////////////////////////////////////////////////////////
class AttrGen :
  public ElbProxy
{
public:

  /// @brief コンストラクタ
  AttrGen(
    Elaborator& elab ///< [in] 生成器
  ) : ElbProxy(elab)
  {
  }

  /// @brief デストラクタ
  ~AttrGen() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // AttrGen の関数
  //////////////////////////////////////////////////////////////////////

  /// @brief AstAttr から VlAttribute を生成する．
  std::vector<const VlAttribute*>
  instantiate_attribute(
    const PtAttrInfo& attr_info ///< [in] 属性リストの情報
  );

};

END_NAMESPACE_YM_VERILOG

#endif // ATTRGEN_H
