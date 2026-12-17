# 无头控制实施与验证

2026-12-17，分支 `feat/headless-world-control`。下文保留最初 v1.38 实施验证记录，后续实车首测和开关中间态修复见文末。本轮未执行提交、推送或硬件烧录。

## 基线与模型

- 已按交接要求丢弃 MATLAB 中未保存的半成品，并从磁盘干净加载 v1.34 模型与字典。
- 使用修改前备份模型及字典重新生成基线。6 个主要生成文件与仓库 v1.33 在排除版本、生成时间与模型校验和后完全一致，包括控制源码、参数、输入输出定义及 External Mode 类型文件。
- 当前模型保存为 v1.38。模型位于 `E:/JNU_SSR/USB2CAN/examples/Modular/SwerveControl.slx`，配套字典为同目录 `SwerveControl_Data.sldd`。二者位于固件仓库之外。
- 通过挂载的原生 MATLAB MCP 执行读取、模型编辑、仿真与 `slbuild`。结构编辑使用 `model_edit`。工具不支持的 MATLAB Function 脚本及端口信号记录配置使用官方 Stateflow / Simulink API。
- 生成标识符长度由 31 调整为 63，避免新输入名被截断，完整保留 `Chassis_Input_Bus_field_requested` 和 `Command_Frame_TranslationLeadTime`。

## 改动范围

控制链为 `遥控指令 → Command_Frame → 1_Heading_Control → Twist_Planner → 2_Swerve_Kinematics`。

输入 Bus 仅新增 boolean `field_requested`。输出 Bus、`g_chassis_debug`、实时任务、CAN 门控、`SwerveRuntime` 有限性与归零保护均未修改。SWD 使用集中定义的 `kFieldSwitchChannel = 9`，即 CH10。OFF 为 `900..1100`，ON 为 `1900..2100`，其余值沿用 `InvalidChannels` 故障锁存。

`DecodeRemote` 使用新增 `LimitCommand` 限制平动圆与角速度，保留 `LimitTwist` 的车体系四轮限幅能力。模型在坐标变换与航向修正后继续检查四轮可行域。轮速上限仍为 `800 rad/s`，底层保护斜坡仍为 `2000 rad/s²`，共享规划加速度仍为 `2.1 m/s²`。

`Command_Frame` 使用 MATLAB Function 与 persistent 状态。行驶中请求切换时沿用已激活模式，拨回原档立即取消等待。无头启动在归零完成并停稳激活前输出零指令，断使能重启重新建立参考角。切换当拍重锁航向保持目标，松旋转杆后仍锁最终车头朝向。规划器始终使用原始 IMU yaw。

Mask 的 `TranslationLeadTime` 默认 `0 s`，进入生成参数结构。仅无头平动采用 `yaw - yaw_ref + gyro_z * TranslationLeadTime`，旋转命令保持不变。内部记录信号包含 `field_active`、`field_pending`、`field_yaw_ref`、`twist_body` 和 `heading_reset`，没有增加固件调试接口。

## 停稳定稿

以下条件必须在延迟后的 `Ready_z1` 有效之后连续满足 100 个 1 ms 采样周期。任一条件失效立即清零计数，航向窗口从下一次满足条件时重新建立。

| 条件 | 阈值 |
| --- | --- |
| 遥控三轴 | 现有死区处理后全部为零 |
| 上一拍规划平动幅值 | 不超过 `0.02 m/s` |
| 上一拍规划角速度绝对值 | 不超过 `0.02 rad/s` |
| 四轮轮缘反馈绝对值 | 每轮不超过 `0.05 m/s` |
| 陀螺 z 轴绝对值 | 不超过 `0.08 rad/s` |
| 相对窗口起点的包角偏差 | 不超过 `0.02 rad` |

## 软件验证

`Tests/Model/verify_headless_model.m` 验证内嵌脚本与测试源码一致，直接运行相同状态机源码的边界用例，并通过 `Simulink.SimulationInput` 和 Dataset 对整模进行仿真。模型原有 External Mode 设置保持不变，测试临时使用 normal 模式。

| 验证内容 | 结果 |
| --- | --- |
| 各角度平动、正负 90 度、180 度、跨正负 pi、多圈 | 通过 |
| 双向行驶中请求切换，沿用原模式 | 通过 |
| 拨回原档取消等待 | 通过 |
| 规划平动、规划转动、轮速、陀螺和航向窗口独立阻断 | 通过 |
| 归零期间不累计停稳，SWD ON 启动等待归中 | 通过 |
| 停稳切换、切换当拍航向目标重锁 | 通过 |
| 断使能后参考角复位，脏实例与新实例逐拍等价 | 通过 |
| 连续多圈旋转，补偿为 `0` 与 `0.025 s` | 通过 |
| 组合平移旋转四轮目标 | 峰值 `799.99 rad/s`，全部有限且不超过 800 |
| 世界系四轮规划加速度 | 不超过 `2.1 m/s²`，测试保留单精度容差 |
| 有头模式与修改前 v1.34 基线 | 10,001 个采样点的全部输出逐拍完全一致 |
| 主机 CTest | 9/9 通过 |
| Debug、Release、Debug-XCP、Release-XCP | 全部通过 |
| Debug / Release 的 xcp_transport_compile_check | 全部通过 |

主机测试新增了 SWD 边界与非法值故障、旋转不变限幅、生成代码无头投影、启动等待和复位覆盖。保留车体系 `LimitTwist` 的原组合轮速限幅回归。

MATLAB 验证结果保存在本机 `build/model-tests/headless_validation.mat`。测试依赖已加载的外部模型，基线备份位于本机 `E:/JNU_SSR/USB2CAN/diagnostics/headless_review/`，不影响主机 CTest 的离线运行。

## 构建与内存

下表来自链接器，数值包含链接脚本预留堆栈。

| 构建 | DTCMRAM | RAM_D1 | RAM_D2 | FLASH |
| --- | --- | --- | --- | --- |
| Debug | 91,504 B | 0 B | 16,816 B | 193,848 B |
| Release | 91,560 B | 0 B | 16,816 B | 116,232 B |
| Debug-XCP | 92,112 B | 28,056 B | 17,088 B | 232,088 B |
| Release-XCP | 92,144 B | 28,056 B | 17,088 B | 136,888 B |

`Release-XCP` 的 DTCM 使用率为 70.30%，D1 为 8.56%，D2 为 52.15%，Flash 为 13.05%。与 v1.33 归档数据比较，DTCM 增加 64 B，D1 增加 4,576 B，D2 不变，Flash 增加 992 B。D1 增量来自新增内部观测信号导致的 XCP 自动生成池扩容。

ELF 审计确认 `.ram_d1_bss` 为 `NOBITS`，地址 `0x24000000`，大小 `0x6d98`。主要符号如下。

| 符号 | 地址 | 大小 |
| --- | --- | --- |
| `SwerveControl_Obj` | `0x2000a1b0` | 776 B |
| `SwerveController::SwerveControl_P` | `0x20000028` | 504 B |
| `txQueue` | `0x24000000` | 4,104 B |
| `rxQueue` | `0x24001008` | 4,104 B |
| `xcpMemReservedPoolsChunk` | `0x24002010` | 18,197 B |
| `xcpMemMainChunk` | `0x24006728` | 1,643 B |
| `txDmaBuffer` | `0x300041c0` | 256 B |
| `UART10_Manage_Object` | `0x300018c0` | 1,048 B |
| `SPI2_Manage_Object` | `0x30001080` | 1,056 B |

`ucHeap` 和 `vqfTaskStack` 继续位于 DTCM。UART / SPI DMA 管理对象继续位于 D2。反汇编确认普通 BSS 清零之后执行 `FillD1Zerobss`，之后才调用 `__libc_init_array`。链接脚本与启动汇编均未修改。

四套构建维持双模式 XCP 头文件隔离，生成宏保留 `ON_TARGET_WAIT_FOR_START=0`。

## 保留事项

- 尚未实车验证 SWD 实际通道与正反档位、地面噪声下停稳门槛和无头操纵感受。当前通道与阈值按已确认方案实施。
- 六轴姿态提供相对世界前方，无法消除无外部航向基准时的长时间漂移。轮速停稳判据无法识别抱死滑移。
- MATLAB 仍报告原有 single 参数精度警告。固件全量构建仍有原有有符号比较、严格别名、未使用变量、枚举和可能未初始化告警，本次未扩展修改这些模块。
- `git diff --check` 仅发现生成头文件的两处行尾空格。保留 Embedded Coder 原始输出，没有手工编辑生成代码。
- `CMakeUserPresets.json` 仍为本机忽略文件，没有加入版本管理。

## 实车首测与开关中间态修复

2026-12-17，用户反馈无头模式整体效果良好，实车确认 `SWD = CH10`。同时确认 SWA 与 SWD 在拨杆中途或停在中间时会输出 1500。上文最初只接受两个端点的解码规则已由本节取代，归档基线仍为 Stage 2.7。

### 定稿行为

- SWA、SWD 均只接受三个闭区间 `900..1100`、`1400..1600`、`1900..2100`。其他间隙和越界值仍触发 `InvalidChannels`，消费重新使能许可。
- SWA 中间态是合法禁用态。立即退出握手或运行，停止原因使用原有 `SwitchOff`。中间态不能授予 `SawOff`，也不能清除故障。已有 OFF 许可在正常 `OFF → 中间态 → ON` 路径中保留，原有 200 ms 连续归中要求不变。运行中退至中间态后，必须经过真实 OFF 才能再次使能。
- SWD 中间态保持最近完整有效遥控帧的端点请求，控制器新建时默认有头。保持请求意味着停稳后仍可完成原请求的切换，只有拨回原端点才取消等待。禁用及故障保留遥控端点记忆，模型内部模式和参考角仍随断使能复位。无效或离线遥控帧不能污染端点记忆。

### 修改与验证

仅修改 `ibus_chassis_control.h/.cpp`、`Tests/Communication/chassis_tests.cpp` 及交接文档。模型、字典、生成代码、任务下发、输出总线、调试接口、链接脚本及启动汇编未改动。

新增测试穷举 SWA/SWD 全部 16 位取值，覆盖各容差边界及空档间隙。状态机回归覆盖中间态上电、使能许可、握手/运行中断、归中计时、故障锁存、SWD 双向保持、长时间停留、非法帧与离线帧污染防护及禁用后重新使能。经过中间态的两种初始模式分别接入生成控制器，与端点请求参考实例逐拍比较全部输出，覆盖运动中等待、拨回取消和停稳切换窗口。

主机 CTest 9/9，Debug、Release、Debug-XCP、Release-XCP 及 Debug/Release 的 `xcp_transport_compile_check` 全部通过。手写修改通过 `git diff --check`，本轮解码和测试代码未产生编译告警。全工作区检查仍有 v1.39 生成头文件的一处既有行尾空格，保持生成输出不变。固件构建仍报告原有 Basic、PID、Motor_DM、WS2812 模块告警，未扩展修改。

本轮开始时仓库已经使用 v1.39 生成快照，生成时间为 `2026-12-17 11:39:56`。源模型、字典及整个生成目录的 SHA-256 在修复前后相同，本轮未使用 MATLAB 编辑或重新生成。以下内存数据对应该已有快照与固件修复，不能把相对上文 v1.38 的内存变化全归于开关解码。

| 构建 | DTCMRAM | RAM_D1 | RAM_D2 | FLASH |
| --- | --- | --- | --- | --- |
| Debug | 91,488 B | 0 B | 16,816 B | 193,864 B |
| Release | 91,544 B | 0 B | 16,816 B | 116,424 B |
| Debug-XCP | 92,096 B | 25,072 B | 17,088 B | 232,104 B |
| Release-XCP | 92,128 B | 25,072 B | 17,088 B | 137,080 B |

`Release-XCP` ELF 确认 `.ram_d1_bss` 为 `NOBITS`，地址 `0x24000000`、大小 `0x61f0`。控制对象及参数仍在 DTCM，UART10 队列和 XCP 池仍在 D1，DMA 缓冲和 UART/SPI 管理对象仍在 D2。普通 BSS、D1 清零、`__libc_init_array` 顺序不变。四套构建的 XCP 开关正确，`ON_TARGET_WAIT_FOR_START=0` 保持。

本轮没有重新执行 MATLAB 仿真或硬件测试。修复版尚待实车复测，未提交或推送。
