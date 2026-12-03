# JNUSSR 2027 Swerve Chassis (DM02)

暨南大学 SSR 战队 ROBOCON 2027 赛季舵轮底盘与 DM02（STM32H723）通用板级固件仓库。

基于 STM32CubeMX + CMake + Ninja + FreeRTOS，底层驱动框架参考 [robowalker_train](https://github.com/yssickjgd/robowalker_train.git)。

## 当前已集成功能

- **四舵轮底盘控制（1 kHz）**：iBUS 遥控输入（UART7）+ Simulink 代码生成舵轮控制器（`SwerveControlCodeGen_steer_corrected`）+ 归零/超时/丢拍/CAN 故障安全状态机。
- **板载 BMI088 + 6 轴 VQF 姿态解算**：DRDY EXTI + SPI2 链式 DMA + SPSC 队列异步解算，提供静止检测、零偏估计与原子姿态快照（`BSP_BMI088.Get_Attitude()`）。
- **通用 XCP 串口底座（预留）**：基于 USART10（921600 8N1）的非阻塞 DMA 传输层，通过 CMake `ENABLE_XCP` 开关控制（默认 `OFF`，待 Simulink 模型开启 External Mode 后接入）。
- **通用协议库**：内置 iBUS 解析器与 MAVLink v2 核心协议头文件（`User_File/5_Protocol/`）。
- **主机侧单元测试**：8 项 CTest 单元测试覆盖 iBUS、底盘状态机与归零、6 轴 VQF 黄金对照、SPI 链式 DMA、XCP 队列与非阻塞串口状态机。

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
| `TIM5 / TIM6 / TIM7` | 系统时间戳 / 1 s / 1 ms 周期调度 | `TIM7` 驱动 1 kHz 底盘控制与看门狗 |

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
