<div align="center">

# JNUSSR 2027 Swerve Chassis · 舵轮底盘固件

![MCU](https://img.shields.io/badge/MCU-STM32H723-03234B)
![Board](https://img.shields.io/badge/Board-DM02-informational)
![RTOS](https://img.shields.io/badge/RTOS-FreeRTOS-brightgreen)
![Build](https://img.shields.io/badge/Build-CMake%20%2B%20Ninja-064F8C)
![ROBOCON](https://img.shields.io/badge/ROBOCON-2027-red)

</div>

暨南大学 SSR 战队 ROBOCON 2027 赛季舵轮底盘固件，运行在 DM02 开发板（STM32H723）上。本仓库也可作为 DM02 的通用基础工程，供其他机构直接复用。

工程基于 STM32CubeMX、CMake 与 FreeRTOS，底层驱动框架参考了 [robowalker_train](https://github.com/yssickjgd/robowalker_train.git)。当前版本为 `V2_Final`，已完成实车验证。

## 主要特性

- **舵轮闭环控制**：四组舵轮 1 kHz 闭环，M3508 驱动，达妙电机转向，共用一路 CAN。
- **Simulink 控制算法**：控制器由 Simulink Embedded Coder 生成，包含世界系无头控制、小陀螺平动超前补偿、航向保持、摩擦圆加速度规划与舵角优化。
- **遥控与安全保护**：iBUS 遥控，状态机统一管理上使能、通信超时与故障锁存，异常时立即切断输出。板载蜂鸣器提示归零就绪和故障。
- **在线调参**：支持 Simulink External Mode，实车运行时通过串口观测信号、修改参数；CMake 配置阶段可自动同步最新生成代码。
- **姿态解算**：板载 BMI088 配合 VQF 算法，为航向保持和世界系控制提供姿态反馈。
- **上位机通信**：预留 MAVLink v2 任务与协议库，用于后续接入导航指令。
- **离线构建与测试**：常规固件编译不依赖 MATLAB，通信与底盘控制逻辑可在 PC 上跑单元测试。

## 硬件接口

| 外设 | 用途 |
| :--- | :--- |
| `FDCAN2` | M3508 驱动电机、达妙转向电机 |
| `UART7` | iBUS 遥控接收 |
| `SPI2` | 板载 BMI088 IMU |
| `USART10` | Simulink External Mode 调参串口 |
| `TIM12` | 板载无源蜂鸣器 |

## 遥控操作

默认通道约定如下：

- 右摇杆控制平动，左摇杆控制自转。
- `SWA` 控制使能。上电或触发保护后，需先拨回 `OFF` 并让摇杆归中，才能再次上使能。
- `SWC` 切换低、中、高三档速度。
- `SWD` 切换车体系有头模式与世界系无头模式。拨动后车辆停稳才会真正切换，避免行驶中方向突变。每次进入无头模式或重新上使能，都以当前车头朝向作为世界系正前方。
- 蜂鸣器在舵轮归零就绪时播放一段上升提示音；发生保护时周期性告警，将 `SWA` 拨回 `OFF` 并让摇杆归中即可消除。

## 目录结构

```text
.
├── Core/ Drivers/ Middlewares/   CubeMX 生成代码、HAL、FreeRTOS
├── dm02_test.ioc                 CubeMX 工程文件
├── cmake/                        工具链与 Simulink 代码同步脚本
├── User_File/
│   ├── 1_Middleware/             基础算法与外设驱动封装
│   ├── 2_Device/                 电机、IMU、遥控等板级设备
│   ├── 3_Module/                 底盘控制、蜂鸣器提示、Simulink 生成代码
│   ├── 4_Task/                   FreeRTOS 任务
│   └── 5_Protocol/               iBUS 与 MAVLink 协议
├── Tests/                        主机侧单元测试
└── docs/                         项目文档
```

## 快速开始

### 环境依赖

- CMake 3.22 及以上、Ninja
- `arm-none-eabi-gcc` 交叉编译工具链
- MinGW GCC 或 Clang，用于主机侧单元测试
- MATLAB R2024b，仅编译带在线调参的固件时需要

### 编译固件

```powershell
cmake --preset Debug
cmake --build --preset Debug
```

发布版把 `Debug` 换成 `Release`。产物位于 `build/<Preset>/dm02_test.elf`。

需要在线调参时，先在本地 `CMakeUserPresets.json` 中设置 `MATLAB_ROOT`，再使用 `Debug-XCP` 或 `Release-XCP` 预设。同时设置 `SIMULINK_CODEGEN_DIR`，CMake 会自动同步 Simulink 生成代码。`CMakeUserPresets.json` 只保存本机路径，不要提交。

### 单元测试

```powershell
cmake -S Tests/Communication -B build/host-tests -G Ninja
cmake --build build/host-tests
ctest --test-dir build/host-tests --output-on-failure
```

## 相关文档

- [`docs/PROJECT_CONTEXT.md`](docs/PROJECT_CONTEXT.md)：系统架构、接口约定、安全约束与内存布局
- [`AGENTS.md`](AGENTS.md)：协作规范与 AI 会话交接说明
