set_property PACKAGE_PIN AB15 [get_ports {cam_gpio_tri_io[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {cam_gpio_tri_io[0]}]
set_property PULLUP true [get_ports {cam_gpio_tri_io[0]}]

set_property -dict {PACKAGE_PIN V5 IOSTANDARD LVCMOS33} [get_ports cam_i2c_scl_io]
set_property -dict {PACKAGE_PIN V4 IOSTANDARD LVCMOS33} [get_ports cam_i2c_sda_io]

set_property PULLUP true [get_ports cam_i2c_scl_io]
set_property PULLUP true [get_ports cam_i2c_sda_io]

set_property INTERNAL_VREF 0.6 [get_iobanks 13]

set_property -dict {PACKAGE_PIN U5 IOSTANDARD HSUL_12} [get_ports mipi_phy_if_clk_lp_n]
set_property -dict {PACKAGE_PIN U6 IOSTANDARD HSUL_12} [get_ports mipi_phy_if_clk_lp_p]

set_property -dict {PACKAGE_PIN T6 IOSTANDARD HSUL_12} [get_ports {mipi_phy_if_data_lp_n[0]}]
set_property -dict {PACKAGE_PIN R6 IOSTANDARD HSUL_12} [get_ports {mipi_phy_if_data_lp_p[0]}]
set_property -dict {PACKAGE_PIN W7 IOSTANDARD HSUL_12} [get_ports {mipi_phy_if_data_lp_n[1]}]
set_property -dict {PACKAGE_PIN V7 IOSTANDARD HSUL_12} [get_ports {mipi_phy_if_data_lp_p[1]}]

set_property -dict {PACKAGE_PIN Y9 IOSTANDARD LVDS_25} [get_ports mipi_phy_if_clk_hs_p]

set_property -dict {PACKAGE_PIN W5 IOSTANDARD LVDS_25} [get_ports {mipi_phy_if_data_hs_n[0]}]
set_property -dict {PACKAGE_PIN W6 IOSTANDARD LVDS_25} [get_ports {mipi_phy_if_data_hs_p[0]}]
set_property -dict {PACKAGE_PIN U4 IOSTANDARD LVDS_25} [get_ports {mipi_phy_if_data_hs_n[1]}]
set_property -dict {PACKAGE_PIN T4 IOSTANDARD LVDS_25} [get_ports {mipi_phy_if_data_hs_p[1]}]

