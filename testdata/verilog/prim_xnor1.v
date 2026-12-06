module prim_xnor1(a, b, o);
   input  a, b;
   output o;

   xnor (o, a, b);

endmodule // prim_xnor1
