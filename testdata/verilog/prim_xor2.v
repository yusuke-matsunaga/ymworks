module prim_xor2(a, b, o);
   input  a, b;
   output o;

   xor xor1(o, a, b);

endmodule // prim_xor2
