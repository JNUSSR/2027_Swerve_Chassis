# JNUSSR 2027 Swerve Chassis (DM02)

暨南大学 SSR 战队 ROBOCON 2027 赛季舵轮底盘与 DM02（STM32H723）通用板级固件仓库。

基于 STM32CubeMX + CMake + Ninja + FreeRTOS，底层驱动框架参考 [robowalker_train](https://github.com/yssickjgd/robowalker_train.git)。

> **完整架构、接口契约、内存分区与 AI 会话交接手册**：请查阅 [`docs/PROJECT_CONTEXT.md`](docs/PROJECT_CONTEXT.md) 与 [`AGENTS.md`](AGENTS.md)。

## 当前已集成功能（Stage 2 已实车验证）

- **四舵轮底盘控制（1 kHz）**：iBUS 遥控输入（UART7）+ Simulink 代码生成舵轮控制器（`SwerveControl` v1.20，支持 `yaw` / 去零偏 `gyro_z` 接入与原生 `ready` 归零门控）+ 归零/超时/丢拍/CAN 故障安全状态机。
- **板载 BMI088 + 6 轴 VQF 姿态解算**：DRDY EXTI + SPI2 链式 DMA + SPSC 队列异步解算，提供静止检测、零偏估计与原子姿态快照（`BSP_BMI088.Get_Attitude()`）。
- **Simulink XCP External Mode 在线观测与调参**：基于 USART10（921600 8N1）的非阻塞 DMA 传输层 + 无锁事件门控（默认 500 Hz 2 分频）+ 后台断线自动恢复；XCP 内存池与 UART10 队列已迁入 `RAM_D1`（320 KB），通过 `ENABLE_XCP` 支持 OFF/ON 双模式编译。
- **Simulink 生成代码与 XCP 宏自动同步**：配置本机 `SIMULINK_CODEGEN_DIR` 后，CMake 在 Configure 阶段自动增量同步源码与 `SwerveControl.mk` 宏；未配置时自动回退至仓库内快照，保证离线与团队协作编译。
- **通用协议库**：内置 iBUS 解析器与 MAVLink v2 核心协议头文件（`User_File/5_Protocol/`）。
- **主机侧单元测试**：9 项 CTest 单元测试覆盖 iBUS、底盘安全状态机与 v1.20 模型运行时、6 轴 VQF 黄金对照、SPI 链式 DMA、XCP 队列、平台层、串口传输状态机与无锁事件门控。

## 目录结构

- `docs/PROJECT_CONTEXT.md`、`AGENTS.md`：长期维护的系统架构、安全不变量、内存布局与 AI 交接规范
- `Core/`、`Drivers/`、`Middlewares/`、`USB_DEVICE/`、`dm02_test.ioc`：STM32CubeMX 工程与 HAL/FreeRTOS 源码
- `cmake/`：ARM 工具链配置、CubeMX CMake 子工程与 `sync_simulink_codegen.cmake` 自动同步脚本
- `User_File/1_Middleware/`：基础算法（含 6 轴 VQF、PID、滤波等）、外设驱动与时间戳
- `User_File/2_Device/`：DM02 板级设备（BMI088、DJI/达妙电机、iBUS 串口、电源/蜂鸣器等）
- `User_File/3_Module/Chassis/`：舵轮底盘控制状态机、`SwerveRuntime`、Simulink 生成代码快照与 `xcp_off_stubs`
- `User_File/4_Task/`：FreeRTOS 任务（`ChassisTask`、`ExternalMode` XCP 桥接与传输、`MAVLink/Uart_Task`、`tsk_config_and_callback`）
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
- 若开启 `ENABLE_XCP=ON`：需本机安装 MATLAB R2024b（通过 `MATLAB_ROOT` 指定）

### 2. 编译固件

```bash
# 无 XCP 固件（离线默认可用）
cmake --preset Debug
cmake --build --preset Debug

cmake --preset Release
cmake --build --preset Release

# 带 XCP 固件（需在本地 CMakeUserPresets.json 配置 MATLAB_ROOT，可选配 SIMULINK_CODEGEN_DIR 自动同步）
cmake --preset Debug-XCP
cmake --build --preset Debug-XCP

cmake --preset Release-XCP
cmake --build --preset Release-XCP
```

默认输出：`build/<Preset>/dm02_test.elf`。

### 3. 运行主机单元测试

```bash
cmake -S Tests/Communication -B build/host-tests -G Ninja
cmake --build build/host-tests
ctest --test-dir build/host-tests --output-on-failure
```
