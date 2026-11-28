module PL_WR_BRAM(
    input                clk        , //Clock
    input                rst_n      , //Reset
    input                start_rd   , //Read start signal
    input        [31:0]  start_addr , //Read start address  
    input        [31:0]  rd_len     , //Read length
    //RAM port
    output               ram_clk    , //RAM clock
    input        [31:0]  ram_rd_data, //Data read from RAM
    output  reg          ram_en     , //RAM enable
    output  reg  [31:0]  ram_addr   , //RAM address
    output  reg  [3:0]   ram_we     , //RAM read/write control
    output  reg  [31:0]  ram_wr_data, //RAM write data
    output               ram_rst      //RAM reset, active high
);

//reg define
reg  [1:0]   flow_cnt;
reg          start_rd_d0;
reg          start_rd_d1;

//wire define
wire         pos_start_rd;

//*****************************************************
//**                  main code
//*****************************************************

assign  ram_rst = 1'b0;
assign  ram_clk = clk ;
assign pos_start_rd = ~start_rd_d1 & start_rd_d0;

//Delay two cycles to detect the rising edge of start_rd
always @(posedge clk or negedge rst_n) begin
    if(!rst_n) begin
        start_rd_d0 <= 1'b0;   
        start_rd_d1 <= 1'b0; 
    end
    else begin
        start_rd_d0 <= start_rd;   
        start_rd_d1 <= start_rd_d0;     
    end
end

//Read data from RAM on the read start signal
always @(posedge clk or negedge rst_n) begin
    if(!rst_n) begin
        flow_cnt <= 2'd0;
        ram_en <= 1'b0;
        ram_addr <= 32'd0;
        ram_we <= 4'd0;
    end
    else begin
        case(flow_cnt)
            2'd0 : begin
                if(pos_start_rd) begin
                    ram_en <= 1'b1;
                    ram_addr <= start_addr;
                    flow_cnt <= flow_cnt + 2'd1;
                end
            end
            2'd1 : begin
                if(ram_addr - start_addr == rd_len - 4) begin  //Read complete
                    ram_en <= 1'b0;
                    flow_cnt <= flow_cnt + 2'd1;
                end
                else
                    ram_addr <= ram_addr + 32'd4;              //Address plus 4
            end
            2'd2 : begin
                ram_addr <= 32'd0; 
                flow_cnt <= 2'd0;
            end
        endcase    
    end
end

endmodule
