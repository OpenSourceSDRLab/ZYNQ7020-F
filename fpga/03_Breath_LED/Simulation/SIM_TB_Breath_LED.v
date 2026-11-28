`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2024/10/27 16:02:27
// Design Name: 
// Module Name: SIM_TB_Breath_LED
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: 
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////


module SIM_TB_Breath_LED();

reg clk,rst_n;  //Clock and reset definitions

//Initialize clock and reset
initial begin
    clk   <= 'd0;
    rst_n <= 'd0;
    #100
    rst_n <= 'd1;    
end

//Generate the test clock
always begin
    clk <= 'd0;
    #10;
    clk <= 'd1;
    #10;
end


Breath_LED
#(
    .CNT_2us      ('d9 )   ,
    .CNT_2ms      ('d19)   ,
    .CNT_2s       ('d29)   
)Breath_LED_U0
(
    .i_clk      (clk    ),
    .i_rst_n    (rst_n  ),

    .o_led      ()
);

endmodule
