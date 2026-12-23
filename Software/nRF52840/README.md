# Bare Metal nRF52840 Firmware (Seeed XIAO nRF52840 Sense)

The nRF52840 handles the wireless (Bluetooth / 2.4 GHz) side of the project. It
is meant to receive its data from the STM32F756ZGT6U via SPI.

This file describes how to build the firmware, flash it with an ST-LINK V2 and
step through it with GDB.

## Requirements

**Hardware**

- Seeed XIAO nRF52840 Sense
- ST-LINK V2 (USB ID `0483:3748`)
- 4 jumper wires, with SWDIO and SWCLK soldered to the pads under the XIAO
- Optional: USB-C cable, if the XIAO is not powered by the ST-LINK

**Software**

- Docker, to build the firmware
- `arm-none-eabi-gdb`
- OpenOCD 0.12 (see below)

### Install OpenOCD 0.12

Version 0.10.0 from `apt` cannot flash the nRF52840 with its default config.
Install the xPack release next to it:

```bash
mkdir -p ~/opt && cd ~/opt
wget https://github.com/xpack-dev-tools/openocd-xpack/releases/download/v0.12.0-7/xpack-openocd-0.12.0-7-linux-x64.tar.gz
tar xf xpack-openocd-0.12.0-7-linux-x64.tar.gz
~/opt/xpack-openocd-0.12.0-7/bin/openocd --version
```

Plain `openocd` still starts the old version, so always use the full path.

### Build the Docker image (only once)

Run this in the folder of this README:

```bash
docker build -t stm32-builder .
```

## 1. Wiring

Unplug everything before changing any wires.

| ST-LINK V2 | XIAO nRF52840 |
|---|---|
| SWDIO | SWDIO pad (underside) |
| SWCLK | SWCLK pad (underside) |
| GND | GND |
| 3.3V | 3V3 |

Leave RST, SWIM and 5V unconnected.

The debug pads are the four small round pads on the underside. Seen from below,
with the USB-C connector pointing up:

```
             USB-C
   VUSB                     0
          SWCLK  SWDIO
   GND    GND    RST        1
   3V3                      2
```

- The SWD pads are flat, so the wires have to be **soldered**. Wires that only
  touch the pads do not give a reliable connection.
- Do not use the larger oval pads. They hold the USB-C connector.
- Use only **one** power source: either 3.3V from the ST-LINK or the USB-C
  cable. When USB-C is plugged in, disconnect the 3.3V wire.

## 2. Build

Run all of the following commands in the folder of this README.

```bash
docker run --rm -it -v $(pwd):/app stm32-builder make
```

This creates `build/final.elf`. To delete the build folder:

```bash
docker run --rm -it -v $(pwd):/app stm32-builder make clean
```

## 3. Connect with OpenOCD

Plug in the ST-LINK, then run this in a first terminal and leave it running:

```bash
~/opt/xpack-openocd-0.12.0-7/bin/openocd -f interface/stlink.cfg -f target/nordic/nrf52.cfg -c "adapter speed 480" -c "init" -c "reset halt"
```

It worked if the output contains lines like these:

```
Info : Target voltage: 3.248276
Info : SWD DPIDR 0x2ba01477
Info : [nrf52.cpu] Cortex-M4 r0p1 processor detected
Info : Listening on port 3333 for gdb connections
[nrf52.cpu] halted due to debug-request, current mode: Thread
```

## 4. Flash and debug with GDB

Open a second terminal in the folder of this README:

```bash
arm-none-eabi-gdb build/final.elf
```

Then enter in GDB:

```
target remote :3333
load
break main
continue
```

`load` flashes the program and `continue` runs it until the breakpoint in
`main()`.

| Command | Effect |
|---|---|
| `next` | Run one line |
| `step` | Run one line and go into functions |
| `break main.cpp:6` | Set a breakpoint at a line |
| `info locals` | Show the local variables |
| `info registers` | Show the CPU registers |
| `continue` | Keep running (Ctrl+C pauses) |
| `quit` | Leave GDB |

**After changing the code:** build again (step 2), then enter `load` and
`continue` in GDB.

**To restart the program:** also use `load` and `continue`. Do not use
`monitor reset halt`, because a reset starts the bootloader first.

## Memory layout

The XIAO comes with a bootloader and Nordic's SoftDevice in flash. The addresses
in `ls.ld` keep both of them intact:

| Region | Start | End |
|---|---|---|
| MBR + SoftDevice S140 7.3.0 | `0x00000000` | `0x00027000` |
| **This firmware** | `0x00027000` | `0x000ED000` |
| Bootloader and its data | `0x000ED000` | `0x00100000` |
| **RAM for this firmware** | `0x20000008` | `0x20040000` |

Do not run `nrf52_recover` or a mass erase in OpenOCD. Both erase the bootloader
and the SoftDevice too.

## Troubleshooting

| Problem | Solution |
|---|---|
| `Error: open failed` | The ST-LINK was not found. Check `lsusb \| grep 0483`, and that the command uses `interface/stlink.cfg` and OpenOCD 0.12. |
| `unable to connect to the target` | Check the SWDIO and SWCLK solder joints, that both are not swapped or shorted, and that the XIAO has power. |
| `target voltage may be too low` | The XIAO has no power. It should show about 3.3 V. |
| XIAO is missing in `lsusb` after flashing | Normal. The firmware does not use USB yet. |
