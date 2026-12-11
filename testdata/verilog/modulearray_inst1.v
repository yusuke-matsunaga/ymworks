module module_inst1(
		    input [3:0]  a,
		    input [3:0]  b,
		    input [3:0]  c,
		    output [3:0] o
		    );

   wire [3:0] 			 tmp1;

   and2 _inst1[3:0](a, b, tmp1);
   and2 _inst2[3:0](c, tmp1, o);

endmodule // module_inst1

module and2(
	    input i1,
	    input i2,
	    output o
	    );

   assign o = i1 & i2;

endmodule // and2
