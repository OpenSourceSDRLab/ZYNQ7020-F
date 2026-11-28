`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2024/11/01 22:31:57
// Design Name: 
// Module Name: RAM_RW_TOP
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


module RAM_RW_TOP
(
    input       wire        i_clk   ,
    input       wire        i_rst_n 
);

(* mark_debug = "true" *)
reg     [15:0]  r_wr_en_cnt ;   //Read/write data counter
(* mark_debug = "true" *)
reg             r_we        ;   //Select RAM read or write
(* mark_debug = "true" *)
reg     [10:0]  r_addr      ;   //RAM read/write address control
(* mark_debug = "true" *)
reg     [15:0]  r_data_i    ;   //RAM write data control
(* mark_debug = "true" *)
wire    [15:0]  w_data_o    ;   //Data read from RAM


//The RAM IP keeps en high
//Fill the whole RAM, then read it,
always @(posedge i_clk or negedge i_rst_n) begin
    if (~i_rst_n)
        r_wr_en_cnt <= 'd0;
    else if (r_wr_en_cnt == 'd2047)
        r_wr_en_cnt <= 'd0;
    else
        r_wr_en_cnt <= r_wr_en_cnt + 'd1;
end

//the counter starts at 0: counts 0-2047 are writes (high), the next 2048 cycles are reads (low)
always @(posedge i_clk or negedge i_rst_n) begin
    if (~i_rst_n)
        r_we <= 'd0;
    else if (r_wr_en_cnt == 'd2047)
        r_we <= ~r_we;
    else
        r_we <= r_we;
end

//Read/write address control
always @(posedge i_clk or negedge i_rst_n) begin
    if (~i_rst_n)
        r_addr <= 'd0;
    else if (r_wr_en_cnt == 'd2047)
        r_addr <= 'd0;
    else
        r_addr <= r_addr + 'd1;
end

//Write data control
always @(posedge i_clk or negedge i_rst_n) begin
    if (~i_rst_n)
        r_data_i <= 'd0;
    else if (r_wr_en_cnt == 'd2047)
        r_data_i <= 'd0;
    else if (r_we == 'd1)
        r_data_i <= r_data_i + 'd2;
    else
        r_data_i <= r_data_i;
end

blk_mem_gen_0 blk_mem_gen_0_u0
(
  .clka     (i_clk      ),    // input wire clka
  .wea      (r_we       ),    // input wire [0 : 0] wea
  .addra    (r_addr     ),    // input wire [10 : 0] addra
  .dina     (r_data_i   ),    // input wire [15 : 0] dina
  .douta    (w_data_o   )     // output wire [15 : 0] douta
);
endmodule
