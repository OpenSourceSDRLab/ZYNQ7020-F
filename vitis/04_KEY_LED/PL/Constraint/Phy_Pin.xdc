# Peripheral pins
# LED pin constraints
set_property PACKAGE_PIN V15 [get_ports {GPIO_KEY_LED_tri_io[0]}]
set_property PACKAGE_PIN V13 [get_ports {GPIO_KEY_LED_tri_io[1]}]

# Key pin constraints
set_property PACKAGE_PIN V14 [get_ports {GPIO_KEY_LED_tri_io[2]}]
set_property PACKAGE_PIN W18 [get_ports {GPIO_KEY_LED_tri_io[3]}]

# I/O standard
# LED I/O standard constraints
set_property IOSTANDARD LVCMOS33 [get_ports {GPIO_KEY_LED_tri_io[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {GPIO_KEY_LED_tri_io[1]}]


# Key I/O standard constraints
set_property IOSTANDARD LVCMOS33 [get_ports {GPIO_KEY_LED_tri_io[2]}]
set_property IOSTANDARD LVCMOS33 [get_ports {GPIO_KEY_LED_tri_io[3]}]