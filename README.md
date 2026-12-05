# EQ-T 1.1.0 源码

基于 OnStepX 10.24c，网页基于 SmartWebServer 2.08l，支持赤道仪双轴、电调焦、快门、Wi-Fi网页、OTA和太阳系跟踪。

## 编译

安装 VS Code 的 PlatformIO 插件，打开本文件所在目录，选择 `eq_wifi` 后点击 Build。

也可安装 Python 与 PlatformIO，在本目录执行 `python -m platformio run -e eq_wifi`。

编译结果在 `.pio/build/eq_wifi/firmware.bin`。首次安装用串口烧录，后续可通过网页OTA上传应用固件。Wi-Fi版本已有实板记录，蓝牙组合版本仍需验证。

## 改成自己的硬件

| 文件 | 修改内容 |
|---|---|
| `EQ_ZDT3.h` | 电机、快门、I²C引脚，存储器地址和缓存，Wi-Fi默认设置 |
| `Motion.h` | 电机整步数、细分、减速比、调焦位移比例、运动锁 |
| `Config.h` | 驱动类型、方向、速度、行程、RTC和参数存储类型 |
| `platformio.ini`、分区CSV | ESP32 Flash容量和分区 |

当前配置为经典ESP32、8MB Flash、三路STEP/DIR、DS3231 RTC和32KB MB85RC256 FRAM。源码已开放运动，主轴按200整步、16细分、100∶1配置，调焦0.5脉冲/微米仍需按机构标定。

当前程序约1.275MiB。2MB Flash可改为单应用、串口升级；4MB可重新分区保留OTA。包内默认8MB分区，调整容量后需要重新编译、串口重刷分区。其他ESP32系列需另外适配。

参数存储固定布局占1341字节，剩余用于天体库，当前关闭PEC。源码提供以下选择，替换器件后需验证读写。

| 参数存储 | `Config.h` 的 `NV_DRIVER` |
|---|---|
| ESP32内部Flash模拟4KB EEPROM | `NV_DEFAULT` |
| 24C32 / 24C64 EEPROM，4KB / 8KB | `NV_2432` / `NV_2464` |
| 24C128 / 24C256 EEPROM，16KB / 32KB | `NV_24128` / `NV_24256` |
| MB85RC64 / MB85RC256 FRAM，8KB / 32KB | `NV_MB85RC64` / `NV_MB85RC256` |

换用外置存储器时核对 `NV_ADDRESS` 和I²C电平，EEPROM将 `NV_CACHED` 设为 `true`。24C16虽有配置项，但现有驱动的寻址方式需要修正后验证。SPI存储器需要另加驱动。内部Flash方案使用延迟保存，写入时可能暂停步进定时中断。

## 默认连接

Wi-Fi为 `EQ-T`，密码 `eqzdt3setup`，网页为 `http://192.168.8.1/`。OTA页面为 `/update.htm`，管理员为 `admin`，初始管理密码为 `password`。已保存的设置可能覆盖源码默认值。

## 开源来源

OnStepX与SmartWebServer的上游作者为Howard Dutton。保留上游GPL许可证和源码版权声明，见 `LICENSE`。Astronomy Engine的MIT许可证和来源记录位于 `src/lib/astronomy-engine/`。
