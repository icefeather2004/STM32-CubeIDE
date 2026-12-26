# Projects-Based-On-Microcontrollers

基于不同单片机平台（STM32、STC15 增强型 51 等）的个人嵌入式项目源代码仓库。

## 项目列表

| 项目目录 | 主控芯片 | 开发环境 | 简介 |
| --- | --- | --- | --- |
| [`Reuleaux Triangle`](./Reuleaux%20Triangle) | STM32G431KBT6 | STM32CubeIDE + HAL 库 | 自平衡莱洛三角形机器人（MPU6050 + 卡尔曼滤波 + 串级 PID 动量轮控制） |
| [`password-lock-51`](./password-lock-51) | STC15W4K32S4 | Keil C51 | 电子密码锁（矩阵键盘 + RC522 RFID 刷卡 + W25Q04 存储 + OLED12864 + 继电器） |

## 仓库规范

- 仅提交工程源码、配置文件（`.ioc` / `.project` / `.cproject` / `.uvproj`）与文档。
- 编译产物（`Debug/`、`Release/`、`Listings/`、`Objects/`、`*.hex`、`*.obj`）及个人 IDE 界面文件（`*.uvgui.*`、`*.uvopt*`）均已通过 `.gitignore` 忽略。
