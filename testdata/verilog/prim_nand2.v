module prim_nand2(a, b, o);
   input  a, b;
   output o;

   nand nand1(o, a, b);

endmodule // prim_nand2
