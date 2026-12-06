module prim_buf2(a, o1, o2);
   input  a;
   output o1, o2;

   buf buf1(o1, o2, a);

endmodule // prim_buf2
