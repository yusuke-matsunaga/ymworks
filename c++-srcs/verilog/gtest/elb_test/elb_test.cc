
/// @file elb_test.cc
/// @brief Elaborator のテストプログラム
/// @author Yusuke Matsunaga (松永 裕介)
///
/// Copyright (C) 2026 Yusuke Matsunaga
/// All rights reserved.

#include "ElaboratorTest.h"


BEGIN_NAMESPACE_YM_VERILOG

#if 0
TEST_F(ElaboratorTest, elb_udp1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "udp1.v";
  auto ref_filename = data_dir / "udp1.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_and1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "and1.v";
  auto ref_filename = data_dir / "and1.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_and2)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "and2.v";
  auto ref_filename = data_dir / "and2.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_and1v)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "and1v.v";
  auto ref_filename = data_dir / "and1v.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_and1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_and1.v";
  auto ref_filename = data_dir / "prim_and1.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_and2)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_and2.v";
  auto ref_filename = data_dir / "prim_and2.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_buf1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_buf1.v";
  auto ref_filename = data_dir / "prim_buf1.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_buf2)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_buf2.v";
  auto ref_filename = data_dir / "prim_buf2.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_nand1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_nand1.v";
  auto ref_filename = data_dir / "prim_nand1.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_nand2)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_nand2.v";
  auto ref_filename = data_dir / "prim_nand2.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_nor1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_nor1.v";
  auto ref_filename = data_dir / "prim_nor1.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_nor2)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_nor2.v";
  auto ref_filename = data_dir / "prim_nor2.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_not1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_not1.v";
  auto ref_filename = data_dir / "prim_not1.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_not2)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_not2.v";
  auto ref_filename = data_dir / "prim_not2.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_or1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_or1.v";
  auto ref_filename = data_dir / "prim_or1.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_or2)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_or2.v";
  auto ref_filename = data_dir / "prim_or2.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_xor1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_xor1.v";
  auto ref_filename = data_dir / "prim_xor1.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_primarray_and1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "primarray_and1.v";
  auto ref_filename = data_dir / "primarray_and1.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_prim_xor2)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "prim_xor2.v";
  auto ref_filename = data_dir / "prim_xor2.vldump";

  check(src_filename, ref_filename);
}

TEST_F(ElaboratorTest, elb_inst1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "inst1.v";
  auto ref_filename = data_dir / "inst1.vldump";
  auto data_dir2 = std::filesystem::path{DATA_DIR} / "clib";
  auto clib_filename = data_dir2 / "HIT018.typ.snp";
  auto library = ClibCellLibrary::read_liberty(clib_filename);

  check(src_filename, ref_filename, library);
}

TEST_F(ElaboratorTest, elb_inst2)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "inst2.v";
  auto ref_filename = data_dir / "inst2.vldump";
  auto data_dir2 = std::filesystem::path{DATA_DIR} / "clib";
  auto clib_filename = data_dir2 / "HIT018.typ.snp";
  auto library = ClibCellLibrary::read_liberty(clib_filename);

  check(src_filename, ref_filename, library);
}

TEST_F(ElaboratorTest, elb_instarray1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "instarray1.v";
  auto ref_filename = data_dir / "instarray1.vldump";
  auto data_dir2 = std::filesystem::path{DATA_DIR} / "clib";
  auto clib_filename = data_dir2 / "HIT018.typ.snp";
  auto library = ClibCellLibrary::read_liberty(clib_filename);

  check(src_filename, ref_filename, library);
}
#endif

TEST_F(ElaboratorTest, elb_module_inst1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "module_inst1.v";
  auto ref_filename = data_dir / "module_inst1.vldump";

  //check(src_filename, ref_filename);
  dump(src_filename, std::cout);
}

#if 0
TEST_F(ElaboratorTest, elb_modulearray_inst1)
{
  auto data_dir = std::filesystem::path{DATA_DIR} / "verilog";
  auto src_filename = data_dir / "modulearray_inst1.v";
  auto ref_filename = data_dir / "modulearray_inst1.vldump";

  check(src_filename, ref_filename);
}
#endif
END_NAMESPACE_YM_VERILOG
