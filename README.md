# JNUSSR 2027 Swerve Chassis

![MCU](https://img.shields.io/badge/MCU-STM32H723-03234B)
![Board](https://img.shields.io/badge/Board-DM02-informational)
![RTOS](https://img.shields.io/badge/RTOS-FreeRTOS-brightgreen)
![Build](https://img.shields.io/badge/Build-CMake%20%2B%20Ninja-064F8C)
![ROBOCON](https://img.shields.io/badge/ROBOCON-2027-red)

暨南大学 SSR 战队 ROBOCON 2027 赛季的舵轮底盘固件，运行于 DM02 开发板，主控为 STM32H723。仓库同时作为 DM02 的通用板级基础工程，其他机构可以直接在此基础上开发。

工程基于 STM32CubeMX、CMake 和 FreeRTOS 搭建，底层驱动框架参考了 [robowalker_train](https://github.com/yssickjgd/robowalker_train.git)。

## 主要特性

- **舵轮底盘闭环控制**：四组舵轮以 1 kHz 闭环运行，M3508 负责驱动，达妙电机负责转向，统一挂在 CAN 总线上。
- **遥控与安全保护**：使用 iBUS 接收机遥控，底盘状态机管理上使能流程、通信超时与故障锁存，出现异常时立即切断输出。
- **Simulink 控制算法**：底盘控制器由 Simulink Embedded Coder 生成，包含世界系无头控制、航向保持、摩擦圆加速度规划和舵角优化。
- **在线调参**：支持 Simulink External Mode，实车运行时可通过串口在线观测和修改模型参数；CMake 配置阶段可自动同步最新的生成代码。
- **姿态解算**：基于板载 BMI088 与 VQF 算法解算底盘姿态，为航向保持提供反馈。
- **上位机通信**：预留 MAVLink v2 通信任务与协议库，用于后续接入导航指令。
- **离线构建与测试**：常规固件编译不依赖 MATLAB，通信与底盘控制逻辑可在 PC 上运行单元测试。

## 硬件接口

| 外设 | 用途 |
| :--- | :--- |
| `FDCAN2` | M3508 驱动电机与达妙转向电机 |
| `UART7` | iBUS 遥控接收 |
| `SPI2` | 板载 BMI088 IMU |
| `USART10` | Simulink External Mode 调参串口 |

## 目录结构

```text
.
├── Core/ Drivers/ Middlewares/   CubeMX 生成代码、HAL 与 FreeRTOS
├── dm02_test.ioc                 CubeMX 工程文件
├── cmake/                        工具链与 Simulink 代码同步脚本
├── User_File/
│   ├── 1_Middleware/             基础算法与外设驱动封装
│   ├── 2_Device/                 电机、IMU、遥控等板级设备
│   ├── 3_Module/                 舵轮底盘模块与 Simulink 生成代码
│   ├── 4_Task/                   FreeRTOS 任务
│   └── 5_Protocol/               iBUS 与 MAVLink 协议
├── Tests/                        主机侧单元测试
└── docs/                         项目文档
```

## 快速开始

### 环境依赖

- CMake 3.22 及以上、Ninja
- `arm-none-eabi-gcc` 交叉编译工具链
- MinGW GCC 或 Clang，用于编译主机侧单元测试
- MATLAB R2024b，仅编译带在线调参功能的固件时需要

### 编译固件

```powershell
cmake --preset Debug
cmake --build --preset Debug
```

发布版本将 `Debug` 换成 `Release` 即可，编译产物位于 `build/<Preset>/dm02_test.elf`。

如需在线调参，先在本地 `CMakeUserPresets.json` 中配置 `MATLAB_ROOT`，再使用 `Debug-XCP` 或 `Release-XCP` 预设编译。若同时配置 `SIMULINK_CODEGEN_DIR`，CMake 会自动同步 Simulink 生成代码。`CMakeUserPresets.json` 只保存本机路径，请勿提交。

### 单元测试

```powershell
cmake -S Tests/Communication -B build/host-tests -G Ninja
cmake --build build/host-tests
ctest --test-dir build/host-tests --output-on-failure
```

## 相关文档

- [`docs/PROJECT_CONTEXT.md`](docs/PROJECT_CONTEXT.md)：系统架构、接口约定、安全约束与内存布局等详细设计
- [`AGENTS.md`](AGENTS.md)：团队协作规范与 AI 会话交接说明
