module prim_xnor2(a, b, o);
   input  a, b;
   output o;

   xnor xnor1(o, a, b);

endmodule // prim_xnor2
