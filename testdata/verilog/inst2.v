module inst2(
	     input  a,
	     input  b,
	     input  ci,
	     output co,
	     output s
	     );

   HIT18FAD1P010 (.SO(s), .A(a), .CO(co), .B(b), .CI(c));

endmodule // inst1
