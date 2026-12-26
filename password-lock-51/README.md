# 电子密码锁（STC15 / 51 单片机）

基于 **STC15W4K32S4** 单片机开发的电子密码锁工程（Keil C51），支持密码输入、RFID 刷卡开锁、掉电数据存储、OLED 界面显示与继电器驱动。

## 文件说明

| 文件 | 功能 |
| --- | --- |
| `main.c` / `main.h` | 主循环与系统初始化 |
| `sys.c` / `sys.h` | 系统时钟与通用延时/辅助函数 |
| `keypad.c` / `keypad.h` | 矩阵按键扫描与密码输入处理 |
| `rc522.c` / `rc522.h` | MFRC522 RFID 射频读卡驱动 |
| `bsp_25Q04.c` / `bsp_25Q04.h` | 25Q04 SPI Flash 掉电存储驱动 |
| `OLED12864.c` / `OLED12864.h` / `FONT.H` | 0.96 寸 OLED12864 显示驱动与字库 |
| `relay.c` / `relay.h` | 继电器开锁控制驱动 |
| `IIC.c` / `IIC.h` | 软件 IIC 通信驱动 |
| `SPI.C` / `SPI.H` | 软件 SPI 通信驱动 |
| `project.uvproj` | Keil uVision C51 工程文件 |

## 编译方式

1. 安装 **Keil C51** 及 STC 器件库（包含 `STC15F2K60S2.H`）。
2. 双击打开 `project.uvproj`，点击 Rebuild 编译生成 `.hex` 固件，使用 STC-ISP 烧录至单片机。
