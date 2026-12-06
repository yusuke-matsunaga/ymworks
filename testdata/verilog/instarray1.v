module instarray1(
	     input [1:0] a,
	     input [1:0] b,
	     output [1:0] y
	     );

   HIT18AND2P005 a[1:0](.A(a), .B(b), .Y(y));

endmodule // instarray1
