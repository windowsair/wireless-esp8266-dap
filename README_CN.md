<p align="center"><b>请注意：不同语言版本的翻译可能落后于项目的原始文档。请以原始文档为准。</b></p>

<p align="center"><img src="https://user-images.githubusercontent.com/17078589/120061980-49274280-c092-11eb-9916-4965f6c48388.png"/></p>

![image](https://user-images.githubusercontent.com/17078589/107857220-05ecef00-6e68-11eb-9fa0-506b32052dba.png)

[![Build Status](https://github.com/windowsair/wireless-esp8266-dap/actions/workflows/main.yml/badge.svg?branch=master)](https://github.com/windowsair/wireless-esp8266-dap/actions/workflows/main.yml) master　
[![Build Status](https://github.com/windowsair/wireless-esp8266-dap/actions/workflows/main.yml/badge.svg?branch=develop)](https://github.com/windowsair/wireless-esp8266-dap/actions/workflows/main.yml) develop

[![](https://img.shields.io/badge/license-MIT-green.svg?style=flat-square)](https://github.com/windowsair/wireless-esp8266-dap/LICENSE)　[![PRs Welcome](https://img.shields.io/badge/PRs-welcome-blue.svg?style=flat-square)](https://github.com/windowsair/wireless-esp8266-dap/pulls)　[![%e2%9d%a4](https://img.shields.io/badge/made%20with-%e2%9d%a4-ff69b4.svg?style=flat-square)](https://github.com/windowsair/wireless-esp8266-dap)

## 简介

只需要**一枚 ESP 芯片**即可开始无线调试！

> 👉 esp32c3 擦除并烧写 128KiB 大小的 stm32h750 bin 固件 ：

<p align="center"><img src="./assets/flash.webp"/></p>

## 特性

1. 支持的芯片
    - [x] ESP8266/8285
    - [x] ESP32
    - [x] ESP32C3
    - [x] ESP32C5
    - [x] ESP32S3

2. 支持的调试接口：
    - [x] SWD
    - [x] JTAG

3. 支持的 USB 通信协议：
    - [x] USB-HID
    - [x] WCID & WinUSB (默认)

4. 支持的调试跟踪器：
    - [x] TCP 转发的串口

5. 其它
    - [x] 通过 SPI 接口加速的 SWD 协议（最高可达 40MHz）
    - [x] 支持 [elaphureLink](https://github.com/windowsair/elaphureLink)，无需驱动的快速 Keil 调试
    - [x] 支持 [elaphure-dap.js](https://github.com/windowsair/elaphure-dap.js)，网页端的 ARM Cortex-M 设备固件烧录调试
    - [x] 支持 [OpenOCD-elaphureLink](https://github.com/windowsair/openocd-elaphurelink)，无需 USBIP
    - [x] 支持 [pyOCD-elaphureLink](https://github.com/windowsair/pyOCD-elaphurelink)，无需 USBIP
    - [x] 通过 USBIP 支持 Keil、OpenOCD、pyOCD 等兼容 CMSIS-DAP 工具
    - [x] ...

## 连接你的开发板

### WIFI 连接

固件默认的 WIFI SSID 是 `DAP` 或者 `OTA`，密码是 `12345678`。

你可以在 [wifi_configuration.h](main/wifi_configuration.h) 文件中添加多个无线接入点。

你还可以在上面的配置文件中修改 IP 地址（但是我们更推荐你通过在路由器上绑定静态 IP 地址）。

![WIFI](https://user-images.githubusercontent.com/17078589/118365659-517e7880-b5d0-11eb-9a5b-afe43348c2ba.png)

固件中已经内置了一个 mDNS 服务。你可以通过 `dap.local` 的地址访问到设备。

> ESP8266 的 mDNS 只支持 ipv4。

![mDNS](https://user-images.githubusercontent.com/17078589/149659052-7b29533f-9660-4811-8125-f8f50490d762.png)

### 调试接口连接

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

> Rx 和 Tx 用于 TCP 转发的串口，默认不开启该功能。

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

> Rx 和 Tx 用于 TCP 转发的串口，默认不开启该功能。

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

> Rx 和 Tx 用于 TCP 转发的串口，默认不开启该功能。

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
| Tx                 | GPIO24（UART1 TX） |
| Rx                 | GPIO23（UART1 RX） |

> Rx 和 Tx 用于 TCP 转发的串口，默认不开启该功能。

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

## 硬件参考电路

目前这里仅有 ESP8266 的参考电路。

我们为你提供了一个简单的硬件电路例子作为参考：

![sch](https://user-images.githubusercontent.com/17078589/120953707-2a0a6e00-c780-11eb-9ad8-7221cf847974.png)

***除此之外，你也可以像我们一开始给出的那张图片直接用杜邦线连接开发板，这就不需要额外的电路。***

此外，你还可以从贡献者那里获得一个完整的硬件参考电路，详见 [circuit](circuit) 文件夹。

------

## 编译固件并烧写

你可以在本地构建或使用 Github Action 在线构建固件，然后下载固件进行烧写。

### 使用 Github Action 在线构建固件

详见：[Build with Github Action](https://github.com/windowsair/wireless-esp8266-dap/wiki/Build-with-Github-Action)

### 在本地构建并烧写

<details>
<summary>ESP8266</summary>

1. 获取 ESP8266 SDK

    项目中已经随附了一个 SDK。请不要使用其他版本的 SDK。

2. 编译和烧写

    使用 ESP-IDF 编译系统进行构建。
    更多的信息，请见：[Build System](https://docs.espressif.com/projects/esp-idf/en/latest/api-guides/build-system.html "Build System")

下面例子展示了在 Windows 上完成这些任务的一种可行方法：

```bash
# 编译
python ./idf.py build
# 烧写
python ./idf.py -p /dev/ttyS5 flash
```

</details>

<details>
<summary>ESP32/ESP32C3/ESP32C5/ESP32S3</summary>

1. 获取 esp-idf

    目前，请考虑使用 esp-idf v6.1： https://github.com/espressif/esp-idf/releases/tag/v6.1

2. 编译和烧写

    使用 ESP-IDF 编译系统进行构建。
    更多的信息，请见：[Build System](https://docs.espressif.com/projects/esp-idf/en/latest/api-guides/build-system.html "Build System")

下面例子展示了在 Windows 上完成这些任务的一种可行方法：

```bash
# 编译
idf.py build
# 烧写
idf.py -p /dev/ttyS5 flash
```

> 位于项目根目录的 `idf.py` 脚本仅适用于较老的 ESP8266 设备，请不要在 ESP32 设备上使用。

</details>

> 我们还提供了预编译固件用于快速评估。详见 [Releases](https://github.com/windowsair/wireless-esp8266-dap/releases)

## 使用

### 通用准备

1. 按照[编译固件并烧写](#编译固件并烧写)完成固件烧写，并按照[连接你的开发板](#连接你的开发板)连接调试器与目标芯片。
2. 启动调试器，确保调试器和电脑连接到同一局域网。
3. 确定设备地址。默认可以通过 mDNS 地址 `dap.local` 访问；如果电脑无法解析该地址，请改用调试器的 IP 地址。

根据你使用的工具，从下面选择一种连接方式。

### elaphureLink（Keil MDK）

1. 从 [elaphureLink Releases](https://github.com/windowsair/elaphureLink/releases) 下载，运行 `elaphureLink.Wpf.exe`。
2. 在打开的程序主页中安装 Keil 驱动。安装和连接过程可参考[快速开始演示](https://github.com/windowsair/elaphureLink#quick-start)。
3. 将设备地址设为 `dap.local` 或调试器的 IP 地址，然后启动代理。
4. 在 Keil 的 **Options for Target -> Debug** 中选择 elaphureLink 调试器，即可正常下载和调试。

### OpenOCD-elaphureLink

1. 从 [OpenOCD-elaphureLink Releases](https://github.com/windowsair/openocd-elaphurelink/releases) 下载适用于当前系统的发行包。
2. 在发行包目录中启动 OpenOCD。例如，调试 STM32F4 系列目标时：

    ```bash
    ./bin/openocd \
        -f ./share/openocd/scripts/interface/elaphurelink.cfg \
        -c "cmsis-dap elaphurelink addr dap.local" \
        -f target/stm32f4x.cfg
    ```

请将 `dap.local` 和 `target/stm32f4x.cfg` 分别替换为实际设备地址和目标芯片配置。`elaphurelink.cfg` 默认使用 `dap.local`。更多安装和 IDE 集成说明见 [OpenOCD-elaphureLink 文档](https://github.com/windowsair/openocd-elaphurelink#getting-started)。

连接成功后，GDB 调试和烧写命令与 OpenOCD 相同。例如，在 OpenOCD 命令行中烧写二进制文件（地址需按目标芯片调整）：

```text
halt
flash write_image erase firmware.bin 0x08000000 bin
```

### pyOCD-elaphureLink

1. 通过 pip 安装软件包：

```bash
python -m pip install -U pyocd-elaphurelink
```

2. 指定设备地址并检查连接：

```bash
pyocd list -O "cmsis_dap.elaphurelink.addr=dap.local"
```

如果 mDNS 不可用，请将 `dap.local` 替换为调试器的 IP 地址。其他 `pyocd` 子命令也通过相同的 `-O` 参数指定设备，例如：

```bash
pyocd load -t stm32f407vg -O "cmsis_dap.elaphurelink.addr=dap.local" firmware.hex
```

更多说明见 [pyOCD-elaphureLink 文档](https://github.com/windowsair/pyOCD-elaphurelink/blob/master/docs/probe_elaphurelink.md)。

### elaphure-dap.js（浏览器烧录）

[elaphure-dap.js](https://github.com/windowsair/elaphure-dap.js) 可以在浏览器中通过 WebSocket 连接调试器，为 ARM Cortex-M 目标烧录固件。

1. 确保固件已启用 WebSocket DAP 功能。如果当前构建配置未启用，请通过 `idf.py menuconfig` 打开该功能，或在配置文件中设置：

    ```c
    CONFIG_USE_WEBSOCKET_DAP=y
    ```

修改配置后，需要重新编译并烧写调试器固件。

1. 使用 HTTP 打开 [elaphure-dap.js 在线页面](http://dapjs.airkyi.com/)。
2. 选择 **Remote** 连接方式，在地址栏中填写 `dap.local` 或调试器的 IP 地址，然后点击连接。页面会通过 `ws://<调试器地址>:3240/` 与调试器通信，地址栏中只需填写主机名或 IP 地址。
3. 连接成功后，选择目标芯片和烧录选项，上传固件并开始烧录。

WebSocket 功能可由现代浏览器使用，不依赖 WebUSB。支持的目标及项目说明见 [elaphure-dap.js](https://github.com/windowsair/elaphure-dap.js)。

### USBIP

通过 USBIP ，可以将调试器映射为本地 CMSIS-DAP USB 设备，就像是插入了一个真实的 CMSIS-DAP USB 调试器一样。

1. 获取 USBIP 项目：

- Windows：[usbip-win2](https://github.com/vadimgrn/usbip-win2)。
- Linux：USBIP 作为 Linux 内核的一部分发布，但本项目尚未在 Linux 平台测试；以下说明仅适用于 Windows。

2. 启动调试器，并确保电脑可以通过局域网访问设备。

3. 通过 USBIP 连接设备：

usbip-win2 提供了一个 GUI 工具，可以借助该工具方便地连接设备：

![usbip_usage](./assets/usbip_usage.png)

如果一切顺利，你应该看到设备已连接：

![image](https://user-images.githubusercontent.com/17078589/107849548-f903d780-6e36-11eb-846f-3eaf0c0dc089.png)

随后在工具中选择 CMSIS-DAP 调试器。下面是 Keil MDK 的示例：

![target](https://user-images.githubusercontent.com/17078589/73830040-eb3c6f00-483e-11ea-85ee-c40b68a836b2.png)

------

## 经常会问的问题

### Keil 提示“RDDI-DAP ERROR”或“SWD/JTAG Communication Failure”

1. 检查线路连接。别忘了连接 3V3 引脚。
2. 检查网络连接是否稳定。

## DAP 很慢或者不稳定

注意，本项目受限于周围的网络环境。如果你在电脑上使用热点进行连接，你可以尝试使用 wireshark 等工具对网络连接进行分析。当调试闲置时，线路上应保持静默，而正常工作时一般不会发生太多的丢包。

一些局域网广播数据包可能会造成严重影响，这些包可能由这些应用发出：
- DropBox LAN Sync
- Logitech Arx Control
- ...

对于 ESP8266, 这无异于 UDP 洪水攻击...😰

周围的射频环境同样会造成影响，此外距离、网卡性能等也可能是需要考虑的。

## 文档

### 速度策略

不同平台使用的 GPIO 实现和 SPI SWD 默认配置并不相同：

| 平台 | GPIO 实现 | SPI SWD | 默认配置 |
|------|-----------|---------|----------|
| ESP8266/8285 | 普通 GPIO，纯 IO 翻转速率约为 2 MHz | 支持，时钟为 40 MHz | 启用 SPI SWD |
| ESP32 | 普通 GPIO | 支持，时钟为 40 MHz | 启用 SPI SWD |
| ESP32-C3 | Dedicated GPIO | 支持，时钟为 40 MHz | 不启用 SPI SWD，默认使用更可靠的 Dedicated GPIO |
| ESP32-S3 | Dedicated GPIO | 支持，时钟为 40 MHz | 不启用 SPI SWD，默认使用更可靠的 Dedicated GPIO |
| ESP32-C5 | Dedicated GPIO | 当前不支持 | 仅使用 Dedicated GPIO |

调试器按以下规则选择传输方式：

- `clock < 2 MHz`：使用带软件延时的 GPIO，使实际时钟接近请求值。
- `2 MHz <= clock < 10 MHz`：使用不添加软件延时的快速 GPIO。
- `clock >= 10 MHz`：
  - 对于 SWD，如果启用了 `CONFIG_USE_SPI_SWD`，则切换到固定的 40 MHz SPI 时钟。
  - 对于 JTAG，或者当前平台未启用、不支持 SPI SWD，则继续使用快速 GPIO。

### 系统 OTA

当这个项目被更新时，你可以通过无线方式更新固件。

请访问以下网站了解 OTA 操作。[在线 OTA](http://corsacota.surge.sh/?address=dap.local:3241)

对于大多数 ESP8266 设备，你不需要关心闪存的大小。然而，闪存大小设置不当可能会导致 OTA 失败。在这种情况下，请用 `idf.py menuconfig` 改变闪存大小，或者修改 `sdkconfig`：

```
# 选择一个 flash 大小
CONFIG_ESPTOOLPY_FLASHSIZE_1MB=y
CONFIG_ESPTOOLPY_FLASHSIZE_2MB=y
CONFIG_ESPTOOLPY_FLASHSIZE_4MB=y
CONFIG_ESPTOOLPY_FLASHSIZE_8MB=y
CONFIG_ESPTOOLPY_FLASHSIZE_16MB=y

# 然后设置 flash 大小
CONFIG_ESPTOOLPY_FLASHSIZE="2MB"
```

如果闪存大小为 2MB，sdkconfig 文件会看起来像这样：

```
CONFIG_ESPTOOLPY_FLASHSIZE_2MB=y
CONFIG_ESPTOOLPY_FLASHSIZE="2MB"
```

对于闪存大小为 1MB 的设备，如 ESP8285，必须做以下修改。

```
CONFIG_PARTITION_TABLE_FILENAME="partitions_two_ota.1MB.csv"
CONFIG_ESPTOOLPY_FLASHSIZE_1MB=y
CONFIG_ESPTOOLPY_FLASHSIZE="1MB"
CONFIG_ESP8266_BOOT_COPY_APP=y
```

可以用 esptool.py 工具检查你使用的 ESP 设备闪存大小：

```bash
esptool.py -p (PORT) flash_id
```

### TCP 转发的串口

该功能在 TCP 和 Uart 之间提供了一个桥梁：
```
发送数据   ->  TCP  ->  Uart TX -> 外部设备

接收数据   <-  TCP  <-  Uart Rx <- 外部设备
```

![uart_tcp_bridge](https://user-images.githubusercontent.com/17078589/150290065-05173965-8849-4452-ab7e-ec7649f46620.jpg)

当 TCP 连接建立后，ESP 芯片将尝试解决首次发送的文本。当文本是一个有效的波特率时，转发器就会切换到该波特率。例如，发送 ASCII 文本 `115200` 会将波特率切换为 115200。
由于性能原因，该功能默认不启用。你可以修改 [wifi_configuration.h](main/wifi_configuration.h) 来打开它。

----

## 开发

请查看其他分支以了解最新的开发进展。我们欢迎任何形式的贡献，包括但不限于新功能、关于电路的想法和文档。

如果你有什么想法，欢迎在下面提出：
- [新的 Issues](https://github.com/windowsair/wireless-esp8266-dap/issues)
- [新的 pull request](https://github.com/windowsair/wireless-esp8266-dap/pulls)

# 致谢

归功于以下项目、人员和组织。

> - https://github.com/thevoidnn/esp8266-wifi-cmsis-dap for adapter firmware based on CMSIS-DAP v1.0
> - https://github.com/ARM-software/CMSIS_5 for CMSIS
> - https://github.com/cezanne/usbip-win for usbip windows

- [@HeavenSpree](https://www.github.com/HeavenSpree)
- [@Zy19930907](https://www.github.com/Zy19930907)
- [@caiguang1997](https://www.github.com/caiguang1997)
- [@ZhuYanzhen1](https://www.github.com/ZhuYanzhen1)

## 许可证
[MIT 许可证](LICENSE)
