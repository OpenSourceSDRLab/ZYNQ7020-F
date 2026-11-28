
create_debug_core u_ila_0 ila
set_property ALL_PROBE_SAME_MU true [get_debug_cores u_ila_0]
set_property ALL_PROBE_SAME_MU_CNT 1 [get_debug_cores u_ila_0]
set_property C_ADV_TRIGGER false [get_debug_cores u_ila_0]
set_property C_DATA_DEPTH 4096 [get_debug_cores u_ila_0]
set_property C_EN_STRG_QUAL false [get_debug_cores u_ila_0]
set_property C_INPUT_PIPE_STAGES 0 [get_debug_cores u_ila_0]
set_property C_TRIGIN_EN false [get_debug_cores u_ila_0]
set_property C_TRIGOUT_EN false [get_debug_cores u_ila_0]
set_property port_width 1 [get_debug_ports u_ila_0/clk]
connect_debug_port u_ila_0/clk [get_nets [list i_clk_IBUF_BUFG]]
set_property PROBE_TYPE DATA_AND_TRIGGER [get_debug_ports u_ila_0/probe0]
set_property port_width 31 [get_debug_ports u_ila_0/probe0]
connect_debug_port u_ila_0/probe0 [get_nets [list {r_cnt_2ms[0]} {r_cnt_2ms[1]} {r_cnt_2ms[2]} {r_cnt_2ms[3]} {r_cnt_2ms[4]} {r_cnt_2ms[5]} {r_cnt_2ms[6]} {r_cnt_2ms[7]} {r_cnt_2ms[8]} {r_cnt_2ms[9]} {r_cnt_2ms[10]} {r_cnt_2ms[11]} {r_cnt_2ms[12]} {r_cnt_2ms[13]} {r_cnt_2ms[14]} {r_cnt_2ms[15]} {r_cnt_2ms[16]} {r_cnt_2ms[17]} {r_cnt_2ms[18]} {r_cnt_2ms[19]} {r_cnt_2ms[20]} {r_cnt_2ms[21]} {r_cnt_2ms[22]} {r_cnt_2ms[23]} {r_cnt_2ms[24]} {r_cnt_2ms[25]} {r_cnt_2ms[26]} {r_cnt_2ms[27]} {r_cnt_2ms[28]} {r_cnt_2ms[29]} {r_cnt_2ms[30]}]]
create_debug_port u_ila_0 probe
set_property PROBE_TYPE DATA_AND_TRIGGER [get_debug_ports u_ila_0/probe1]
set_property port_width 31 [get_debug_ports u_ila_0/probe1]
connect_debug_port u_ila_0/probe1 [get_nets [list {r_cnt_2us[0]} {r_cnt_2us[1]} {r_cnt_2us[2]} {r_cnt_2us[3]} {r_cnt_2us[4]} {r_cnt_2us[5]} {r_cnt_2us[6]} {r_cnt_2us[7]} {r_cnt_2us[8]} {r_cnt_2us[9]} {r_cnt_2us[10]} {r_cnt_2us[11]} {r_cnt_2us[12]} {r_cnt_2us[13]} {r_cnt_2us[14]} {r_cnt_2us[15]} {r_cnt_2us[16]} {r_cnt_2us[17]} {r_cnt_2us[18]} {r_cnt_2us[19]} {r_cnt_2us[20]} {r_cnt_2us[21]} {r_cnt_2us[22]} {r_cnt_2us[23]} {r_cnt_2us[24]} {r_cnt_2us[25]} {r_cnt_2us[26]} {r_cnt_2us[27]} {r_cnt_2us[28]} {r_cnt_2us[29]} {r_cnt_2us[30]}]]
create_debug_port u_ila_0 probe
set_property PROBE_TYPE DATA_AND_TRIGGER [get_debug_ports u_ila_0/probe2]
set_property port_width 31 [get_debug_ports u_ila_0/probe2]
connect_debug_port u_ila_0/probe2 [get_nets [list {r_cnt_2s[0]} {r_cnt_2s[1]} {r_cnt_2s[2]} {r_cnt_2s[3]} {r_cnt_2s[4]} {r_cnt_2s[5]} {r_cnt_2s[6]} {r_cnt_2s[7]} {r_cnt_2s[8]} {r_cnt_2s[9]} {r_cnt_2s[10]} {r_cnt_2s[11]} {r_cnt_2s[12]} {r_cnt_2s[13]} {r_cnt_2s[14]} {r_cnt_2s[15]} {r_cnt_2s[16]} {r_cnt_2s[17]} {r_cnt_2s[18]} {r_cnt_2s[19]} {r_cnt_2s[20]} {r_cnt_2s[21]} {r_cnt_2s[22]} {r_cnt_2s[23]} {r_cnt_2s[24]} {r_cnt_2s[25]} {r_cnt_2s[26]} {r_cnt_2s[27]} {r_cnt_2s[28]} {r_cnt_2s[29]} {r_cnt_2s[30]}]]
create_debug_port u_ila_0 probe
set_property PROBE_TYPE DATA_AND_TRIGGER [get_debug_ports u_ila_0/probe3]
set_property port_width 1 [get_debug_ports u_ila_0/probe3]
connect_debug_port u_ila_0/probe3 [get_nets [list o_led_OBUF]]
create_debug_port u_ila_0 probe
set_property PROBE_TYPE DATA_AND_TRIGGER [get_debug_ports u_ila_0/probe4]
set_property port_width 1 [get_debug_ports u_ila_0/probe4]
connect_debug_port u_ila_0/probe4 [get_nets [list r_flag]]
