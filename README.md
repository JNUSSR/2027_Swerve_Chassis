# JNUSSR 2027 Swerve Chassis (DM02)

暨南大学 SSR 战队 ROBOCON 2027 赛季舵轮底盘与 DM02（STM32H723）通用板级固件仓库。

基于 STM32CubeMX + CMake + Ninja + FreeRTOS，底层驱动框架参考 [robowalker_train](https://github.com/yssickjgd/robowalker_train.git)。

## 当前已集成功能

- **四舵轮底盘控制（1 kHz）**：iBUS 遥控输入（UART7）+ Simulink 代码生成舵轮控制器（`SwerveControlCodeGen_steer_corrected`）+ 归零/超时/丢拍/CAN 故障安全状态机。
- **板载 BMI088 + 6 轴 VQF 姿态解算**：DRDY EXTI + SPI2 链式 DMA + SPSC 队列异步解算，提供静止检测、零偏估计与原子姿态快照（`BSP_BMI088.Get_Attitude()`）。
- **通用 XCP 串口底座（预留）**：基于 USART10（921600 8N1）的非阻塞 DMA 传输层，通过 CMake `ENABLE_XCP` 开关控制（默认 `OFF`，待 Simulink 模型开启 External Mode 后接入）。
- **通用协议库**：内置 iBUS 解析器与 MAVLink v2 核心协议头文件（`User_File/5_Protocol/`）。
- **Rhino Pi USB CDC 控制**：Pi 可发送带 CRC16 的底盘速度指令，心跳超时后底盘停车。
- **主机侧单元测试**：9 项 CTest 单元测试覆盖 iBUS、Pi 指令帧、底盘状态机与归零、6 轴 VQF 黄金对照、SPI 链式 DMA、XCP 队列与非阻塞串口状态机。

## 目录结构

- `Core/`、`Drivers/`、`Middlewares/`、`USB_DEVICE/`、`dm02_test.ioc`：STM32CubeMX 工程与 HAL/FreeRTOS 源码
- `User_File/1_Middleware/`：基础算法（含 6 轴 VQF、PID、滤波等）、外设驱动与时间戳
- `User_File/2_Device/`：DM02 板级设备（BMI088、DJI/达妙电机、iBUS 串口、电源/蜂鸣器等）
- `User_File/3_Module/Chassis/`：舵轮底盘控制状态机、`SwerveRuntime` 与 Simulink 生成代码
- `User_File/4_Task/`：FreeRTOS 任务（`ChassisTask`、`MAVLink/Uart_Task`、`ExternalMode` XCP 底座、`tsk_config_and_callback`）
- `User_File/5_Protocol/`：iBUS 与 MAVLink v2 核心协议头文件
- `Tests/Communication/`：主机侧 CTest 单元测试

## 硬件外设与总线映射

| 外设 / 总线 | 用途 | 备注 |
| :--- | :--- | :--- |
| `FDCAN2` | 舵轮底盘电机 | 驱动轮 M3508/C620：`0x201~0x204`；转向达妙电机：`5~8`（MIT 模式） |
| `UART7` | iBUS 遥控接收 | DMA ReceiveToIdle |
| `SPI2` + `EXTI15_10` | BMI088 加速度计 & 陀螺仪 | DRDY 触发链式 DMA，VQF 任务独立解算 |
| `USART10` | XCP External Mode 串口 | 921600 8N1，RX/TX 双 DMA（`DMA2_Stream1/2`） |
| `USB OTG HS` | Rhino Pi 到 STM32 的 USB CDC 虚拟串口 | 13 字节速度帧，50 Hz 心跳，150 ms 超时停车 |
| `TIM5 / TIM6 / TIM7` | 系统时间戳 / 1 s / 1 ms 周期调度 | `TIM7` 驱动 1 kHz 底盘控制与看门狗 |

## Rhino Pi 低速运动测试

STM32 USB CDC 设备端接 Rhino Pi 的 USB Host 口，Pi 上通常会出现 `/dev/ttyACM0`。固件以 50 Hz 接收 13 字节二进制帧，字段依次为 `A5 5A`、版本、使能标志、序号、`vx/vy/wz` 三个小端有符号 16 位值，以及对前 11 字节计算的 CRC16-CCITT（poly `0x1021`，初值 `0xFFFF`）。速度单位为 mm/s 和 mrad/s，运动命令会继续经过底盘限速和已有的故障停车状态机。首次收到 Pi 帧后控制源固定为 Pi，Pi 心跳连续 150 ms 丢失会停车。

在 Rhino Pi 上先架空车轮并确认急停可用，再运行以下短时低速测试。发送脚本仅使用 Python 标准库：

```bash
python3 tools/pi_chassis_command.py --port /dev/ttyACM0 --direction forward --duration 0.5
```

方向可选 `forward`、`backward`、`left`、`right`、`rotate-left`、`rotate-right` 和 `stop`。脚本速度为 0.2 m/s 或 0.2 rad/s，运动时长上限 2 秒，结束时发送 DISARM 停车帧。若系统分配了不同设备名，替换 `--port`。

## 构建与测试

### 1. 环境依赖

- CMake >= 3.22、Ninja
- ARM 交叉编译工具链：`arm-none-eabi-gcc` / `arm-none-eabi-g++`
- 主机测试编译器（Windows 下 MinGW GCC 或 Clang）

### 2. 编译固件

```bash
# Debug 固件
cmake --preset Debug
cmake --build --preset Debug

# Release 固件（-O2 -g，保留调试符号便于 LiveWatch）
cmake --preset Release
cmake --build --preset Release
```

默认输出：`build/Debug/dm02_test.elf` 与 `build/Release/dm02_test.elf`。  
`ENABLE_XCP` 默认 `OFF`；阶段二接入带 External Mode 的 Simulink 模型后，通过 `-DENABLE_XCP=ON -DMATLAB_ROOT=...` 开启。

### 3. 运行主机单元测试

```bash
cmake -S Tests/Communication -B build/host-tests -G Ninja
cmake --build build/host-tests
ctest --test-dir build/host-tests --output-on-failure
```
