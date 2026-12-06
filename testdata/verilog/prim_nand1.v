module prim_nand1(a, b, o);
   input  a, b;
   output o;

   nand (o, a, b);

endmodule // prim_nand1
