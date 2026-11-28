# Third-party notices

This repository and its release files contain work by OpenSourceSDRLab together with third-party software. The Apache License 2.0 in [LICENSE](LICENSE) applies **only** to files created by OpenSourceSDRLab that carry no other copyright notice:

- `README.md`, `docs/`, `hardware/`, `images/`
- the HDL sources, testbenches and constraints of `fpga/`
- in `vitis/` and `linux/`: the demo application sources, custom IP modules, constraints and device-tree additions
- `linux/petalinux/*/project-spec` settings written for this board

Every file with a third-party copyright or licence notice keeps that notice and stays under its own licence:

| Component | Files | Owner | Licence |
|---|---|---|---|
| Xilinx/AMD IP cores, block designs, generated files and hardware exports | `.xci`, `.bd`, `.bda`, `.ui`, `.xsa`, and the Xilinx parts of the prebuilt files | Xilinx, Inc. / AMD | Xilinx/AMD licence terms |
| Xilinx example code, application templates and drivers | files in `vitis/` and `linux/` with a Xilinx or AMD header, drivers inside the `.xsa` files | Xilinx, Inc. / AMD | as stated in each file header (mostly MIT) |
| PetaLinux project templates | `linux/petalinux/*/project-spec/meta-user/` | Xilinx, Inc. / AMD | MIT, see `COPYING.MIT` |
| lwIP 2.1.1 with the Xilinx port, modified | Release `ZYNQ7020-F_lwip211_library_Vitis2023.1.zip` and the prebuilt Ethernet demos | Swedish Institute of Computer Science and others, Xilinx | BSD and MIT, as stated in each file |
| FreeRTOS (in prebuilt demo 16) | Release | Amazon.com, Inc. | MIT |
| FatFs (in prebuilt SD and eMMC demos) | Release | ChaN | FatFs licence |
| Digilent `rgb2dvi` and `axi_dynclk` IP, display controller and clock drivers | `vivado/ip/`, `linux/02_petalinux_hdmi_config/my_ip/`, `vitis/27_MIPI_HDMI/PL/ip/`, `display_ctrl/` and related sources, HDMI binaries | Digilent Inc. | as stated in each file (BSD 3-clause for `rgb2dvi`) |
| AD9361 design sources `ad_iobuf.v` and referenced HDL cores | `vivado/fmc_ad9361/` | Analog Devices, Inc. | as stated in each file; the HDL library is not included |
| MIPI camera to HDMI design, based on an ALINX course example | `vivado/mipi_hdmi/` | ALINX and the owners named in the files | as stated in each file |

Not included, to be obtained from their owners: Vivado, Vitis and PetaLinux (AMD), the Linux kernel and U-Boot sources (AMD GitHub, tag `xilinx-v2023.1`), the Analog Devices HDL library and Digilent's Vivado library.

"Xilinx", "AMD", "Zynq", "Vivado", "Digilent", "Analog Devices" and "ALINX" are trademarks of their respective owners. They are used here only to describe compatibility and do not imply endorsement.
