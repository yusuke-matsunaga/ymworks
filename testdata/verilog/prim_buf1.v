module prim_buf1(a, o1, o2);
   input  a;
   output o1, o2;

   buf (o1, o2, a);

endmodule // prim_buf1
