<p align="center"><img src="https://user-images.githubusercontent.com/17078589/120061980-49274280-c092-11eb-9916-4965f6c48388.png"/></p>

![image](https://user-images.githubusercontent.com/17078589/107857220-05ecef00-6e68-11eb-9fa0-506b32052dba.png)


[![Build Status](https://github.com/windowsair/wireless-esp8266-dap/actions/workflows/main.yml/badge.svg?branch=master)](https://github.com/windowsair/wireless-esp8266-dap/actions/workflows/main.yml) master　
[![Build Status](https://github.com/windowsair/wireless-esp8266-dap/actions/workflows/main.yml/badge.svg?branch=develop)](https://github.com/windowsair/wireless-esp8266-dap/actions/workflows/main.yml) develop

[![](https://img.shields.io/badge/license-MIT-green.svg?style=flat-square)](https://github.com/windowsair/wireless-esp8266-dap/LICENSE)　[![PRs Welcome](https://img.shields.io/badge/PRs-welcome-blue.svg?style=flat-square)](https://github.com/windowsair/wireless-esp8266-dap/pulls)　[![%e2%9d%a4](https://img.shields.io/badge/made%20with-%e2%9d%a4-ff69b4.svg?style=flat-square)](https://github.com/windowsair/wireless-esp8266-dap)

[中文](README_CN.md)

## Introduce

Wireless debugging with ***only one ESP chip***!

> 👉 Erase and flash a 128 KiB STM32H750 BIN firmware image with an ESP32-C3:

<p align="center"><img src="./assets/flash.webp"/></p>

## Feature

1. SoC Compatibility
    - [x] ESP8266/8285
    - [x] ESP32
    - [x] ESP32C3
    - [x] ESP32C5
    - [x] ESP32S3

2. Debug Communication Mode
    - [x] SWD
    - [x] JTAG

3. USB Communication Mode
    - [x] USB-HID
    - [x] WCID & WinUSB (Default)

4. Debug Trace (Uart)
    - [x] Uart TCP Bridge

5. More..
    - [x] SWD protocol based on SPI acceleration (Up to 40MHz)
    - [x] Support for [elaphureLink](https://github.com/windowsair/elaphureLink), fast Keil debug without drivers
    - [x] Support for [elaphure-dap.js](https://github.com/windowsair/elaphure-dap.js), online ARM Cortex-M firmware flash
    - [x] Support for [OpenOCD-elaphureLink](https://github.com/windowsair/openocd-elaphurelink), no USBIP required
    - [x] Support for [pyOCD-elaphureLink](https://github.com/windowsair/pyOCD-elaphurelink), no USBIP required
    - [x] Support for Keil, OpenOCD, pyOCD, and other CMSIS-DAP-compatible tools through USBIP
    - [x] ...



## Link your board

### WIFI

The default connected WIFI SSID is `DAP` or `OTA` , password `12345678`

Support for specifying multiple possible WAP. It can be added here: [wifi_configuration.h](main/wifi_configuration.h)

You can also specify your IP in the above file (We recommend using the static address binding feature of the router).

![WIFI](https://user-images.githubusercontent.com/17078589/118365659-517e7880-b5d0-11eb-9a5b-afe43348c2ba.png)


There is built-in ipv4 only mDNS server. You can access the device using `dap.local`.

> The mDNS in ESP8266 only supports ipv4.

![mDNS](https://user-images.githubusercontent.com/17078589/149659052-7b29533f-9660-4811-8125-f8f50490d762.png)



### Debugger


<details>
<summary>ESP8266</summary>

| SWD            |        |
|----------------|--------|
| SWCLK          | GPIO14 |
| SWDIO          | GPIO13 |
| TVCC           | 3V3    |
| GND            | GND    |


--------------


| JTAG               |         |
|--------------------|---------|
| TCK                | GPIO14  |
| TMS                | GPIO13  |
| TDI                | GPIO4   |
| TDO                | GPIO16  |
| nTRST \(optional\) | GPIO0\* |
| nRESET             | GPIO5   |
| TVCC               | 3V3     |
| GND                | GND     |

--------------

| Other              |               |
|--------------------|---------------|
| LED\_WIFI\_STATUS  | GPIO15        |
| Tx                 | GPIO2         |
| Rx                 | GPIO3 (U0RXD) |

> Rx and Tx is used for uart bridge, not enabled by default.

</details>


<details>
<summary>ESP32</summary>

| SWD            |        |
|----------------|--------|
| SWCLK          | GPIO14 |
| SWDIO          | GPIO13 |
| TVCC           | 3V3    |
| GND            | GND    |


--------------


| JTAG               |         |
|--------------------|---------|
| TCK                | GPIO14  |
| TMS                | GPIO13  |
| TDI                | GPIO18  |
| TDO                | GPIO19  |
| nTRST \(optional\) | GPIO25  |
| nRESET             | GPIO26  |
| TVCC               | 3V3     |
| GND                | GND     |

--------------

| Other              |               |
|--------------------|---------------|
| LED\_WIFI\_STATUS  | GPIO27        |
| Tx                 | GPIO23        |
| Rx                 | GPIO22        |


> Rx and Tx is used for uart bridge, not enabled by default.


</details>


<details>
<summary>ESP32C3</summary>

| SWD            |        |
|----------------|--------|
| SWCLK          | GPIO6  |
| SWDIO          | GPIO7  |
| TVCC           | 3V3    |
| GND            | GND    |


--------------


| JTAG               |         |
|--------------------|---------|
| TCK                | GPIO6   |
| TMS                | GPIO7   |
| TDI                | GPIO9   |
| TDO                | GPIO8   |
| nTRST \(optional\) | GPIO4   |
| nRESET             | GPIO5   |
| TVCC               | 3V3     |
| GND                | GND     |

--------------

| Other              |               |
|--------------------|---------------|
| LED\_WIFI\_STATUS  | GPIO10        |
| Tx                 | GPIO19        |
| Rx                 | GPIO18        |


> Rx and Tx is used for uart bridge, not enabled by default.


</details>


<details>
<summary>ESP32C5</summary>

| SWD            |        |
|----------------|--------|
| SWCLK          | GPIO6  |
| SWDIO          | GPIO7  |
| TVCC           | 3V3    |
| GND            | GND    |


--------------


| JTAG               |         |
|--------------------|---------|
| TCK                | GPIO6   |
| TMS                | GPIO7   |
| TDI                | GPIO9   |
| TDO                | GPIO8   |
| nTRST \(optional\) | GPIO26  |
| nRESET             | GPIO25  |
| TVCC               | 3V3     |
| GND                | GND     |

--------------

| Other              |                    |
|--------------------|--------------------|
| LED\_WIFI\_STATUS  | GPIO15             |
| Tx                 | GPIO24 (UART1 TX)  |
| Rx                 | GPIO23 (UART1 RX)  |


> Rx and Tx is used for uart bridge, not enabled by default.


</details>


<details>
<summary>ESP32S3</summary>

| SWD            |        |
|----------------|--------|
| SWCLK          | GPIO12 |
| SWDIO          | GPIO11 |
| TVCC           | 3V3    |
| GND            | GND    |


--------------


| JTAG               |        |
|--------------------|--------|
| TCK                | GPIO12 |
| TMS                | GPIO11 |
| TDI                | GPIO10 |
| TDO                | GPIO9  |
| nTRST \(optional\) | GPIO14 |
| nRESET             | GPIO13 |
| TVCC               | 3V3    |
| GND                | GND    |


</details>

----

## Hardware Reference

Only a hardware reference for the ESP8266 is currently available.


Here we provide a simple example for reference:

![sch](https://user-images.githubusercontent.com/17078589/150284806-e6dff0fa-4fe1-4d86-ac45-3b657fbea6b7.png)


***Alternatively, you can connect directly with wires as we gave at the beginning, without additional circuits.***


In addition, a complete hardware reference design is available from contributors, see [circuit](circuit)

------


## Build And Flash

You can build locally or use Github Action to build online and then download firmware to flash.

### Build with Github Action Online

See: [Build with Github Action](https://github.com/windowsair/wireless-esp8266-dap/wiki/Build-with-Github-Action)


### General build and Flash

<details>
<summary>ESP8266</summary>

1. Get ESP8266 RTOS Software Development Kit

    The SDK is already included in the project. Please don't use other versions of the SDK.

2. Build & Flash

    Build with ESP-IDF build system.
    More information can be found at the following link: [Build System](https://docs.espressif.com/projects/esp-idf/en/latest/api-guides/build-system.html "Build System")

The following example shows a possible way to build on Windows:

```bash
# Build
python ./idf.py build
# Flash
python ./idf.py -p /dev/ttyS5 flash
```

</details>


<details>
<summary>ESP32/ESP32C3/ESP32C5/ESP32S3</summary>

1. Get esp-idf

    For now, please use esp-idf v6.1 : https://github.com/espressif/esp-idf/releases/tag/v6.1

2. Build & Flash

    Build with ESP-IDF build system.
    More information can be found at the following link: [Build System](https://docs.espressif.com/projects/esp-idf/en/latest/api-guides/build-system.html "Build System")

The following example shows a possible way to build:

```bash
# Set build target
idf.py set-target esp32
# Build
idf.py build
# Flash
idf.py -p /dev/ttyS5 flash
```

> The `idf.py` in the project root directory is only applicable to the old ESP8266 target. Don't use it in ESP32.

</details>


> We also provided sample firmware for quick evaluation. See [Releases](https://github.com/windowsair/wireless-esp8266-dap/releases)


## Usage

### Common preparation

1. Follow [Build And Flash](#build-and-flash) to flash the firmware, and [Link your board](#link-your-board) to connect the debugger to the target chip.
2. Power on the debugger and connect both the debugger and your computer to the same LAN.
3. Determine the device address. The device is available at `dap.local` through mDNS by default. If your computer cannot resolve this name, use the debugger's IP address instead.

Choose one of the following methods for your tool.

### elaphureLink (Keil MDK)

1. Download from [elaphureLink Releases](https://github.com/windowsair/elaphureLink/releases) and run `elaphureLink.Wpf.exe`.
2. Install the Keil driver from the application's home page. See the [quick-start demonstration](https://github.com/windowsair/elaphureLink#quick-start) for the installation and connection process.
3. Set the device address to `dap.local` or the debugger's IP address, then start the proxy.
4. In Keil, open **Options for Target -> Debug**, select the elaphureLink debugger, and start downloading or debugging as usual.

### OpenOCD-elaphureLink

1. Download a package for your system from [OpenOCD-elaphureLink Releases](https://github.com/windowsair/openocd-elaphurelink/releases).
2. Start OpenOCD from the package directory. For example, to debug an STM32F4 series target:

    ```bash
    ./bin/openocd \
        -f ./share/openocd/scripts/interface/elaphurelink.cfg \
        -c "cmsis-dap elaphurelink addr dap.local" \
        -f target/stm32f4x.cfg
    ```

Replace `dap.local` and `target/stm32f4x.cfg` with your actual device address and target configuration. The default address in `elaphurelink.cfg` is `dap.local`. See the [OpenOCD-elaphureLink documentation](https://github.com/windowsair/openocd-elaphurelink#getting-started) for installation and IDE integration details.

Once connected, GDB debugging and flash commands work as they do in OpenOCD. For example, use the following commands in the OpenOCD command line to write a binary file (adjust the address for your target):

```text
halt
flash write_image erase firmware.bin 0x08000000 bin
```

### pyOCD-elaphureLink

1. Install the package with pip:

```bash
python -m pip install -U pyocd-elaphurelink
```

2. Specify the device address and check the connection:

```bash
pyocd list -O "cmsis_dap.elaphurelink.addr=dap.local"
```

If mDNS is unavailable, replace `dap.local` with the debugger's IP address. Pass the same `-O` option to other `pyocd` subcommands. For example:

```bash
pyocd load -t stm32f407vg -O "cmsis_dap.elaphurelink.addr=dap.local" firmware.hex
```

See the [pyOCD-elaphureLink documentation](https://github.com/windowsair/pyOCD-elaphurelink/blob/master/docs/probe_elaphurelink.md) for more information.

### elaphure-dap.js (browser-based flashing)

[elaphure-dap.js](https://github.com/windowsair/elaphure-dap.js) connects to the debugger over WebSocket and flashes ARM Cortex-M targets from a browser.

1. Make sure WebSocket DAP support is enabled in the firmware. If it is not enabled in your build configuration, enable it with `idf.py menuconfig` or set the following option in the configuration file:

    ```c
    CONFIG_USE_WEBSOCKET_DAP=y
    ```

Rebuild and flash the debugger firmware after changing this option.

1. Open the [elaphure-dap.js online page](http://dapjs.airkyi.com/) using HTTP.
2. Select **Remote**, enter `dap.local` or the debugger's IP address, and click Connect. The page communicates with the debugger through `ws://<debugger-address>:3240/`; enter only the host name or IP address in the address field.
3. Once connected, select the target chip and flashing options, upload the firmware, and start flashing.

The WebSocket feature works in modern browsers and does not depend on WebUSB. See [elaphure-dap.js](https://github.com/windowsair/elaphure-dap.js) for supported targets and project details.

### USBIP

USBIP can map the debugger as a local CMSIS-DAP USB device, just like plugging in a physical CMSIS-DAP USB debugger.

1. Get the USBIP project:

- Windows: [usbip-win2](https://github.com/vadimgrn/usbip-win2).
- Linux: USBIP is distributed as part of the Linux kernel, but this project has not been tested on Linux. The following instructions apply to Windows only.

2. Power on the debugger and make sure the computer can access it over the LAN.

3. Attach the device through USBIP:

usbip-win2 provides a GUI tool that makes it easy to connect to the device:

![usbip_usage](./assets/usbip_usage.png)

If everything works, you should see the device connected:

![image](https://user-images.githubusercontent.com/17078589/107849548-f903d780-6e36-11eb-846f-3eaf0c0dc089.png)

Then select the CMSIS-DAP debugger in your tool. The following example uses Keil MDK:

![target](https://user-images.githubusercontent.com/17078589/73830040-eb3c6f00-483e-11ea-85ee-c40b68a836b2.png)


------

## FAQ

### Keil is showing a "RDDI-DAP ERROR" or "SWD/JTAG Communication Failure" message.

1. Check your line connection. Don't forget the 3v3 connection cable.
2. Check that your network connection is stable.


### DAP is slow or often abnormal.

Note that this project is sensitive to the network environment. If you are using a hotspot on your computer, you can try using network analyzer such as wireshark to observe the status of your AP network. During the idle time, the network should stay silent, while in the working state, there should be no too much packet loss.

Some LAN broadcast packets can cause serious impact, including:
- DropBox LAN Sync
- Logitech Arx Control
- ...

For ESP8266, this is not far from UDP FLOOD...😰

It is also affected by the surrounding radio environment, your AP situation (some NICs have terrible AP performance), distance, etc.


----

## Document

### Speed Strategy

GPIO implementations and default SPI SWD settings differ between platforms:

| Platform | GPIO implementation | SPI SWD | Default configuration |
|----------|---------------------|---------|-----------------------|
| ESP8266/8285 | Regular GPIO; pure I/O toggling rate is approximately 2 MHz | Supported at 40 MHz | SPI SWD enabled |
| ESP32 | Regular GPIO | Supported at 40 MHz | SPI SWD enabled |
| ESP32-C3 | Dedicated GPIO | Supported at 40 MHz | SPI SWD disabled; Dedicated GPIO is used by default for better reliability |
| ESP32-S3 | Dedicated GPIO | Supported at 40 MHz | SPI SWD disabled; Dedicated GPIO is used by default for better reliability |
| ESP32-C5 | Dedicated GPIO | Not currently supported | Dedicated GPIO only |

The debugger selects the transfer method as follows:

- `clock < 2 MHz`: Use GPIO with a software delay so that the actual clock approximates the requested value.
- `2 MHz <= clock < 10 MHz`: Use fast GPIO without an additional software delay.
- `clock >= 10 MHz`:
  - For SWD, switch to a fixed 40 MHz SPI clock if `CONFIG_USE_SPI_SWD` is enabled.
  - For JTAG, or when SPI SWD is disabled or unsupported on the current platform, continue using fast GPIO.

### System OTA

When this project is updated, you can update the firmware over the air.

Visit the following website for OTA operations: [online OTA](http://corsacota.surge.sh/?address=dap.local:3241)


For most devices, you don't need to care about flash size. However, improper setting of the flash size may cause the OTA to fail. In this case, please change the flash size with `idf.py menuconfig`, or modify `sdkconfig`:

```
# Choose a flash size.
CONFIG_ESPTOOLPY_FLASHSIZE_1MB=y
CONFIG_ESPTOOLPY_FLASHSIZE_2MB=y
CONFIG_ESPTOOLPY_FLASHSIZE_4MB=y
CONFIG_ESPTOOLPY_FLASHSIZE_8MB=y
CONFIG_ESPTOOLPY_FLASHSIZE_16MB=y

# Then set a flash size
CONFIG_ESPTOOLPY_FLASHSIZE="2MB"
```

If flash size is 2MB, the sdkconfig file might look like this:

```
CONFIG_ESPTOOLPY_FLASHSIZE_2MB=y
CONFIG_ESPTOOLPY_FLASHSIZE="2MB"
```


For devices with 1MB flash size such as ESP8285, the following changes must be made:

```
CONFIG_PARTITION_TABLE_FILENAME="partitions_two_ota.1MB.csv"
CONFIG_ESPTOOLPY_FLASHSIZE_1MB=y
CONFIG_ESPTOOLPY_FLASHSIZE="1MB"
CONFIG_ESP8266_BOOT_COPY_APP=y
```

The flash size of the board can be checked with the esptool.py tool:

```bash
esptool.py -p (PORT) flash_id
```

### Uart TCP Bridge

This feature provides a bridge between TCP and Uart:
```
Send data   ->  TCP  ->  Uart TX -> external devices

Recv data   <-  TCP  <-  Uart Rx <- external devices
```

![uart_tcp_bridge](https://user-images.githubusercontent.com/17078589/150290065-05173965-8849-4452-ab7e-ec7649f46620.jpg)

When the TCP connection is established, bridge will try to resolve the text sent for the first packet. When the text is a valid baud rate, bridge will switch to it.
For example, sending the ASCII text `115200` will switch the baud rate to 115200.


For performance reasons, this feature is not enabled by default. You can modify [wifi_configuration.h](main/wifi_configuration.h) to turn it on.


----

## Develop

Check other branches to know the latest development progress.

Any kind of contribute is welcome, including but not limited to new features, ideas about circuits, documentation.

You can also ask questions to make this project better.

- [New issues](https://github.com/windowsair/wireless-esp8266-dap/issues)
- [New pull](https://github.com/windowsair/wireless-esp8266-dap/pulls)


### Issue

2020.12.1

TCP transmission speed needs to be further improved.

2020.11.11

Winusb is now available, but it is very slow.


2020.2.4

Due to the limitation of USB-HID (I'm not sure if this is a problem with USBIP or Windows), now each URB packet can only reach 255 bytes (About 1MBps bandwidth), which has not reached the upper limit of ESP8266 transmission bandwidth.

I now have an idea to construct a Man-in-the-middle between the two to forward traffic, thereby increasing the bandwidth of each transmission.

2020.1.31

At present, the adaptation to WCID, WinUSB, etc. has all been completed. However, when transmitting data on the endpoint, we received an error message from USBIP. This is most likely a problem with the USBIP project itself.

Due to the completeness of the USBIP protocol document, we have not yet understood its role in the Bulk transmission process, which may also lead to errors in subsequent processes.

We will continue to try to make it work on USB HID. Once the USBIP problem is solved, we will immediately transfer it to work on WinUSB


------

## Credit


Credits to the following project, people and organizations:

> - https://github.com/thevoidnn/esp8266-wifi-cmsis-dap for adapter firmware based on CMSIS-DAP v1.0
> - https://github.com/ARM-software/CMSIS_5 for CMSIS
> - https://github.com/cezanne/usbip-win for usbip windows


- [@HeavenSpree](https://www.github.com/HeavenSpree)
- [@Zy19930907](https://www.github.com/Zy19930907)
- [@caiguang1997](https://www.github.com/caiguang1997)
- [@ZhuYanzhen1](https://www.github.com/ZhuYanzhen1)


## License

[MIT LICENSE](LICENSE)

