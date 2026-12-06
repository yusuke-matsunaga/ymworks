module primarray_and1(a, b, o);
   input [7:0] a, b;
   output [7:0] o;

   and a[7:0](o, a, b);

endmodule // primarray_and1
