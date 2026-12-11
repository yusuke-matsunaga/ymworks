module module_inst1(
		    input  a,
		    input  b,
		    input  c,
		    output o
		    );

   wire 		   tmp1;

   and2 _inst1(a, b, tmp1);
   and2 _inst2(c, tmp1, o);

endmodule // module_inst1

module and2(
	    input i1,
	    input i2,
	    output o
	    );

   assign o = i1 & i2;

endmodule // and2
