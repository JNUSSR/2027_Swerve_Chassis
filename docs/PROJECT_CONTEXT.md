# JNUSSR 2027 舵轮底盘固件 — 长期维护上下文与交接手册

> **文档定位**：本文件是 `2027_Swerve_Chassis` 仓库的**单一真相源（Single Source of Truth）**，供人类开发者与每一次新开启的 AI 对话快速建立完整上下文，避免重复口述历史背景。  
> **配套入口**：AI 行为准则与硬红线见根目录 [`AGENTS.md`](../AGENTS.md)；仓库总览见 [`README.md`](../README.md)。

---

## 1. 当前版本基线与里程碑日志

| 字段 | 当前状态 |
| :--- | :--- |
| **仓库路径 / 远程** | `E:\JNU_SSR\2027_Swerve_Chassis` / `https://github.com/JNUSSR/2027_Swerve_Chassis.git` |
| **硬件平台** | DM02 开发板（STM32H723，1 MB Flash，128 KB DTCM + 320 KB RAM_D1 + 32 KB RAM_D2 + 16 KB RAM_D3 + 64 KB ITCM） |
| **当前归档里程碑** | **`V3.1`（`feat/local-odometry`，基于 `V2_Final`）已实车验收通过**（新增 HAL 无关 IMU 抽象层 + 1 kHz 舵轮轮式/IMU 融合局部里程计、实车标定轮半径 `0.0549 m`、放宽归零容差 `HomeTolerance = 0.12 rad`、`ENABLE_XCP=OFF` 专属 `USART10` 15 通道 VOFA+ JustFloat 调试遥测，并独立整理 Simulink 工作区至 `E:/JNU_SSR/2027_Swerve_Simulink/`） |
| **Simulink 模型快照** | `SwerveControl` **v1.39**（规范化 Mask 参数面板版，MATLAB R2024b Embedded Coder，配套 `SwerveControl_Data.sldd` 共享字典；含 `Command_Frame` 世界系无头控制与停稳防热切切换、`TranslationLeadTime = 0.02 s`、`Twist_Planner` 世界系共享摩擦圆 `AccelerationLimit = 2.1 m/s²`、底层保护斜坡 `2000 rad/s²`、限速轨迹角选支、原始电机坐标 `±11.0 rad` 软限位；实车标定 `SwerveWheelRadius = 0.0549 m`、`HomeTolerance = 0.12 rad`） |
| **主机单元测试** | **12 / 12 通过**（CTest，MinGW GCC + Ninja，离线独立于外部 Simulink 目录） |
| **本地外部目录（本机参考）** | MATLAB：`E:/MATLAB R2024b`；主模型：`E:/JNU_SSR/2027_Swerve_Simulink/model/SwerveControl.slx`（+ `SwerveControl_Data.sldd`，回归基线位于 `baselines/`）；Simulink 代码生成：`E:/JNU_SSR/SimulinkEmbeddedCoder/SwerveControl_ert_rtw`（全局 `CacheFolder` 锁定为 `E:/JNU_SSR/SimulinkEmbeddedCoder/cache`，仅写在本地 `CMakeUserPresets.json`） |

### 里程碑演进记录（Changelog）

| 阶段 / 版本 | 日期 | 核心成果 | 实车状态 |
| :--- | :--- | :--- | :--- |
| **Stage 1** (`ca93102`) | 2026-12 | 搭建 2027 舵轮底盘基线：iBUS 遥控 + 安全状态机 + 旧模型 `SwerveControlCodeGen_steer_corrected` + BMI088 6 轴 VQF + USART10 XCP 非阻塞传输层底座 + 8 项主机单测。 | 已验证 |
| **Stage 2** (`v0.2.0-stage2-xcp`) | 2026-12 | ① 切换为 `SwerveControl` v1.20（接入 `yaw` 与去零偏 `gyro_z`，原生 `ready` 归零门控）；② 打通 XCP External Mode（`xcp_chassis_bridge` + 无锁 `xcp::EventGate` + 500 Hz 2 分频 + 后台断线自动恢复 + 双模式 `xcp_off_stubs`）；③ 实现 CMake 配置期自动同步 Simulink 源码与 `.mk` XCP 宏；④ 将 XCP 内存池和 UART10 队列迁入 `RAM_D1`（DTCM 占用从 99.1% 降至 70.2%）；⑤ 主机单测扩至 9 项。 | **已上车实测，效果良好并归档** |
| **Stage 2.5** (`feat/modular-swerve-model` → `main`) | 2026-12 | 接入规范化 `SwerveControl` **v1.26**（`2_Swerve_Kinematics` 封装为三页 Mask 参数面板 + 内嵌 MATLAB Function，零外部 `.m` 依赖；总线迁入 `SwerveControl_Data.sldd`；速度斜坡改为统一 `800 rad/s²`；14 个 Mask 参数进入 `SwerveControl_P`）。手写固件与测试零改动，关键编译与主机 9/9 单测通过。 | **已上车实测可用并合入 `main`** |
| **Stage 2.6** (`feat/steering-angle-selection` → `main`) | 2026-12 | 升级至 `SwerveControl` **v1.27**：① 转向选支参考由实测角改为限速轨迹角（`offset - position`），实测角继续用于驱动余弦补偿；② 原始电机坐标软件限位由 `±2π` 放宽至 `±11.0 rad`（直接计入零偏、距 `±12.5 rad` 留 `1.5 rad` 余量），候选分支扩至 11 个；③ 补齐模型 `TLCOptions = '-aExtModeXCPClassicInterface=0'` 并解除旧预览字典引用。定向仿真、关键固件构建与主机 9/9 单测通过。 | **已上车实测改善并合入 `main`** |
| **Stage 2.7** (`feat/friction-circle-shaper` → `main`) | 2026-12 | 升级至 `SwerveControl` **v1.33**：① 在航向控制后、运动学前新增独立 Mask 子系统 `Twist_Planner`（单 MATLAB Function + `persistent` 世界系速度状态，四轮最大加速度同比例缩比，实车定稿 `AccelerationLimit = 2.1 m/s²` 进入 `SwerveControl_P.Twist_Planner_AccelerationLimit`）；② 航向纠偏后增加轮速可行域检查，打通 `ready` 归零清零/同步锁 `yaw` 与松旋转杆稳定判停（替代旧 600 ms 提前超时）；③ 几何/轮径/减速比/轮速上限抽入 `.sldd` 共享参数对象，底层保护斜坡调宽至 `2000 rad/s²`。定向仿真、关键固件构建与主机 9/9 单测通过。 | **已上车实测验证通过并合入 `main`** |
| **Stage 2.8** (`feat/headless-world-control` → `main`) | 2026-12-17 | 升级至 `SwerveControl` **v1.39**：① 在航向控制前新增独立 Mask 子系统 `Command_Frame`，仅扩展输入 `field_requested`，实现策略 2 停稳切换（100 ms 窗口，双向禁热切）、相对世界系平动投影、`SWD=ON` 启动零指令门控、断使能重使能重置正前方与切换当拍重锁航向，实车定稿小陀螺平动超前补偿 `TranslationLeadTime = 0.02 s`；② 固件接入 `SWD`（CH10，`channels[9]`），遥控限幅拆分为旋转不变的 `LimitCommand`，并修复 `SWA`/`SWD` 物理拨杆中途 `1500±100` 误触发 `InvalidChannels` 问题（`SWA` 中间态立即断使能且不授 `SawOff`，`SWD` 中间态保持最近有效端点）。整模仿真、主机 9/9、四套固件及两套传输编译检查通过，验证记录见 `docs/HEADLESS_VALIDATION.md`。 | **已上车实测验证通过并合入 `main`** |
| **Stage 2.9 / `V2_Final`** (`feat/buzzer-feedback` → `main`) | 2026-12-17 | 纯固件新增板载无源蜂鸣器声音反馈（零 Simulink / Bus 改动）：① 新增 HAL 无关 `buzzer::AlertController`（`User_File/3_Module/Buzzer/`），由 `ChassisTask` 1 kHz 末尾仅在音调变化时非阻塞写 `TIM12 CH2`；② 归零就绪（`Controlling && ready` 上升沿）播放 `C6-E6-G6-C7` 上升琶音（`70/5/70/5/70/5/180 ms`，总长 `405 ms`），非正常故障立即以 `E7 (2637 Hz)` 响 `1000 ms` 并每 `5000 ms` 重复；开机未连遥控保持静音，全故障经有效 `SWA=OFF` + 归中 `200 ms` 消音；③ 修复 `bsp_buzzer` 除零、显式 `Silence()` 及 `TIM12` 无预装载降 `ARR` 时 `CNT` 越界保护。主机 CTest 扩至 10/10，四套固件与两套传输编译检查通过，封板打标 **`V2_Final`**。 | **已上车实测验证通过并打标 `V2_Final`** |
| **V3.1** (`feat/local-odometry`) | 2026-12-21 | ① 新增 HAL 无关 IMU 抽象层（`User_File/3_Module/Imu/`，统一 `base_link` FLU、保留 BMI088 16,000 拍控制输入逐位等价，预留旋转外参/杆臂占位供后续 Epson M-G365PDF1 无缝接入）与独立 `TIM5` 硬件微秒时间戳（BMI088 DRDY + FDCAN2 RX）；② 新增 1 kHz 舵轮轮式+IMU 融合局部里程计（`User_File/3_Module/Odometry/`，复用 `SwerveControl_P` 几何与零偏参数、航向信任 IMU、IMU 约束四轮平移 + ≥3 轮一致性抗打滑、10 ms 精确面积滤波 + 中点航向 `sinc` 圆弧投影、`Controlling && ready` 上升沿自动归零并递增 `reset_count`、无锁 seqlock 快照 `g_local_odometry_snapshot` / `Chassis_ReadLocalOdometry`）；③ 实车通过 X/Y/旋转三轴交叉标定包胶轮有效半径 `SwerveWheelRadius = 0.0549 m`（同步 `kWheelRadius`），9.6 m 往返 X 闭环误差 `1.46 cm`、零打滑；④ 放宽 `HomeTolerance = 0.12 rad` 消除原地静摩擦卡归零；⑤ `ENABLE_XCP=OFF` 专属 `USART10` 100 Hz 15 通道 VOFA+ JustFloat 调试遥测（含 `I14 = stop_reason`，DMA 缓冲位于 `.ram_d2`）；⑥ 外部 Simulink 模型独立整理至 `E:/JNU_SSR/2027_Swerve_Simulink/` 并锁定全局 `CacheFolder`。主机 CTest 扩至 12/12，四套固件与两套传输检查全通过。 | **已上车实测验证通过** |
| **V3.2**（规划中） | TBD | 上下位机高速通信（DM02 ↔ ROS 2 上位机：高频上报局部里程计/IMU/未来 3 路 DT35 + 接收 `cmd_vel` 与安全控制权仲裁）与 Epson M-G365PDF1 接入。 | 待启动 |

---

## 2. 硬件平台与外设 / 中断 / 总线映射

### 2.1 外设分配表

| 外设 / 总线 | 用途 | 关键配置 / ID 映射 | 代码入口 |
| :--- | :--- | :--- | :--- |
| **`FDCAN2`** | 舵轮底盘 8 颗电机 | 驱动轮 M3508/C620：`0x201`~`0x204`（`0x200` 电流帧 1 kHz 下发）；转向达妙 MIT：`0x005`~`0x008`（每 5 ms 轮询下发 1 颗） | `User_File/4_Task/ChassisTask/ibus_chassis_task.cpp` |
| **`UART7`** | iBUS 遥控接收 | DMA `ReceiveToIdle`，提供原子快照 `IBus_GetSnapshot()` | `User_File/2_Device/Remote/IBus/ibus_uart.cpp` |
| **`SPI2` + `EXTI15_10`** | BMI088 加速度计 & 陀螺仪 | DRDY 触发链式 DMA；初始化前临时提至 NVIC 优先级 4 轮询完成，随后恢复优先级 5 | `User_File/2_Device/BSP/BMI088/bsp_bmi088.cpp` |
| **`USART10`** | XCP External Mode / VOFA+ 遥测 | 921600 8N1，RX/TX 双 DMA（`DMA2_Stream1` / `DMA2_Stream2`），NVIC 优先级 7：`ENABLE_XCP=ON` 时归 XCP 独占；`ENABLE_XCP=OFF` 时由 `UartTask` 100 Hz 非阻塞 DMA 发送 15 通道 VOFA+ JustFloat 里程计与故障码遥测（64 B 缓冲放 `.ram_d2`） | `xcp_rtiostream_uart10.cpp` / `Uart_Task.cpp` |
| **`TIM5`** | 高精度系统时间戳 | 3600 s 周期溢出回调 `SYS_Timestamp` | `User_File/1_Middleware/System/Timestamp/` |
| **`TIM6`** | 1 s 周期回调 | `Task1s_Callback()` | `User_File/4_Task/tsk_config_and_callback/` |
| **`TIM7`** | 1 ms 周期调度 | 依次调用 BMI088 看门狗、`Chassis_Task_1ms_Notify()`、IWDG 喂狗 | `User_File/4_Task/tsk_config_and_callback/` |
| **`TIM12`** | 板载无源蜂鸣器 | `TIM_CHANNEL_2` PWM（1 MHz 计数，`G3~A7` 有效音域），`Task_Init()` 静音初始化，`ChassisTask` 状态变化驱动 | `User_File/2_Device/BSP/Buzzer/bsp_buzzer.cpp` |
| **`ADC1`** | 板载电源监控 | `BSP_Power.Init(false, false, true)` 开启 DC5 为 BMI088 供电 | `User_File/2_Device/BSP/Power/` |
| **`DWT->CYCCNT`** | 微秒级耗时统计 | 统计 `step_max_us`、`extmode_event_max_us`、`cycle_max_us` 及 `xcpSleep` 短延时 | `ibus_chassis_task.cpp`、`xcp_platform_custom.cpp` |

### 2.2 CPU Cache 状态

- `Core/Src/main.c` **仅开启了 I-Cache（`SCB_EnableICache()`），未开启 D-Cache**。
- 仍坚持将外设 DMA 缓冲放入 `.ram_d2` 并保持 32 字节对齐（如 `txDmaBuffer` 的 `alignas(32)`），以便未来开启 D-Cache 时平滑迁移 MPU/Cache 维护。

---

## 3. 软件分层架构与 FreeRTOS 调度模型

### 3.1 仓库目录职责

```text
2027_Swerve_Chassis/
├── AGENTS.md                           # AI 协作规则与安全红线入口
├── README.md                           # 仓库简介与快速上手
├── docs/PROJECT_CONTEXT.md             # 本文档（可持续维护的系统上下文）
├── CMakeLists.txt                      # 固件主构建（含 Simulink 自动同步与双模式 XCP）
├── CMakePresets.json                   # 跨机共享 Preset（Debug / Release）
├── CMakeUserPresets.json               # 本机私有 Preset（Debug-XCP / Release-XCP，本地忽略）
├── STM32H723XG_FLASH.ld                # 链接脚本（DTCM + .ram_d1_bss + .ram_d2）
├── startup_stm32h723xx.s               # 启动汇编（含 FillD1Zerobss 清零循环）
├── cmake/
│   ├── gcc-arm-none-eabi.cmake         # ARM Cortex-M7 工具链配置
│   ├── stm32cubemx/                    # CubeMX 生成的 CMake 子工程
│   └── sync_simulink_codegen.cmake     # Simulink 代码与 XCP 宏自动同步脚本
├── Core/ Drivers/ Middlewares/ USB_DEVICE/ dm02_test.ioc  # CubeMX 工程
├── User_File/
│   ├── 1_Middleware/                   # 算法（VQF 6轴/PID/滤波）、外设驱动（CAN/SPI/UART/ADC/WDG）、时间戳
│   ├── 2_Device/                       # DM02 板级设备（BMI088、DJI/达妙电机、iBUS、电源、蜂鸣器）
│   ├── 3_Module/
│   │   ├── Buzzer/
│   │   │   └── buzzer_alert_controller.{h,cpp} # HAL 无关蜂鸣器优先级与音符时序状态机（就绪琶音 / 故障告警）
│   │   ├── Chassis/
│   │   │   ├── ibus_chassis_control.{h,cpp}# 遥控解码、125 组合速度上限、HAL 无关安全状态机
│   │   │   ├── swerve_runtime.{h,cpp}      # SwerveController 封装、有限性检查、未 ready 驱动电流清零
│   │   │   ├── swerve_codegen/             # Simulink ERT 生成快照 + sync_manifest.txt + xcp_codegen_defs.cmake
│   │   │   └── xcp_off_stubs/              # ENABLE_XCP=OFF 与主机单测专用极简桩头（rtw_extmode.h / sysran_types.h）
│   │   ├── Imu/
│   │   │   ├── imu_sample.{h,cpp}          # HAL 无关统一 IMU base_link FLU 抽象与外参旋转（预留 Epson G365）
│   │   │   └── bmi088_imu_adapter.{h,cpp}  # BMI088 适配器（零偏/健康/独立时间戳，单位阵下逐位等价原输入）
│   │   └── Odometry/
│   │       ├── local_odometry.{h,cpp}      # 1 kHz 舵轮轮式+IMU 融合局部里程计（抗打滑、精确面积滤波、sinc 投影）
│   │       └── swerve_odometry_parameters.{h,cpp} # 复用 SwerveControl_P 机械参数与一致性校验
│   ├── 4_Task/
│   │   ├── ChassisTask/                # 1 kHz 底盘控制主任务、CAN 硬件打标与 seqlock 里程计发布
│   │   ├── ExternalMode/               # XCP 桥接、无锁事件门控、自定义平台层与 USART10 rtIOStream
│   │   ├── MAVLink/                    # 低优先级串口任务（Uart_Task.{h,cpp}：iBUS 轮询 + XCP-OFF VOFA+ 遥测）
│   │   └── tsk_config_and_callback/    # 外设初始化与 TIM/CAN/EXTI 回调总路由
│   └── 5_Protocol/                     # iBUS 解析器与 MAVLink v2 协议头
└── Tests/Communication/                # 独立主机侧 CTest 单元测试套件（12 项）
```

### 3.2 FreeRTOS 任务清单

| 任务名 | 优先级 | 栈大小 | 触发方式 | 职责 | 定义位置 |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **`ChassisTask`** | `osPriorityHigh` | 2048 B (`512*4`) | `TIM7` 1 ms 信号量 | 状态机更新、读取 BMI088、步进 `SwerveControl_Obj`、500 Hz `XcpChassisBridge_OnStep()`、CAN2 电机下发 | `Core/Src/freertos.c` + `ibus_chassis_task.cpp` |
| **BMI088 VQF Task** | `osPriorityAboveNormal4` | 8192 B（静态 `vqfTaskStack[2048]`） | SPI2 DMA 完成后任务通知 | 消费 SPSC 队列，执行 6 轴 VQF 解算、静止检测与陀螺零偏估计，原子发布 `Struct_BMI088_Attitude` | `User_File/2_Device/BSP/BMI088/bsp_bmi088.cpp` |
| **`XcpBackground`** | `osPriorityNormal` | 4096 B（仅 `ENABLE_XCP=ON`） | 1 ms 轮询循环 | `extmodeInit()`、`extmodeBackgroundRun()`、链路断线/热拔恢复与 `EventGate` 排空复位 | `User_File/4_Task/ExternalMode/xcp_chassis_bridge.cpp` |
| **`MAVLinkTask`** | `osPriorityNormal` | 2048 B (`512*4`) | 周期循环 | 预留上位机 MAVLink 通信任务 | `Core/Src/freertos.c` + `Uart_Task.cpp` |

> **启动初始化顺序**（`Core/Src/freertos.c`）：`MX_FREERTOS_Init()` 先调 `Chassis_Task_Init()`（绑定电机、初始化 `SwerveRuntime`、零电流、若启用 XCP 则拉起 `XcpBackground`），再调 `Task_Init()`（开启时间戳、CAN2、电源 DC5、BMI088 + VQF、TIM6/TIM7），确保首帧 CAN 中断到达前电机对象已就绪。

---

## 4. 底盘控制策略、安全状态机与 LiveWatch 观测

### 4.1 遥控映射与物理参数（`ibus_chassis_control.h`）

- **齿轮比 / 电流换算**：`kDriveGearRatio = 3591/187 ≈ 19.2032`；`kCurrentScale = 16384/20 = 819.2`（驱动输出限幅 `±10 A`）。
- **几何与轮速上限**：有效滚动轮半径 `0.0549 m`（110 mm 包胶轮实车三轴标定，与 `.sldd` 中 `SwerveWheelRadius` 一致），轮心坐标 `(±0.34, ±0.34) m`，单轮电机轴转速上限 `800 rad/s`（`LimitTwist` 保持线/角速度比例等比缩放）。
- **三档速度限制**：
  - 线速度幅值：`{0.6, 1.2, 2.0} m/s`；
  - 角速度幅值：`{1.0, 2.0, 3.0} rad/s`。
- **关键通道** 使用零起始索引，CH0 横移、CH1 前进、CH3 旋转、CH6 (`SWA`) 使能开关、CH8 档位（`1000/1500/2000`）。SWA 的 `1000 ±100` 为 OFF，`2000 ±100` 为 ON，`1500 ±100` 为合法禁用中间态。
- **无头请求（当前功能分支）** 使用 SWD / CH10，即零起始 `channels[9]`，集中定义为 `kFieldSwitchChannel`，用户已实车确认。`1000 ±100` 为有头请求，`2000 ±100` 为无头请求，`1500 ±100` 保持最近完整有效遥控帧中的端点请求，控制器新建时默认有头。中间态保持的是请求，已有等待可以在满足模型停稳条件后完成，返回原端点才会取消等待。禁用或故障不会抹除遥控端点记忆，模型的参考角与激活模式仍按原有断使能语义复位。SWA/SWD 的三档容差之外，包括档位间隙与越界值，仍触发 `InvalidChannels` 并消费重新使能许可。遥控解码使用 `LimitCommand` 限制平动圆与角速度，坐标变换及航向修正后的四轮可行域交由模型把关。`LimitTwist` 保留供明确的车体系调用者使用。

### 4.2 状态机与故障锁存

状态转移：`Disabled (0)` → `Acquiring (1)` → `Controlling (2: 归零中 / 3: 运行中)`。

- **安全前提**：
  - 上电先要求观测到有效 `OFF`（`SawOff = true`），且摇杆连续归中 `>= 200 ms` 才允许由 `OFF → ON` 进入 `Acquiring`；
  - SWA 中间态与 OFF 都会立即中断 `Acquiring` 或 `Controlling`，停止原因沿用 `SwitchOff`。只有真实 OFF 端点能授予 `SawOff`。从 OFF 拨向 ON 时经过中间态会保留已授予的许可，原有归中计时不变。运行中退至中间态会消费本次使能许可，之后必须先回真实 OFF 才能重新使能。中间态不会清除已锁存的故障；
  - `Acquiring` 先下发零增益 MIT 指令（`kp=kd=0`）并等待 5 ms，再对未就绪/失能的达妙电机发 `Enter`，收到新帧且 8 电机均在线（超时阈值 `200 ms`）且无故障后进入 `Controlling`；
  - 任意故障（`RemoteOffline`、`InvalidChannels`、`MotorOffline`、`DmFault`、`DmDisabled`、`AcquisitionTimeout`、`TimingOverrun`、`EmergencyStop`、`InvalidModelOutput`、`CanTxFault`）均立即退回 `Disabled` 并消费使能许可。

### 4.3 LiveWatch 调试结构体 `g_chassis_debug`（`ChassisTask.h`）

重点观测字段：
- `state`（`0` 停机 / `1` 握手 / `2` 归零 / `3` 运行）、`stop_reason`、`enable_count`、`saw_off`；
- `tick_overruns`（正常应始终为 `0`）、`can_tx_failures`；
- DWT 峰值耗时：`step_max_us`、`extmode_event_max_us`、`cycle_max_us`（均应远低于 `1000 us`）；
- XCP 状态：`xcp_ready`（`1` 表示 External Mode 门控打开）、`extmode_event_errors`（瞬时 DAQ 丢拍计数）、`xcp_recovery_count`（断线重连恢复次数）；
- 电机反馈与命令：`motor_age_ms[8]`、`dm_status[4]`、`dm_position[4]`、`dm_target[4]`、`drive_current_a[4]`、`twist[3]`。

---

## 5. Simulink 模型接口契约与自动同步工作流

### 5.1 C++ 类与总线接口契约

- **顶层模型对象**：`SwerveController SwerveControl_Obj;`（定义于 `ibus_chassis_task.cpp` 顶层，外部链接，供 XCP 符号表解析）。
- **输入总线 `ExtU_SwerveControl_T`**（每 1 ms 持续步进）：
  - `bool Chassis_Input_Bus_enable`：`state == State::Controlling`（禁用时置 `false`，仍持续 `Step()` 以保持 XCP 仿真时钟和 IMU 波形观测不断流）
  - `bool Chassis_Input_Bus_field_requested`：无头模式请求（SWD / CH10，默认 `false`），实际切换由模型内停稳判据决定；`twist` 平动按已激活模式解释，旋转分量始终为逆时针角速度。输出 Bus 与 `g_chassis_debug` 保持原样。
  - `float Chassis_Input_Bus_yaw`：`attitude.euler.yaw`（单位 rad，范围 `[-π, π]`）
  - `float Chassis_Input_Bus_gyro_z`：`attitude.gyro.z - attitude.gyro_bias.z`（已去零偏，单位 rad/s）
  - `float Chassis_Input_Bus_twist[3]`：`[vx, vy, wz]`（仅 `Controlling` 时传入遥控值，否则为 0）
  - `float Chassis_Input_Bus_dm_pos[4]`：4 颗达妙转向位置反馈（rad）
  - `float Chassis_Input_Bus_dji_vel[4]`：`wheel_omega[i] * kDriveGearRatio`（电机轴角速度 rad/s）
- **输出总线 `ExtY_SwerveControl_T`**：
  - `bool Chassis_Output_Bus_ready`：舵轮归零就绪标志；`false` 时 `SwerveRuntime` 独立将 4 路驱动电流清零
  - `float Chassis_Output_Bus_dji_current[4]`：驱动轮目标电流（A，固件限幅 `±10 A`）
  - `float Chassis_Output_Bus_dm_p_cmd[4]` / `dm_v_des[4]` / `dm_kp[4]` / `dm_kd[4]`：达妙 MIT 控制参数

### 5.2 Simulink 模型配置硬要求（MATLAB R2024b）

1. **External Mode 接口**：自定义硬件 + `SuppressErrorStatus = 'on'` 需保留 `TLCOptions = '-aExtModeXCPClassicInterface=0'`（使用新版 `ext_mode.h` API，已在 v1.27 主模型中正式补齐）。
2. **Enabled Subsystem 复位语义**：Enable 端口设 `States when enabling = reset`；全部 6 个 Outport 设 `Output when disabled = reset` 且初始输出为 `0` / `false`，确保断使能再重使能与全新实例逐拍一致。
3. **禁止上电等待主机**：即使 Simulink 侧勾选了等待启动，本仓库同步脚本也会强制把 `ON_TARGET_WAIT_FOR_START` 覆盖为 `0`。
4. **模型结构与数据字典（v1.33）**：总线定义及共享几何/轮径/减速比/轮速上限由配套 `SwerveControl_Data.sldd` 统一管理（迁移模型须同步携带；后续修改机械参数请改共享字典对象并保留 Mask 中的符号引用）；`Twist_Planner`（位于航向控制之后、运动学之前）为单 MATLAB Function + `persistent` 世界系速度状态的共享摩擦圆规划器，Mask 开放 `AccelerationLimit = 2.1 m/s²`（进入 `SwerveControl_P.Twist_Planner_AccelerationLimit`）；`2_Swerve_Kinematics` 保留三页 Mask 面板、底层 `2000 rad/s²` 保护性斜坡、限速轨迹角选支（`offset - position`）与内部安全常量 `±11.0 rad`（原始电机坐标，距 `±12.5 rad` 留 `1.5 rad` 余量），实测角继续用于驱动余弦补偿。
5. **无头控制（v1.39）**：`Command_Frame` 位于航向控制之前，使用独立 MATLAB Function 和 `persistent` 保存激活模式、启动等待、参考角及连续停稳计数。切入无头时锁存当前 `yaw_ref`，变换角为 `yaw - yaw_ref + gyro_z * TranslationLeadTime`。Mask 参数 `TranslationLeadTime` 实车定稿为 **`0.02 s`**（20 ms），生成 `SwerveControl_P.Command_Frame_TranslationLeadTime`，只影响平动。`Twist_Planner` 始终使用原始 yaw。
6. **禁止行驶中热切换** 请求与激活模式不同时继续执行原模式，拨回原档立即取消等待。仅在延迟 `Ready_z1` 有效、摇杆三轴为零、规划平动不超过 `0.02 m/s`、规划转动不超过 `0.02 rad/s`、四轮轮缘反馈均不超过 `0.05 m/s`、陀螺绝对值不超过 `0.08 rad/s`，且相对窗口起点的包角偏差不超过 `0.02 rad` 连续 100 拍后切换。切换当拍重锁航向保持目标。无头启动在归零和停稳激活前输出零运动指令，有头启动保持原行为。断使能后随 Enabled Subsystem 复位参考角及模式状态。
7. **生成标识符长度** v1.38 将 `MaxIdLength` 从 31 调整为 63，保留完整 `Chassis_Input_Bus_field_requested` 和 `Command_Frame_TranslationLeadTime` 名称。2026-12-17 按用户要求将源模型保存为 **v1.39**，清除 `Command_Frame` 与 `Twist_Planner` 的自定义 Mask 图标文字，使输入输出端口标签与 `1_Heading_Control` 一致显示；关闭这两个模块的输出信号记录及 `Command_Frame` 内部 `field_active`、`field_pending`、`field_yaw_ref` 记录，保留其他模块原有记录。算法、端口、连线和块位置不变，模型更新与连线检查通过。开始开关中间态修复时，仓库已存在生成时间为 `2026-12-17 11:39:56` 的 v1.39 快照。本轮未编辑模型、字典或生成代码，构建前后 SHA-256 核对一致，下文为本轮使用该快照的实测内存数据。

### 5.3 编译期自动同步工作流（`cmake/sync_simulink_codegen.cmake`）

- **日常操作**：在 Simulink 改完模型并点击 **Generate Code** → 回到 CLion 或终端直接编译 `Debug-XCP` / `Release-XCP`，**无需手动拷贝文件或手工修改 `CMakeLists.txt` 宏**。
- **内部机制**：
  1. 本地 `CMakeUserPresets.json`（已由 `.git/info/exclude` 忽略，不入库）为 `Debug-XCP` / `Release-XCP` 配置了 `SIMULINK_CODEGEN_DIR`；
  2. `CMakeLists.txt` 把 `SwerveControl.mk`、`rtw_proj.tmw`、同步脚本本身以及源目录/同级 `slprj/ert/_sharedutils` 的 `.c/.cpp/.h/.hpp` 注册为 `CMAKE_CONFIGURE_DEPENDS` / `GLOB CONFIGURE_DEPENDS`；
  3. 只要 Simulink 重新生成、修改或增删文件，Ninja 在编译前自动触发 CMake Reconfigure → 调用 `cmake/sync_simulink_codegen.cmake`：
     - 同步源码并排除 `ert_main.cpp/.c`，检查主目录与 `_sharedutils` 重名冲突；
     - 使用 `copy_if_different` 保留未变文件的 mtime；
     - 依据 `User_File/3_Module/Chassis/swerve_codegen/sync_manifest.txt` 清理已删除的旧托管文件，绝不误删非托管文件；
     - 解析 `SwerveControl.mk`（支持 `\` 续行、校验宏冲突、校验 `EXT_MODE=1` 与 `MODEL=SwerveControl`、强制 `ON_TARGET_WAIT_FOR_START=0`）生成 `User_File/3_Module/Chassis/swerve_codegen/xcp_codegen_defs.cmake`；
  4. **离线 / 队友 / CI 兼容**：当 `SIMULINK_CODEGEN_DIR` 为空时直接跳过同步，使用仓库已提交的 `swerve_codegen/` 与 `xcp_codegen_defs.cmake`；当其非空但路径不存在时直接报 `FATAL_ERROR`。

---

## 6. XCP External Mode 运行时与 STM32H723 内存布局

### 6.1 XCP 运行架构

- **桥接与门控**（`xcp_chassis_bridge.{h,cpp}` + `xcp_event_gate.h`）：
  - `ChassisTask` 每 2 拍（`XCP_EXTMODE_EVENT_DECIMATION=2` → 500 Hz）尝试 `eventGate.TryEnter()` 并调用 `extmodeEvent(0U, simulationTime)`；
  - `XcpBackground` 运行 `extmodeInit()` + `extmodeBackgroundRun()`，设置 `tFinal = EXTMODE_SIMULATION_RUN_FOREVER`；
  - 串口拔线/错误时，`RecoverExternalMode()` 关闭 `eventGate` → 等待 `InFlightCount() == 0` 排空 → `extmodeReset()` → `rtIOStreamClose(10)` → 延时自动重建连接，全程不影响底盘 1 kHz 控制。
- **平台层与串口层**（`xcp_platform_custom.{h,cpp}` + `xcp_rtiostream_uart10.cpp`）：
  - 固件侧 `XCP_PRINTF` 置为空操作避免打印阻塞；互斥锁映射到带优先级继承的 `osMutexPrioInherit`；
  - USART10 使用无锁单生产者/单消费者环形队列 `XcpByteQueue`（RX 4 KB + TX 4 KB）配合 256 B DMA 块发送。

### 6.2 内存分区布局（`V3.1` / v1.39 `Release-XCP` 实测数据）

| 内存区域 | 地址与总容量 | 放置内容 | `Release-XCP` 实测占用 | 备注 |
| :--- | :--- | :--- | :--- | :--- |
| **`DTCMRAM`** | `0x20000000` (128 KB) | `.data`、`.bss`、`SwerveControl_Obj` (760 B)、`SwerveControl_P` (504 B)、`g_local_odometry_snapshot` (416 B)、FreeRTOS `ucHeap` (15 KB)、`vqfTaskStack` (8 KB)、预留 `_Min_Heap_Size` (16 KB) + `_Min_Stack_Size` (32 KB) | **93,360 / 131,072 B (71.23%)** | 含 48 KB 预留堆栈 |
| **`RAM_D1`** | `0x24000000` (320 KB) | `.ram_d1_bss (NOLOAD)`，XCP 两块池及 UART10 的 `rxQueue` / `txQueue` | **25,072 / 327,680 B (7.65%)** | `.ram_d1_bss` 为 `NOBITS`，大小 `0x61f0` |
| **`RAM_D2`** | `0x30000000` (32 KB) | `.ram_d2 (NOLOAD)`：`UART*_Manage_Object`、`SPI*_Manage_Object`、`txDmaBuffer`（`ENABLE_XCP=OFF` 时含 64 B `odometryVofaDmaFrame`） | **17,088 / 32,768 B (52.15%)** | 外设 DMA 缓冲专用 |
| **`FLASH`** | `0x08000000` (1024 KB) | 代码与常量（含 XCP 运行时、模型、蜂鸣器、IMU 抽象与局部里程计） | **146,548 B (13.98%)** | `V3.1` 实测 |

**关键实现细节（不可误改）**：
1. `xcp_platform_custom.h` 与 `xcp_rtiostream_uart10.cpp` 在 `#if defined(__arm__) && !defined(XCP_PLATFORM_HOST_TEST)` 下将段名设为 **`.bss.ram_d1_bss`**（让 GCC 在 `.obj` 级别即输出 `NOBITS`，无 `PROGBITS` 冲突）；
2. `STM32H723XG_FLASH.ld` 中 `.ram_d1_bss (NOLOAD) : ALIGN(8)` **必须写在通用 `.bss` 规则之前**，否则会被 `*(.bss*)` 提前吞进 `DTCMRAM`；
3. `startup_stm32h723xx.s` 在 `Reset_Handler` 中位于 `FillZerobss` 之后、`__libc_init_array` 之前清零 `_sram_d1_bss`..`_eram_d1_bss`（STM32H723 AXI SRAM 复位默认使能）。

---

## 7. 构建矩阵、主机测试与二进制核查命令

### 7.1 四套固件构建 + 传输检查

```powershell
# 无 XCP（OFF）
cmake --preset Debug; cmake --build --preset Debug
cmake --build --preset Debug --target xcp_transport_compile_check
cmake --preset Release; cmake --build --preset Release
cmake --build --preset Release --target xcp_transport_compile_check

# 带 XCP（ON，自动同步 Simulink 代码）
cmake --preset Debug-XCP; cmake --build --preset Debug-XCP
cmake --preset Release-XCP; cmake --build --preset Release-XCP
```

### 7.2 主机侧单元测试（12 项）

```powershell
cmake -S Tests/Communication -B build/host-tests -G Ninja
cmake --build build/host-tests
ctest --test-dir build/host-tests --output-on-failure
```

当前 12 项测试：`communication_tests`、`chassis_tests`（含安全/125 组合速度/故障锁存 + 脏实例复位等价性 + 航向修正可观测性）、`buzzer_alert_tests`、`xcp_byte_queue_tests`、`xcp_platform_tests`、`vqf_tests`、`bmi088_spsc_queue_tests`、`spi_chain_tests`、`xcp_uart_transport_tests`、`xcp_event_gate_tests`、`imu_abstraction_tests`（外参旋转、异常标志与 16,000 拍控制路径逐位等价）、`local_odometry_tests`（16 方向直行、多圈圆弧解析解、打滑剔除与多轮冲突冻结、跨 3600 s 时间回绕、5 ms 舵角相位补偿、复位与故障语义、精确面积滤波）。

无头分支扩充 `chassis_tests` 覆盖 SWD 合法边界、非法值故障锁存、旋转不变限幅、生成代码各角度与多圈投影、无头启动零指令等待和断使能复位等价。`Tests/Model/verify_headless_model.m` 通过原生 MATLAB MCP 运行整模仿真，覆盖双向等待与取消、停稳条件、航向重锁、连续多圈旋转、非零超前补偿、轮速上限和规划加速度，并与修改前模型进行有头模式逐拍输出比较。该 MATLAB 验证需要本机外部模型和保存前备份，主机 CTest 仍完全离线。

开关中间态修复新增两路通道全部 `uint16_t` 取值的分类回归，以及 SWA 中间态上电、OFF 经中间态至 ON、握手/运行中退至中间态、故障许可与归中计时测试。SWD 测试覆盖上电默认、双向保持、长时间停留、无效帧不得污染端点记忆、禁用/故障后保持及中间态不能屏蔽电机故障。另将经过中间态的遥控请求接入现有生成控制器，与直接端点请求进行全部输出逐拍比较，覆盖双向等待、取消与停稳窗口。蜂鸣器反馈新增 `buzzer_alert_tests`，覆盖 `C6-E6-G6-C7` 405 ms 旋律边界、故障 `E7` 打断与 5 s 周期、开机未连遥控静音、安全 `OFF` + 归中 200 ms 确认消音及 `uint32_t` 回绕。全部 CTest 10/10，Debug、Release、Debug-XCP、Release-XCP 与 Debug/Release 的 `xcp_transport_compile_check` 全部通过并已实车验收封板 **`V2_Final`**。

### 7.3 ELF 内存与启动快速审计命令

```powershell
# 核查段类型（.ram_d1_bss 必须为 NOBITS）与地址
arm-none-eabi-readelf -S build/Release-XCP/dm02_test.elf | Select-String -Pattern "ram_d1_bss|\.bss|ram_d2"

# 核查关键符号归属（D1=0x2400xxxx, D2=0x3000xxxx, DTCM=0x2000xxxx）
arm-none-eabi-nm -S build/Release-XCP/dm02_test.elf | Select-String -Pattern "xcpMem|rxQueue|txQueue|txDmaBuffer|SwerveControl_Obj|SwerveControl_P"

# 核查启动清零顺序
arm-none-eabi-objdump -d --disassemble=Reset_Handler build/Release-XCP/dm02_test.elf
```

---

## 8. 已知注意事项与后续演进方向

1. **STM32CubeMX 重新生成代码后必检清单**：
   - 核对 `STM32H723XG_FLASH.ld` 是否保留 `.ram_d1_bss`（在 `.bss` 之前）与 `.ram_d2`；
   - 核对 `startup_stm32h723xx.s` 是否保留 `_sram_d1_bss` / `_eram_d1_bss` 与 `FillD1Zerobss` 循环；
   - 核对 `Core/Src/freertos.c` 中 `USER CODE` 块内的 `Chassis_Task_Init()` / `Task_Init()` 顺序未被覆盖。
2. **新机器首次拉取配置 XCP**：
   - 在仓库根目录创建本地 `CMakeUserPresets.json`（参考本机结构，配置 `ENABLE_XCP=ON`、`MATLAB_ROOT`、可选 `SIMULINK_CODEGEN_DIR`），并通过 `.git/info/exclude` 排除以免污染 Git。
3. **后续开发方向（Stage 3 候选）**：
   - 基于已打通的 XCP 实车在线调参，进一步优化 v1.20 航向保持/直行控制与抗扰性能；
   - 接入上位机导航/自瞄指令（MAVLink / 串口任务）并与现有 iBUS 安全状态机做受控模式切换；
   - 如后续引入大块日志/通信缓冲，优先利用 `RAM_D1` 剩余 ~300 KB 空间。

---

## 9. 文档持续维护规范（致后续 AI 与开发者）

为确保本文档长期有效而不腐化，**每完成一个功能分支合并或重要架构变更时，只更新以下对应小节即可**：

- [ ] **第 1 节**：更新“当前归档里程碑 / Simulink 模型快照 / 单测数量”，并在《里程碑演进记录》追加一行；
- [ ] **第 2 / 3 节**：若新增外设、修改 NVIC 优先级或新增/调整 FreeRTOS 任务与栈大小，更新对应表格；
- [ ] **第 5 节**：若修改 Simulink `ExtU` / `ExtY` Bus 字段、模型名或代码生成配置，更新接口契约；
- [ ] **第 6 节**：若改动链接脚本或 XCP 内存池/大数组布局，更新实测内存占用表；
- [ ] **`AGENTS.md` / `README.md`**：仅当协作规则、硬安全红线或顶层构建入口发生变化时做精简同步。
