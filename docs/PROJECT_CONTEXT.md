# JNUSSR 2027 舵轮底盘固件 — 长期维护上下文与交接手册

> **文档定位**：本文件是 `2027_Swerve_Chassis` 仓库的**单一真相源（Single Source of Truth）**，供人类开发者与每一次新开启的 AI 对话快速建立完整上下文，避免重复口述历史背景。  
> **配套入口**：AI 行为准则与硬红线见根目录 [`AGENTS.md`](../AGENTS.md)；仓库总览见 [`README.md`](../README.md)。

---

## 1. 当前版本基线与里程碑日志

| 字段 | 当前状态 |
| :--- | :--- |
| **仓库路径 / 远程** | `E:\JNU_SSR\2027_Swerve_Chassis` / `https://github.com/JNUSSR/2027_Swerve_Chassis.git` |
| **硬件平台** | DM02 开发板（STM32H723，1 MB Flash，128 KB DTCM + 320 KB RAM_D1 + 32 KB RAM_D2 + 16 KB RAM_D3 + 64 KB ITCM） |
| **当前归档里程碑** | **Stage 2.7 已实车验证通过并合入 `main`**（基于 Stage 2 Tag `v0.2.0-stage2-xcp` 演进，经 `feat/modular-swerve-model` → `feat/steering-angle-selection` → `feat/friction-circle-shaper` 合并） |
| **Simulink 模型快照** | `SwerveControl` **v1.33**（规范化 Mask 参数面板版，MATLAB R2024b Embedded Coder，配套 `SwerveControl_Data.sldd` 共享字典；含 `Twist_Planner` 世界系共享摩擦圆 `AccelerationLimit = 2.1 m/s²`、底层保护斜坡 `2000 rad/s²`、限速轨迹角选支、原始电机坐标 `±11.0 rad` 软限位） |
| **主机单元测试** | **9 / 9 通过**（CTest，MinGW GCC + Ninja，离线独立于外部 Simulink 目录） |
| **本地外部目录（本机参考）** | MATLAB：`E:/MATLAB R2024b`；主模型：`E:/JNU_SSR/USB2CAN/examples/Modular/SwerveControl.slx`（+ `SwerveControl_Data.sldd`）；Simulink 代码生成：`E:/JNU_SSR/SimulinkEmbeddedCoder/SwerveControl_ert_rtw`（仅写在本地 `CMakeUserPresets.json`） |

### 里程碑演进记录（Changelog）

| 阶段 / 版本 | 日期 | 核心成果 | 实车状态 |
| :--- | :--- | :--- | :--- |
| **Stage 1** (`ca93102`) | 2026-12 | 搭建 2027 舵轮底盘基线：iBUS 遥控 + 安全状态机 + 旧模型 `SwerveControlCodeGen_steer_corrected` + BMI088 6 轴 VQF + USART10 XCP 非阻塞传输层底座 + 8 项主机单测。 | 已验证 |
| **Stage 2** (`v0.2.0-stage2-xcp`) | 2026-12 | ① 切换为 `SwerveControl` v1.20（接入 `yaw` 与去零偏 `gyro_z`，原生 `ready` 归零门控）；② 打通 XCP External Mode（`xcp_chassis_bridge` + 无锁 `xcp::EventGate` + 500 Hz 2 分频 + 后台断线自动恢复 + 双模式 `xcp_off_stubs`）；③ 实现 CMake 配置期自动同步 Simulink 源码与 `.mk` XCP 宏；④ 将 XCP 内存池和 UART10 队列迁入 `RAM_D1`（DTCM 占用从 99.1% 降至 70.2%）；⑤ 主机单测扩至 9 项。 | **已上车实测，效果良好并归档** |
| **Stage 2.5** (`feat/modular-swerve-model` → `main`) | 2026-12 | 接入规范化 `SwerveControl` **v1.26**（`2_Swerve_Kinematics` 封装为三页 Mask 参数面板 + 内嵌 MATLAB Function，零外部 `.m` 依赖；总线迁入 `SwerveControl_Data.sldd`；速度斜坡改为统一 `800 rad/s²`；14 个 Mask 参数进入 `SwerveControl_P`）。手写固件与测试零改动，关键编译与主机 9/9 单测通过。 | **已上车实测可用并合入 `main`** |
| **Stage 2.6** (`feat/steering-angle-selection` → `main`) | 2026-12 | 升级至 `SwerveControl` **v1.27**：① 转向选支参考由实测角改为限速轨迹角（`offset - position`），实测角继续用于驱动余弦补偿；② 原始电机坐标软件限位由 `±2π` 放宽至 `±11.0 rad`（直接计入零偏、距 `±12.5 rad` 留 `1.5 rad` 余量），候选分支扩至 11 个；③ 补齐模型 `TLCOptions = '-aExtModeXCPClassicInterface=0'` 并解除旧预览字典引用。定向仿真、关键固件构建与主机 9/9 单测通过。 | **已上车实测改善并合入 `main`** |
| **Stage 2.7** (`feat/friction-circle-shaper` → `main`) | 2026-12 | 升级至 `SwerveControl` **v1.33**：① 在航向控制后、运动学前新增独立 Mask 子系统 `Twist_Planner`（单 MATLAB Function + `persistent` 世界系速度状态，四轮最大加速度同比例缩比，实车定稿 `AccelerationLimit = 2.1 m/s²` 进入 `SwerveControl_P.Twist_Planner_AccelerationLimit`）；② 航向纠偏后增加轮速可行域检查，打通 `ready` 归零清零/同步锁 `yaw` 与松旋转杆稳定判停（替代旧 600 ms 提前超时）；③ 几何/轮径/减速比/轮速上限抽入 `.sldd` 共享参数对象，底层保护斜坡调宽至 `2000 rad/s²`。定向仿真、关键固件构建与主机 9/9 单测通过。 | **已上车实测验证通过并合入 `main`** |
| **Stage 3**（规划中） | TBD | 航向保持/闭环精细调参、上位机导航指令接入（MAVLink / 串口通信）、底盘与上层机构联动等。 | 待启动 |

---

## 2. 硬件平台与外设 / 中断 / 总线映射

### 2.1 外设分配表

| 外设 / 总线 | 用途 | 关键配置 / ID 映射 | 代码入口 |
| :--- | :--- | :--- | :--- |
| **`FDCAN2`** | 舵轮底盘 8 颗电机 | 驱动轮 M3508/C620：`0x201`~`0x204`（`0x200` 电流帧 1 kHz 下发）；转向达妙 MIT：`0x005`~`0x008`（每 5 ms 轮询下发 1 颗） | `User_File/4_Task/ChassisTask/ibus_chassis_task.cpp` |
| **`UART7`** | iBUS 遥控接收 | DMA `ReceiveToIdle`，提供原子快照 `IBus_GetSnapshot()` | `User_File/2_Device/Remote/IBus/ibus_uart.cpp` |
| **`SPI2` + `EXTI15_10`** | BMI088 加速度计 & 陀螺仪 | DRDY 触发链式 DMA；初始化前临时提至 NVIC 优先级 4 轮询完成，随后恢复优先级 5 | `User_File/2_Device/BSP/BMI088/bsp_bmi088.cpp` |
| **`USART10`** | Simulink XCP External Mode | 921600 8N1，RX/TX 双 DMA（`DMA2_Stream1` / `DMA2_Stream2`），NVIC 优先级 7，外部所有权独占模式 | `User_File/4_Task/ExternalMode/xcp_rtiostream_uart10.cpp` |
| **`TIM5`** | 高精度系统时间戳 | 3600 s 周期溢出回调 `SYS_Timestamp` | `User_File/1_Middleware/System/Timestamp/` |
| **`TIM6`** | 1 s 周期回调 | `Task1s_Callback()` | `User_File/4_Task/tsk_config_and_callback/` |
| **`TIM7`** | 1 ms 周期调度 | 依次调用 BMI088 看门狗、`Chassis_Task_1ms_Notify()`、IWDG 喂狗 | `User_File/4_Task/tsk_config_and_callback/` |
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
│   ├── 3_Module/Chassis/
│   │   ├── ibus_chassis_control.{h,cpp}# 遥控解码、125 组合速度上限、HAL 无关安全状态机
│   │   ├── swerve_runtime.{h,cpp}      # SwerveController 封装、有限性检查、未 ready 驱动电流清零
│   │   ├── swerve_codegen/             # Simulink ERT 生成快照 + sync_manifest.txt + xcp_codegen_defs.cmake
│   │   └── xcp_off_stubs/              # ENABLE_XCP=OFF 与主机单测专用极简桩头（rtw_extmode.h / sysran_types.h）
│   ├── 4_Task/
│   │   ├── ChassisTask/                # 1 kHz 底盘控制主任务（ChassisTask.h, ibus_chassis_task.cpp）
│   │   ├── ExternalMode/               # XCP 桥接、无锁事件门控、自定义平台层与 USART10 rtIOStream
│   │   ├── MAVLink/                    # MAVLink 通信任务（Uart_Task.{h,cpp}）
│   │   └── tsk_config_and_callback/    # 外设初始化与 TIM/CAN/EXTI 回调总路由
│   └── 5_Protocol/                     # iBUS 解析器与 MAVLink v2 协议头
└── Tests/Communication/                # 独立主机侧 CTest 单元测试套件（9 项）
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
- **几何与轮速上限**：轮半径 `0.05 m`，轮心坐标 `(±0.34, ±0.34) m`，单轮电机轴转速上限 `800 rad/s`（`LimitTwist` 保持线/角速度比例等比缩放）。
- **三档速度限制**：
  - 线速度幅值：`{0.6, 1.2, 2.0} m/s`；
  - 角速度幅值：`{1.0, 2.0, 3.0} rad/s`。
- **关键通道**：CH0 横移、CH1 前进、CH3 旋转、CH6 (`SWA`) 使能开关（`1000=OFF / 2000=ON`）、CH8 档位（`1000/1500/2000`）。

### 4.2 状态机与故障锁存

状态转移：`Disabled (0)` → `Acquiring (1)` → `Controlling (2: 归零中 / 3: 运行中)`。

- **安全前提**：
  - 上电先要求观测到有效 `OFF`（`SawOff = true`），且摇杆连续归中 `>= 200 ms` 才允许由 `OFF → ON` 进入 `Acquiring`；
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

### 6.2 内存分区布局（v1.33 `Release-XCP` 实测数据）

| 内存区域 | 地址与总容量 | 放置内容 | `Release-XCP` 实测占用 | 备注 |
| :--- | :--- | :--- | :--- | :--- |
| **`DTCMRAM`** | `0x20000000` (128 KB) | `.data`、`.bss`、`SwerveControl_Obj`、`SwerveControl_P` (496 B)、FreeRTOS `ucHeap` (15 KB)、`vqfTaskStack` (8 KB)、预留 `_Min_Heap_Size` (16 KB) + `_Min_Stack_Size` (32 KB) | **92,080 / 131,072 B (70.25%)** | 较 v1.27 仅 +48 B，含 48 KB 预留堆+栈，尚有 ~39 KB 纯余量 |
| **`RAM_D1`** | `0x24000000` (320 KB) | `.ram_d1_bss (NOLOAD)`：`xcpMemReservedPoolsChunk`、`xcpMemMainChunk`、`rxQueue` (4104 B)、`txQueue` (4104 B) | **23,480 / 327,680 B (7.17%)** | 与 v1.27 一致，余量 ~304 KB |
| **`RAM_D2`** | `0x30000000` (32 KB) | `.ram_d2 (NOLOAD)`：`UART*_Manage_Object`、`SPI*_Manage_Object`、`txDmaBuffer` | **17,088 / 32,768 B (52.15%)** | 外设 DMA 缓冲专用（不变） |
| **`FLASH`** | `0x08000000` (1024 KB) | 代码与常量（含 XCP 运行时与模型） | **135,896 B (12.96%)** | 较 v1.27 增加 1,064 B，充裕 |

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

### 7.2 主机侧单元测试（9 项）

```powershell
cmake -S Tests/Communication -B build/host-tests -G Ninja
cmake --build build/host-tests
ctest --test-dir build/host-tests --output-on-failure
```

当前 9 项测试：`communication_tests`、`chassis_tests`（含阶段一安全/125 组合速度/故障锁存 + 脏实例复位等价性 + v1.20 航向修正可观测性）、`xcp_byte_queue_tests`、`xcp_platform_tests`、`vqf_tests`、`bmi088_spsc_queue_tests`、`spi_chain_tests`、`xcp_uart_transport_tests`、`xcp_event_gate_tests`。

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
