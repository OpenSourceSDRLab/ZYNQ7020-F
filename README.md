<p><a href="https://www.opensourcesdrlab.com"><img src="images/OpenSourceSDRLab-banner.jpg" alt="OpenSourceSDRLab" width="100%"></a></p>

# ZYNQ7020-F

Schematics, pin assignment, Vivado and Vitis reference designs, PetaLinux project files and prebuilt files for the **OpenSourceSDRLab ZYNQ7020-F** development board, a Xilinx/AMD Zynq-7000 XC7Z020 board with FMC LPC, two Gigabit Ethernet ports, HDMI output, MIPI camera input, CAN, RS-485 and eMMC.

<p align="center">
  <img src="images/ZYNQ7020-F-board-outline.png" alt="ZYNQ7020-F V1.1 board outline and component placement" width="70%">
</p>

## About the board

- **SoC:** Xilinx/AMD Zynq-7000 **XC7Z020-2CLG484I** (dual-core Arm Cortex-A9 and FPGA fabric)
- **Memory:** 1 GB DDR3 (32-bit, two devices), 32 MB quad-SPI flash (W25Q256), 8 GB eMMC, microSD slot, 256 Kbit I2C EEPROM
- **Debug and console:** on-board FT2232HQ JTAG and UART on one USB Type-C port
- **Network and field buses:** two Gigabit Ethernet ports (RTL8211F; one on the PS, one on the PL), 2 x RS-485, 2 x CAN
- **Expansion:** FMC LPC (36 differential pairs, 2.5 V by default), 40-pin 2.54 mm header (34 I/O on bank 13, 3.3 V by default)
- **Video and camera:** HDMI output driven by the PL, MIPI CSI-2 (2 lanes) camera connector, 1.47-inch SPI LCD (172 x 320)
- **Other:** USB 2.0 host / device (USB3320), PCF8563 RTC with coin cell, 2 PS + 2 PL keys and LEDs, boot-mode switch (JTAG / QSPI / SD), 33.333 MHz PS clock, 50 MHz PL clock
- **Power and size:** 12 V DC input (10 V to 14 V), 129.54 mm x 102.36 mm
- **Tools:** Vivado, Vitis and PetaLinux **2023.1**

## Quick start

1. Set the boot-mode switch to **QSPI** (switch 1 ON, switch 2 OFF), connect the USB Type-C debug port to your PC and open a serial terminal at **115200 baud**.
2. Connect a 12 V supply and press the power switch. Boards ship with Linux in flash; the default login is `root` / `root`, so change the password with `passwd` after the first login.
3. To try the examples, download the prebuilt zip files from the [Releases](../../releases) page.

The full steps, including programming over JTAG, SD-card boot and rebuilding from source, are in the **[Quick Start Guide](docs/Quick-Start-Guide.md)** ([PDF](docs/Quick-Start-Guide.pdf)).

## Repository layout

| Path | Contents |
|---|---|
| `hardware/` | Schematics for board revisions V1.1 and V1.0, component placement and dimension drawings (PDF) |
| `docs/` | Quick Start Guide, [pin assignment](docs/Pinout.md), [trace lengths](docs/Trace-Lengths.md) |
| `fpga/` | Pure PL examples 01-07 (LEDs, keys, PLL, block RAM, FIFO) |
| `vitis/` | Zynq bare-metal demos: PL project (`PL/`) and application sources and `.xsa` (`PS/`) |
| `linux/` | Vivado designs for PetaLinux, PetaLinux `project-spec` folders and small Linux applications |
| `vivado/factory/` | Hardware design of the factory Linux system |
| `vivado/mipi_hdmi/` | MIPI camera to HDMI design and application sources |
| `vivado/fmc_ad9361/` | Zynq design for an AD9361 FMC card (needs the Analog Devices HDL library) |
| `vivado/ip/` | Digilent IP cores used by the HDMI designs |

## Revisions

V1.1 changes only the level isolation on the `USB_RST` signal (resistor R81 replaced by diode D13). Software and constraints are the same for V1.0 and V1.1.

## Downloads (Releases)

| File | Contents |
|---|---|
| `ZYNQ7020-F_FPGA-examples_prebuilt_Vivado2023.1.zip` | Bitstreams and ILA probes of FPGA examples 01-07 |
| `ZYNQ7020-F_Vitis-demos_prebuilt_Vitis2023.1.zip` | `BOOT.bin`, FSBL, application `.elf` files and bitstreams of the bare-metal demos |
| `ZYNQ7020-F_MIPI-HDMI_boot.zip` | SD-card `BOOT.BIN` for the MIPI camera to HDMI design |
| `ZYNQ7020-F_lwip211_library_Vitis2023.1.zip` | lwIP 2.1.1 library used by the Ethernet demos |
| `SHA256SUMS.txt` | SHA-256 checksums of the files above |

Check a download with `shasum -a 256 -c SHA256SUMS.txt` (macOS / Linux) or `certutil -hashfile <file> SHA256` (Windows).

## Licence

Files created by OpenSourceSDRLab are released under the [Apache License 2.0](LICENSE). Parts of the designs come from Xilinx/AMD, Digilent, Analog Devices and other third parties and remain under their own licences; see [NOTICE.md](NOTICE.md).

## Support

- Email: support@opensourcesdrlab.com
- Forum: <https://forum.opensourcesdrlab.com>
- Discord: <https://discord.gg/nnxY6DkmvT>
- Blog and user manuals: <https://blog.opensourcesdrlab.com>

---
<sub>© 2026 OpenSourceSDRLab. All rights reserved. · <a href="https://www.opensourcesdrlab.com">www.opensourcesdrlab.com</a></sub>
