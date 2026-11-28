`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2024/10/26 16:08:46
// Design Name: 
// Module Name: SIM_TB_LED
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


module SIM_TB_LED();

reg     clk,rst;    //Clock and reset definitions

//Initialize clock and reset
initial begin
    clk <= 'd0;
    rst <= 'd0;
    #100
    rst <= 'd1;
end

//Generate the test clock
always begin
    clk <= 'd0;
    #10;
    clk <= 'd1;
    #10;
end

//Instantiate the LED driver
LED
#(
    .P_CNT      (9)     //Parameter set to 9 to shorten simulation time
)LED_U0
(
    .i_clk      (clk),
    .i_rst      (rst),

    .o_led      ()
);
endmodule
