# AGENTS.md — JNUSSR 2027 Swerve Chassis (DM02 / STM32H723)

本文件面向所有进入本仓库的 AI Agent（Codex / Gemini / Claude / Antigravity 等），用于在新会话启动时**零背景损失地建立项目共识、安全边界与协作规范**。

> **详细架构、接口契约、内存映射、构建矩阵与演进日志**：请紧接着阅读 [`docs/PROJECT_CONTEXT.md`](docs/PROJECT_CONTEXT.md)。

---

## 1. 项目身份与当前基线

- **项目**：暨南大学 SSR 战队 ROBOCON 2027 舵轮底盘（DM02 开发板，STM32H723，1 MB Flash / 560 KB RAM）。
- **工具链**：STM32CubeMX + CMake (>= 3.22) + Ninja + `arm-none-eabi-gcc/g++` + FreeRTOS + 主机 CTest（MinGW/Clang）。
- **当前已实车验收基线**：**`V3.1`（基于 `V2_Final` 演进）已实车跑通**
  - 4 舵轮底盘 1 kHz 闭环控制（M3508/C620 + 达妙 MIT 转向电机，FDCAN2）+ iBUS 遥控（UART7）+ 板载无源蜂鸣器声音反馈（TIM12 CH2，归零就绪 `C6-E6-G6-C7` 上升琶音 + 非正常故障 `E7` 5 秒周期告警）；
  - 板载 BMI088 + 6 轴 VQF 姿态解算（SPI2 链式 DMA + EXTI15_10）+ HAL 无关统一 IMU 抽象层（`User_File/3_Module/Imu/`，预留外参供后续 Epson M-G365PDF1 无缝接入）；
  - 1 kHz 舵轮轮式+IMU 融合局部里程计（`User_File/3_Module/Odometry/`，复用模型参数、IMU 主导航向、3/4 轮一致性抗打滑、10 ms 精确面积滤波 + `sinc` 圆弧投影、`Controlling && ready` 上升沿自动归零、无锁 seqlock 快照 `g_local_odometry_snapshot` / `Chassis_ReadLocalOdometry`）；实车标定有效轮半径 `0.0549 m`（9.6 m 往返闭环误差 `1.46 cm`、零打滑）；
  - Simulink Embedded Coder `SwerveControl`（v1.39，规范化 Mask 参数面板版，独立工作区位于 `E:/JNU_SSR/2027_Swerve_Simulink/`，含 `Command_Frame` 世界系无头控制、`TranslationLeadTime = 0.02 s`、`Twist_Planner` `2.1 m/s²`、`HomeTolerance = 0.12 rad`、`SwerveWheelRadius = 0.0549 m`、`±11.0 rad` 软限位、`.sldd` 共享字典、`SWA`/`SWD` 中间态安全解码）+ XCP External Mode（`ENABLE_XCP=ON` 独占 USART10，921600 8N1，500 Hz；`ENABLE_XCP=OFF` 下由 `UartTask` 100 Hz 发送 15 通道 VOFA+ JustFloat 调试遥测）；
  - CMake 配置期自动同步 Simulink 生成代码与 `SwerveControl.mk` XCP 宏；
  - XCP 大块内存池与 UART10 软队列已迁入 `RAM_D1`（320 KB），`DTCMRAM` 占用 ~71.2%，主机 CTest 12/12 全通过。

---

## 2. 协作与 Git 规范（必须遵守）

1. **分工流程（当涉及新功能或重要代码修改时）**：
   - 主 Agent 负责与用户讨论技术方案、对齐实时约束/硬件安全边界与 Simulink 接口，并持续维护上下文文档；
   - 具体代码与算法实现交由**独立持久对话**中的 **Codex (`gpt-6.3-astra`, `high`)** 自主敲定实现方法并落地（主 Agent 只给清晰的目标、边界与精简验收标准，不替其规定代码细节，优先保持持久协作而非一次性子任务）；
   - 编码完成后由主 Agent 复核关键改动、编译/单测/内存结果，同步更新文档并向用户汇报。
2. **Git 安全红线**：
   - 未经用户明确要求，**不要自动 `git push`** 或强推；
   - 切勿提交本机路径文件 `CMakeUserPresets.json`（已通过 `.git/info/exclude` 忽略）；
   - 新功能在独立功能分支（如 `feat/...`）开发，实车验证后再整理提交并合入 `main`。
3. **文档持续维护义务**：
   - 每次完成里程碑、变更 Simulink Bus 接口、改动外设/任务优先级或调整链接脚本内存布局后，**必须同步更新** [`docs/PROJECT_CONTEXT.md`](docs/PROJECT_CONTEXT.md)（按其文末《文档维护检查清单》执行），必要时更新本文件与 `README.md`。

---

## 3. 硬件与实时安全不变量（不可破坏）

1. **`FDCAN2` 发送唯一所有权**：`ChassisTask`（1 kHz，`osPriorityHigh`）是 `0x200` 驱动电流帧的唯一发送者，即使在 `Disabled` 态也持续发送零电流。
2. **达妙电机（MIT）防飞车门控**：
   - `Disabled` 态必须清零驱动电流、中止残留 CAN TX 队列，并周期性发送 `Exit`；绝不在 `Disabled` 态发送 `Enter`；
   - `Acquiring` 态在发送 `Enter` 之前，**必须先下发一帧零增益 MIT 指令**（`kp=0, kd=0, p=0, v=0`），防止电机复用上次断电/失能前的目标角；
   - `Controlling` 态每 5 ms 轮询发 1 颗达妙电机（`phase 0..3` 发 1 颗，`phase 4` 不发）；
   - 任何故障都会消费 `SawOff` 许可，必须将遥控开关拨回 `OFF` 并归中 ≥ 200 ms 后才允许再次上使能。
3. **模型运行与非有限数防护**：
   - `SwerveControl_Obj` 在 `ChassisTask` 顶层具外部链接（供 XCP 寻址）；
   - `SwerveRuntime::Step()` 对全部输入（含 `yaw`、`gyro_z`）做有限性检查，未 `ready` 时独立将驱动电流强制清零；
   - 固件侧必须始终保持 **`ON_TARGET_WAIT_FOR_START=0`**，上电严禁阻塞等待 Simulink 上位机连接。
4. **XCP 实时隔离与恢复原则**：
   - 1 kHz `ChassisTask` 中调用 `XcpChassisBridge_OnStep()`（默认 2 分频 = 500 Hz），通过无锁 `xcp::EventGate` 与后台 `XcpBackground` 互斥；
   - `extmodeEvent()` 非零仅计 `extmode_event_errors`（瞬时带宽饱和丢拍），**绝不可触发 `RecoverExternalMode()`**；链路断线恢复统一由 `extmodeBackgroundRun()` 触发并等待在途事件排空后复位。
5. **双模式编译不变量**：
   - `ENABLE_XCP=OFF`（含 `Debug` / `Release` / 主机单测）使用 `User_File/3_Module/Chassis/xcp_off_stubs/`；
   - `ENABLE_XCP=ON`（`Debug-XCP` / `Release-XCP`）必须排除 `xcp_off_stubs/`，直接使用 `MATLAB_ROOT` 下的官方 XCP 头文件与源码。
6. **内存分区不变量（STM32H723，当前未开启 D-Cache）**：
   - 实时控制状态（`SwerveControl_Obj`、`SwerveControl_P`、FreeRTOS 堆/栈、BMI088/VQF）留 **`DTCMRAM`**（`0x20000000`, 128 KB）；
   - XCP 内存池（`xcpMemReservedPoolsChunk`、`xcpMemMainChunk`）与 UART10 软缓冲（`rxQueue`、`txQueue`）放 **`RAM_D1`**（`.bss.ram_d1_bss` → `.ram_d1_bss (NOLOAD)`，`0x24000000`, 320 KB），并在 `startup_stm32h723xx.s` 中于 `__libc_init_array` 之前清零；
   - 外设 DMA 缓冲（含 `txDmaBuffer`、`UART*_Manage_Object`、`SPI*_Manage_Object`）留 **`RAM_D2`**（`.ram_d2`，`0x30000000`, 32 KB）。
   - **CubeMX 重新生成警示**：运行 STM32CubeMX 后务必检查 `STM32H723XG_FLASH.ld`（`.ram_d1_bss` 必须位于 `.bss` 之前，且 `.ram_d2` 保留）与 `startup_stm32h723xx.s`（`FillD1Zerobss` 循环保留）。

---

## 4. 常用构建与验证命令（Windows PowerShell）

```powershell
# 1. 无 XCP 固件 + XCP 传输层编译检查（离线可用）
cmake --preset Debug; cmake --build --preset Debug
cmake --build --preset Debug --target xcp_transport_compile_check
cmake --preset Release; cmake --build --preset Release
cmake --build --preset Release --target xcp_transport_compile_check

# 2. 带 XCP 固件（依赖本机 CMakeUserPresets.json 中的 MATLAB_ROOT 与 SIMULINK_CODEGEN_DIR）
cmake --preset Debug-XCP; cmake --build --preset Debug-XCP
cmake --preset Release-XCP; cmake --build --preset Release-XCP

# 3. 主机侧单元测试（12/12，完全离线，编仓库快照）
cmake -S Tests/Communication -B build/host-tests -G Ninja
cmake --build build/host-tests
ctest --test-dir build/host-tests --output-on-failure
```
