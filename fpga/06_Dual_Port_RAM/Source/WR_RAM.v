`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 2024/11/02 12:14:46
// Design Name: 
// Module Name: WR_RAM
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


module WR_RAM
(
    input       wire            i_clk_50m       ,
    input       wire            i_50m_rst       ,
    output      wire            o_ram_full      , //RAM full signal in the 50 MHz domain, output to the read module

    input       wire            i_clk_75m       ,
    (* mark_debug = "true" *)
    input       wire            i_ram_empty     , //RAM empty signal in the 75 MHz domain, input from the read module
    (* mark_debug = "true" *)
    input       wire    [11:0]  i_ram_addr_b    ,
    (* mark_debug = "true" *)
    output      wire    [7:0]   o_ram_data
);

wire                w_empty_pos     ;  //Rising edge of empty

(* mark_debug = "true" *)
reg     [7:0]       r_st_current    ;
reg     [7:0]       r_st_next       ;

(* mark_debug = "true" *)
reg                 r_ram_we        ;   //RAM write enable
(* mark_debug = "true" *)
reg     [10:0]      r_ram_addr      ;   //RAM write address
(* mark_debug = "true" *)
reg     [15:0]      r_ram_data      ;   //RAM write data
(* mark_debug = "true" *)
reg                 r_ram_full      ; 
reg     [15:0]      r_ram_wr_cnt    ;   //RAM write data counter
reg     [2:0]       ram_empty       ;


localparam P_ST_IDLE    = 8'd1 ,
           P_ST_WR_RAM  = 8'd2 ;

assign w_empty_pos = ram_empty[1] & ~ram_empty[2];
assign o_ram_full  = r_ram_full;

//Three-process state machine: assign next state to current state
always @(posedge i_clk_50m or posedge i_50m_rst) begin
    if (i_50m_rst)
        r_st_current <= P_ST_IDLE;
    else
        r_st_current <= r_st_next;
end

//Three-process state machine: next-state logic from the current state
always @(*) begin
    case (r_st_current)
        P_ST_IDLE:
            begin
                if(w_empty_pos)//Jump on the rising edge of RAM empty
                    r_st_next <= P_ST_WR_RAM;
                else
                    r_st_next <= P_ST_IDLE;
            end
        P_ST_WR_RAM: //Jump to IDLE on the rising edge of RAM full
            begin
                if(r_ram_full)
                    r_st_next <= P_ST_IDLE;
                else
                    r_st_next <= P_ST_WR_RAM;  
            end
        default: r_st_next <= P_ST_IDLE;
    endcase
end

//Read/write control, 1: write; 0: read
always@(posedge i_clk_50m or posedge i_50m_rst) begin
    if (i_50m_rst)
        r_ram_we <= 'd0;
    else if (r_ram_full)
        r_ram_we <= 'd0;
    else if (w_empty_pos)
        r_ram_we <= 'd1;
    else
        r_ram_we <= r_ram_we;
end

//RAM write address control
always@(posedge i_clk_50m or posedge i_50m_rst) begin
    if (i_50m_rst)
        r_ram_addr <= 'd0;
    else if (r_ram_full)
        r_ram_addr <= 'd0;
    else if (r_st_current == P_ST_WR_RAM && r_ram_we)
        r_ram_addr <= r_ram_addr + 'd1;
    else
        r_ram_addr <= r_ram_addr;
end

//RAM write data control
always@(posedge i_clk_50m or posedge i_50m_rst) begin
    if (i_50m_rst)
        r_ram_data <= 'd0;
    else if (r_ram_full)
        r_ram_data <= 'd0;
    else if (r_st_current == P_ST_WR_RAM && r_ram_we)
        r_ram_data <= r_ram_data + 'd2;
    else
        r_ram_data <= r_ram_data;
end

//Count the data written
always@(posedge i_clk_50m or posedge i_50m_rst) begin
    if (i_50m_rst)
        r_ram_wr_cnt <= 'd0;
    else if (r_ram_full)
        r_ram_wr_cnt <= 'd0;
    else if (r_st_current == P_ST_WR_RAM && r_ram_we)
        r_ram_wr_cnt <= r_ram_wr_cnt + 'd1;
    else
        r_ram_wr_cnt <= r_ram_wr_cnt;
end

//Two register stages for empty after clock domain crossing
always @(posedge i_clk_50m or posedge i_50m_rst) begin
    if (i_50m_rst)
        ram_empty <= 'd0;
    else
        ram_empty <= {ram_empty[1:0],i_ram_empty};
end

//Raise for one cycle after 2048 words are written
always@(posedge i_clk_50m or posedge i_50m_rst) begin
    if (i_50m_rst)
        r_ram_full <= 'd0;
    else if (r_st_current == P_ST_WR_RAM && r_ram_we && r_ram_wr_cnt == 'd2046)
        r_ram_full <= 'd1;
    else
        r_ram_full <= 'd0;
end

blk_mem_gen_0 blk_mem_gen_0
(
  .clka     (i_clk_50m          ),      // input wire clka
  .wea      (r_ram_we           ),      // input wire [0 : 0] wea
  .addra    (r_ram_addr         ),      // input wire [10 : 0] addra
  .dina     (r_ram_data         ),      // input wire [15 : 0] dina

  .clkb     (i_clk_75m          ),    // input wire clkb
  .addrb    (i_ram_addr_b       ),  // input wire [11 : 0] addrb
  .doutb    (o_ram_data         )  // output wire [7 : 0] doutb
);
endmodule
