set_property IOSTANDARD LVCMOS33 [get_ports HDMI_IIC_scl_io]
set_property IOSTANDARD LVCMOS33 [get_ports HDMI_IIC_sda_io]
set_property PACKAGE_PIN AA16 [get_ports HDMI_IIC_scl_io]
set_property PACKAGE_PIN AB16 [get_ports HDMI_IIC_sda_io]

set_property PACKAGE_PIN W16 [get_ports TMDS_clk_p]
set_property PACKAGE_PIN AA17 [get_ports {TMDS_data_p[0]}]
set_property PACKAGE_PIN U17 [get_ports {TMDS_data_p[1]}]
set_property PACKAGE_PIN U15 [get_ports {TMDS_data_p[2]}]

set_property IOSTANDARD LVCMOS33 [get_ports {GPIO_0_0_tri_io[10]}]
#HDMI_HPD
set_property PACKAGE_PIN Y18 [get_ports {GPIO_0_0_tri_io[10]}]

#set_clock_groups -asynchronous -group [get_clocks clk_fpga_0] -group [get_clocks -of_objects [get_pins design_1_i/hdmi_out/clk_wiz_dyn/inst/CLK_CORE_DRP_I/clk_inst/mmcm_adv_inst/CLKOUT1]]
#set_clock_groups -asynchronous -group [get_clocks clk_fpga_0] -group [get_clocks -of_objects [get_pins design_1_i/hdmi_out/clk_wiz_dyn/inst/CLK_CORE_DRP_I/clk_inst/mmcm_adv_inst/CLKOUT0]]

#set_false_path -from [get_pins design_1_i/hdmi_out/v_frmbuf_rd_0/inst/grp_FrmbufRdHlsDataFlow_fu_150/img_U/internal_full_n_reg/C] -to [get_pins design_1_i/hdmi_out/v_frmbuf_rd_0/inst/grp_FrmbufRdHlsDataFlow_fu_150/bytePlanes_plane0_U/U_design_1_v_frmbuf_rd_0_0_fifo_w64_d480_B_ram/mem_reg/ENARDEN]
#set_false_path -from [get_pins {design_1_i/hdmi_out/v_frmbuf_rd_0/inst/grp_FrmbufRdHlsDataFlow_fu_150/Bytes2MultiPixStream_U0/or_ln759_1_reg_1441_reg[0]/C}] -to [get_pins design_1_i/hdmi_out/v_frmbuf_rd_0/inst/grp_FrmbufRdHlsDataFlow_fu_150/bytePlanes_plane0_U/U_design_1_v_frmbuf_rd_0_0_fifo_w64_d480_B_ram/mem_reg/ENARDEN]
#set_false_path -from [get_pins {design_1_i/hdmi_out/v_frmbuf_rd_0/inst/grp_FrmbufRdHlsDataFlow_fu_150/Bytes2MultiPixStream_U0/icmp_ln733_reg_1425_reg[0]/C}] -to [get_pins design_1_i/hdmi_out/v_frmbuf_rd_0/inst/grp_FrmbufRdHlsDataFlow_fu_150/bytePlanes_plane0_U/U_design_1_v_frmbuf_rd_0_0_fifo_w64_d480_B_ram/mem_reg/ENARDEN]
#set_false_path -from [get_pins design_1_i/hdmi_out/DVI_Transmitter_0/inst/reset_syn/reset_2_reg/C]

