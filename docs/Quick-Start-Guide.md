---
title: ZYNQ7020-F Quick Start Guide
product: ZYNQ7020-F
doc_id: OSSDRLAB-ZYNQ7020-F-QSG
version: 1.0
date: 2026-11-28
repo: https://github.com/OpenSourceSDRLab/ZYNQ7020-F
---

<!-- ossl:header -->
<p><a href="https://www.opensourcesdrlab.com"><img src="../images/OpenSourceSDRLab-banner.jpg" alt="OpenSourceSDRLab" width="100%"></a></p>

# ZYNQ7020-F Quick Start Guide

| Product | Document | Version | Date |
|---|---|---|---|
| ZYNQ7020-F | OSSDRLAB-ZYNQ7020-F-QSG | 1.0 | 2026-11-28 |
<!-- /ossl:header -->

## 1. Overview

The ZYNQ7020-F is a development board built around the Xilinx/AMD Zynq-7000 XC7Z020-2CLG484I. This guide shows how to power it up, use the Linux system in flash, run the example designs and rebuild them from source.

## 2. What you need

| Item | Notes |
|---|---|
| ZYNQ7020-F board | revision V1.0 or V1.1 |
| 12 V power supply, 3 A | barrel plug, 5.5 mm outer diameter (2.1 mm or 2.5 mm pin) |
| USB Type-C cable | JTAG and serial console |
| HDMI monitor and cable, keyboard or mouse | for the on-screen test program |
| Windows or Linux PC | serial terminal, for example MobaXterm or PuTTY |
| Ethernet cables, jumper wires | optional, for the network, CAN and RS-485 tests |
| microSD card, 8 GB to 32 GB, FAT32 | optional, for SD boot |
| MIPI camera module AN5641 (OV5641) | optional, for the camera design |
| Vivado / Vitis / PetaLinux 2023.1 | from AMD: <https://www.xilinx.com/support/download.html> |
| Release files | from the [Releases](../../../releases) page |

The USB-serial driver of the FT2232HQ is installed together with Vivado.

## 3. Board connectors and switches

| Item | Function |
|---|---|
| DEBUG (USB Type-C) | JTAG and UART console |
| Power input and power switch | 12 V (10 V to 14 V) with over-current, reverse-polarity and surge protection |
| BOOT switch (2 positions) | boot mode, see below |
| PS ETH, PL ETH | Gigabit Ethernet |
| CAN x 2, RS-485 x 2 | terminal blocks |
| USB (Type-A and Type-C) | USB 2.0 host / device |
| HDMI | video output |
| MIPI | 2-lane camera connector |
| FMC LPC, 40-pin header | expansion |
| microSD, CR1220 holder, LCD | storage, RTC backup cell, 1.47-inch display |
| Keys and LEDs | 2 PS keys and LEDs, 2 PL keys and LEDs, reset key |

Boot-mode switch (from the schematic):

| Boot mode | Switch 1 | Switch 2 |
|---|---|---|
| JTAG | ON | ON |
| QSPI flash | ON | OFF |
| SD card | OFF | OFF |

> **Tip:** the I/O voltage of the FMC connector and of the 40-pin header can be set to 1.8 V, 2.5 V or 3.3 V by changing resistors on the board (see the power sheet of the schematic). Check it before you connect a module.

## 4. First power-up (Linux in flash)

1. Set the boot switch to **QSPI**.
2. Connect the DEBUG port to the PC and open the serial port at 115200 baud, 8 data bits, no parity, 1 stop bit.
3. Optionally connect an HDMI monitor, a keyboard or mouse, Ethernet cables, and loop CAN1 to CAN2 and RS-485 port 1 to port 2.
4. Plug in the 12 V supply and press the power switch. A Linux prompt appears on the serial console and the test program appears on the HDMI monitor.
5. Press Enter on the keyboard, or click the start button, to run the on-screen self-test.

> **Important:** if the console asks you to log in, use user `root` with password `root`. This default is public: run `passwd` to change it before you connect the board to a network.

Stop the test program before you use the serial ports from the console:

```
ps | grep qt
kill <process id>
```

Useful commands on the board:

| Test | Command |
|---|---|
| Network interfaces (`eth0` = PS, `eth1` = PL) | `ifconfig -a` |
| Get an address by DHCP | `udhcpc -i eth1` |
| Network speed | `iperf3 -s` on one side, `iperf3 -c <address>` on the other |
| CAN loop-back (CAN1 wired to CAN2) | `./can_test.sh` |
| RS-485 ports | `dmesg` (the ports appear as `ttyS1` and `ttyS2`) |
| eMMC / SD speed | `time dd if=/dev/zero of=/test bs=1M count=1024` |
| EEPROM read | `cat /sys/bus/i2c/devices/0-0050/eeprom` |
| LEDs | `echo 1 > /sys/class/leds/pl_led1/brightness` |
| Keys | `hexdump /dev/input/event0` |
| RTC | `date -s "2026-01-01 08:00:00"`, then `hwclock -w` |

The EEPROM holds the date of the factory test; writing to it overwrites that value. The factory system image is not part of this repository; ask support@opensourcesdrlab.com if you need to restore it.

## 5. Run the prebuilt examples

### FPGA examples (JTAG)

1. Set the boot switch to **JTAG** and power on.
2. In Vivado, open **Hardware Manager**, connect to the target and program the `.bit` file of the example from `ZYNQ7020-F_FPGA-examples_prebuilt_Vivado2023.1.zip`. Add the `.ltx` file to use the ILA probes.

### Bare-metal demos (SD card or QSPI)

1. Copy `BOOT.bin` of the demo from `ZYNQ7020-F_Vitis-demos_prebuilt_Vitis2023.1.zip` to a FAT32 microSD card.
2. Set the boot switch to **SD**, insert the card, open the serial console and power on.
3. To store the demo in QSPI flash instead, set the switch to **JTAG** and run, from the demo folder:

```
program_flash -f BOOT.bin -fsbl fsbl.elf -offset 0 -flash_type qspi-x4-single
```

Writing QSPI flash replaces the Linux system that the board shipped with.

### MIPI camera to HDMI

Fit the AN5641 camera module, copy `BOOT.BIN` from `ZYNQ7020-F_MIPI-HDMI_boot.zip` to the SD card, connect the monitor and boot from SD.

## 6. Reference designs in this repository

| Folder | Contents |
|---|---|
| `fpga/01` - `fpga/07` | LED, keys, breathing LED, PLL, single-port and dual-port RAM, asynchronous FIFO |
| `vitis/01` - `vitis/10` | Hello World, MIO, EMIO, keys and interrupts, AXI GPIO, custom IP, UART interrupts, timer, XADC |
| `vitis/11` - `vitis/18` | QSPI flash, EEPROM, SD card, eMMC, dual-core AMP, FreeRTOS, PS-PL block RAM, PL access to DDR |
| `vitis/21` - `vitis/24` | lwIP echo server, TCP performance server, TFTP server, QSPI update over TCP |
| `vitis/25` - `vitis/28` | SPI LCD, USB device, MIPI camera to HDMI, CAN |
| `linux/01` - `linux/04` | Hardware designs for PetaLinux: base system, HDMI, SPI LCD, USB host |
| `linux/petalinux/` | `project-spec` folders of the Linux examples, the factory system and the AD9361 system |

### Rebuild an FPGA or Vitis example

1. Open the `.xpr` file in Vivado 2023.1, generate the bitstream and export the hardware. Vivado regenerates the IP output files the first time.
2. In Vitis 2023.1, create a platform from `PS/design_1_wrapper.xsa` (or your new export), create an empty application and import the files from the application `src` folder.
3. For the Ethernet demos (21-24), first back up the folder `data/embeddedsw/ThirdParty/sw_services/lwip211_v2_0` of your Vitis installation and replace its contents with the library from `ZYNQ7020-F_lwip211_library_Vitis2023.1.zip`.

Demo 22 is measured with iperf on the PC. Demo 24 receives a `BOOT.bin` over TCP and writes it to QSPI flash; see its source for the port number.

### PetaLinux

Create a project with PetaLinux 2023.1 (Zynq template), replace its `project-spec` folder with one from `linux/petalinux/`, set your own kernel, U-Boot and download-mirror paths with `petalinux-config`, then run `petalinux-build`. The paths under `/opt/opensourcesdrlab` in the `config` files are placeholders.

### AD9361 FMC design

`vivado/fmc_ad9361/` uses IP from the Analog Devices HDL library. Clone the library from Analog Devices, build the cores it asks for with Vivado 2023.1 and place the `library` folder at `vivado/hdl/library`.

### Factory and MIPI designs

Both use the Digilent IP in `vivado/ip/`. The factory design also needs version 1.2 of the Digilent `axi_dynclk` core, which is part of Digilent's Vivado library.

## 7. Support

- Email: support@opensourcesdrlab.com
- Forum: <https://forum.opensourcesdrlab.com>
- Discord: <https://discord.gg/nnxY6DkmvT>

<!-- ossl:footer -->
---
<sub>© 2026 OpenSourceSDRLab. All rights reserved. · <a href="https://www.opensourcesdrlab.com">www.opensourcesdrlab.com</a></sub>
<!-- /ossl:footer -->
