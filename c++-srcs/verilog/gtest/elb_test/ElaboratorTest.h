#ifndef ELABORATORTEST_H
#define ELABORATORTEST_H

/// @file ElaboratorTest.h
/// @brief ElaboratorTest のヘッダファイル
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include <gtest/gtest.h>
#include "ym/vl/VlMgr.h"


BEGIN_NAMESPACE_YM_VERILOG

//////////////////////////////////////////////////////////////////////
/// @class ElaboratorTest ElaboratorTest.h "ElaboratorTest.h"
/// @brief VlMgr::elaborate() のテスト環境
//////////////////////////////////////////////////////////////////////
class ElaboratorTest :
  public ::testing::Test
{
public:

  /// @brief コンストラクタ
  ElaboratorTest() = default;

  /// @brief デストラクタ
  ~ElaboratorTest() = default;


public:
  //////////////////////////////////////////////////////////////////////
  // 外部インターフェイス
  //////////////////////////////////////////////////////////////////////

  void
  check(
    const std::string& src_filename,         ///< [in] Verilog-HDL のファイル名
    const std::string& ref_filename,         ///< [in] VlDumper の結果の参照ファイル
    const ClibCellLibrary& cell_library = {} ///< [in] セルライブラリ
  );

  void
  dump(
    const std::string& src_filename, ///< [in] Verilog-HDL のファイル名
    std::ostream& s                  ///< [in] 出力ストリーム
  )
  {
    dump(src_filename, {}, s);
  }

  void
  dump(
    const std::string& src_filename,     ///< [in] Verilog-HDL のファイル名
    const ClibCellLibrary& cell_library, ///< [in] セルライブラリ
    std::ostream& s                      ///< [in] 出力ストリーム
  );

  void
  dump(
    const std::string& src_filename, ///< [in] Verilog-HDL のファイル名
    const std::string& dst_filename  ///< [in] VlDumper の結果の出力ファイル
  )
  {
    dump(src_filename, {}, dst_filename);
  }

  void
  dump(
    const std::string& src_filename,     ///< [in] Verilog-HDL のファイル名
    const ClibCellLibrary& cell_library, ///< [in] セルライブラリ
    const std::string& dst_filename      ///< [in] VlDumper の結果の出力ファイル
  )
  {
    std::ofstream ofs{dst_filename};
    ASSERT_TRUE( ofs );
    dump(src_filename, cell_library, ofs);
  }


public:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  VlMgr vlmgr;

};

END_NAMESPACE_YM_VERILOG

#endif // ELABORATORTEST_H
