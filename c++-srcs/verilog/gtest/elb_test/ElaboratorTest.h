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
#include "ym/vl/VlDumper.h"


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
  )
  {
    if ( dump_mode ) {
      dump(src_filename, ref_filename, cell_library);
      return;
    }

    // 内容をダンプする．
    std::ostringstream buf;
    dump(src_filename, buf, cell_library);

    // ダンプ結果が期待値と等しいか調べる．
    auto data = buf.str();
    std::ifstream ref_fs(ref_filename);
    ASSERT_TRUE( ref_fs );
    auto ref_data = std::string((std::istreambuf_iterator<char>(ref_fs)),
				std::istreambuf_iterator<char>());
    EXPECT_EQ( ref_data, data );
  }

  void
  dump(
    const std::string& src_filename,         ///< [in] Verilog-HDL のファイル名
    std::ostream& s,                         ///< [in] 出力ストリーム
    const ClibCellLibrary& cell_library = {} ///< [in] セルライブラリ
  )
  {
    // ファイルを読み込む．
    auto r = vlmgr.read_file(src_filename);
    ASSERT_TRUE( r );

    // 実体化する．
    auto nerr = vlmgr.elaborate(cell_library);
    ASSERT_TRUE( nerr == 0 );

    // 内容をダンプする．
    VlDumper dumper(s);
    dumper.disable_nullptr_suppress_mode();
    dumper(vlmgr);
  }

  void
  dump(
    const std::string& src_filename,         ///< [in] Verilog-HDL のファイル名
    const std::string& dst_filename,         ///< [in] VlDumper の結果の出力ファイル
    const ClibCellLibrary& cell_library = {} ///< [in] セルライブラリ
  )
  {
    std::ofstream ofs{dst_filename};
    ASSERT_TRUE( ofs );
    dump(src_filename, ofs, cell_library);
  }


public:
  //////////////////////////////////////////////////////////////////////
  // データメンバ
  //////////////////////////////////////////////////////////////////////

  VlMgr vlmgr;

  bool dump_mode{false};

};

END_NAMESPACE_YM_VERILOG

#endif // ELABORATORTEST_H
