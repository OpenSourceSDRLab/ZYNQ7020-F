`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2024/10/27 15:33:37
// Design Name: 
// Module Name: Breath_LED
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


module Breath_LED
#(
    parameter       CNT_2us      = 'd99    ,
    parameter       CNT_2ms      = 'd999   ,
    parameter       CNT_2s       = 'd999   
)
(
    input           wire        i_clk   ,
    input           wire        i_rst_n ,

    (* mark_debug = "true" *)
    output          wire        o_led   
);

(* mark_debug = "true" *)
reg     [30:0]  r_cnt_2us   ;
(* mark_debug = "true" *)   
reg     [30:0]  r_cnt_2ms   ;
(* mark_debug = "true" *)
reg     [30:0]  r_cnt_2s    ;   //Reverse the fade direction every 2 s
(* mark_debug = "true" *)
reg             r_flag      ;
reg             ro_led      ;

assign o_led = ro_led;

//2 us counter
always @(posedge i_clk or negedge i_rst_n) begin
    if (~i_rst_n)
        r_cnt_2us <= 'd0;
    else if (r_cnt_2us == CNT_2us)
        r_cnt_2us <= 'd0;
    else
        r_cnt_2us <= r_cnt_2us + 'd1;
end

//2 ms counter, the PWM period
always @(posedge i_clk or negedge i_rst_n) begin
    if (~i_rst_n)
        r_cnt_2ms <= 'd0;
    else if (r_cnt_2us == CNT_2us && r_cnt_2ms == CNT_2ms)
        r_cnt_2ms <= 'd0;
    else if (r_cnt_2us == CNT_2us)
        r_cnt_2ms <= r_cnt_2ms + 'd1;
    else
        r_cnt_2ms <= r_cnt_2ms;
end

//2 s counter, the breathing period
always @(posedge i_clk or negedge i_rst_n) begin
    if (~i_rst_n)
        r_cnt_2s <= 'd0;
    else if (r_cnt_2us == CNT_2us && r_cnt_2ms == CNT_2ms 
            && r_cnt_2s == CNT_2s)
        r_cnt_2s <= 'd0;
    else if (r_cnt_2us == CNT_2us && r_cnt_2ms == CNT_2ms)
        r_cnt_2s <= r_cnt_2s + 'd1;
    else
        r_cnt_2s <= r_cnt_2s;
end

//Flag toggled every 2 s
always @(posedge i_clk or negedge i_rst_n) begin
    if (~i_rst_n)
        r_flag <= 'd0;
    else if (r_cnt_2us == CNT_2us && r_cnt_2ms == CNT_2ms 
            && r_cnt_2s == CNT_2s)
        r_flag <= ~r_flag;
    else
        r_flag <= r_flag;
end

//Drive the LED
always @(posedge i_clk or negedge i_rst_n) begin
    if (~i_rst_n)
        ro_led <= 'd0;
    else if ((r_flag && r_cnt_2ms >= r_cnt_2s) 
            || (r_flag == 'd0 && r_cnt_2ms <= r_cnt_2s))
        ro_led <= 'd1;
    else
        ro_led <= 'd0;
end

endmodule
