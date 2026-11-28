module key_debounce(
    input        sys_clk   ,
    input        sys_rst_n ,

    input        key       ,   //External key input
    output  reg  key_filter    //Debounced key value
);

//parameter define
parameter  CNT_MAX = 20'd100_0000;    //Debounce time 20 ms

//reg define
reg [19:0] cnt ;
reg        key_d0;            //Delay the key signal by one clock
reg        key_d1;            //Delay the key signal by two clocks

//*****************************************************
//**                    main code
//*****************************************************

//Delay the key port data by two clocks
always @ (posedge sys_clk or negedge sys_rst_n) begin
    if(!sys_rst_n) begin
        key_d0 <= 1'b1;
        key_d1 <= 1'b1;
    end
    else begin
        key_d0 <= key;
        key_d1 <= key_d0;
    end 
end

//Key debounce
always @ (posedge sys_clk or negedge sys_rst_n) begin
    if(!sys_rst_n) 
        cnt <= 20'd0;
    else begin
        if(key_d1 != key_d0)    //A change of key state is detected
            cnt <= CNT_MAX;     //load the counter with 20'd100_0000,
                                //a delay of 100_0000 * 20 ns (1 s / 50 MHz) = 20 ms
        else begin              //If the current key value equals the previous one (no change),
            if(cnt > 20'd0)     //count down to 0
                cnt <= cnt - 1'b1;  
            else
                cnt <= 20'd0;
        end
    end
end

//Output the final debounced key value
always @ (posedge sys_clk or negedge sys_rst_n) begin
    if(!sys_rst_n)
        key_filter <= 1'b1;
	//Output the key value when the counter reaches 1
    else if(cnt == 20'd1) 
		key_filter <= key_d1;
    else
		key_filter <= key_filter;
end

endmodule

