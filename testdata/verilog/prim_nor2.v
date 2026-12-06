module prim_nor2(a, b, o);
   input  a, b;
   output o;

   nor or1(o, a, b);

endmodule // prim_nor2
