# `StInteracting` 打断逻辑 v1

> 文档目标：说明当前已经落地的 `StInteracting` 本地打断 watcher，包括触发条件、状态流转和当前边界。
>
> 说明：本文以当前代码实现为准；若与更早的流程图文档冲突，以本文描述的 interrupt v1 为准。

## 适用范围

- 只在 `sm_tw::StInteracting` 状态内生效。
- 只依赖 `/user_manager/primary_user_state`。
- 当前是本地 interrupt v1，不接云端，不做同 session request 中断。

## 输入源

- 订阅 client：`ClUserStateSubscribers`
- 话题：`/user_manager/primary_user_state`
- 消息类型：`robot_msg/msg/UserState`

watcher 实现名称：

- `CbInteractionInterruptWatcher`

## v1 触发规则

触发必须同时满足以下条件：

- 存在“新增 ASR 文本 delta”
- `msg.is_in_fov == true`
- `msg.is_lip_moving == true`
- `msg.gaze_sustained_frame >= 10`

当前**不**使用以下条件：

- `msg.is_speaking`

原因：

- `user_state_manager` 当前没有稳定维护 `is_speaking` 的上游路径，因此本轮实现不把它作为硬条件。

## “新增 ASR 文本 delta” 的判定方式

`recent_speech_texts` 是滑窗，不能直接用“整窗非空”作为触发条件，否则旧文本会反复触发 interrupt。

当前实现采用两步法：

1. 进入 `StInteracting` 后，watcher 收到的**第一帧** `UserState` 只用于记录基线窗口，不触发打断。
2. 后续每次 `UserState` 到来时，使用与 `CbWakeupMatch` 同样的 overlap/delta 算法，对比“上一帧窗口”和“当前窗口”，只提取真正新增的 ASR 文本数量。

行为约束：

- 如果没有新增文本，即使视觉条件满足，也不触发 interrupt。
- 如果只是旧文本在滑窗里重复出现，也不触发 interrupt。
- 每次进入 `StInteracting` 最多触发一次；首次触发后会锁存，直到离开该状态。

## 状态流转

```mermaid
stateDiagram-v2
    [*] --> StInteracting

    StInteracting --> SsWakeup: EvInteractionInterruptRequested\nentry_reason = INTERRUPT
    StInteracting --> SsWakeup: EvInteractionFinished

    state SsWakeup {
        [*] --> StiEntryRouter
        StiEntryRouter --> StiInterruptMatch: EntryReason INTERRUPT
        StiInterruptMatch --> StStandby: EvTimer(CbTimerCountdownOnce, OrTimer) 2s
    }
```

打断路径的语义：

- `CbInteractionInterruptWatcher` 检测到插话意图后，发射 `EvInteractionInterruptRequested`
- 同时把 `SmTw.entry_reason` 设为 `INTERRUPT`
- `StInteracting` 跳转到 `SsWakeup`
- `StiEntryRouter` 读取 `entry_reason == INTERRUPT`，路由到 `StiInterruptMatch`
- `StiInterruptMatch` 本地冷却 2 秒
- 冷却结束后切回 `StStandby`

## 当前实现边界

- 不向云端发送 interrupt 反馈。
- 不改 `robot_comm` 的 session/request 语义。
- 不走 `StiCloudInference`。
- 不主动调用 `/stop_audio_playback`。
- `OrRobotComm` 中已经预留了 `/stop_audio_playback` publisher client，但当前逻辑不使用它。

这意味着：

- interrupt 发生后，状态机会离开 `StInteracting`
- 但当前播放中的音频不会被本地强停，仍按现有音频链路自然播完

## 时序摘要

```mermaid
sequenceDiagram
    autonumber
    participant USM as user_state_manager
    participant W as CbInteractionInterruptWatcher
    participant ST as StInteracting / SmTw
    participant SR as SsWakeup::StiEntryRouter
    participant IM as StiInterruptMatch

    USM->>W: /user_manager/primary_user_state
    W->>W: 首帧仅记录基线窗口

    loop 后续 UserState
      USM->>W: /user_manager/primary_user_state
      W->>W: 计算 recent_speech_texts delta
      W->>W: 检查 in_fov + lip + gaze>=10
    end

    W->>ST: post EvInteractionInterruptRequested
    W->>ST: entry_reason = INTERRUPT
    ST->>SR: 进入 SsWakeup
    SR->>IM: 路由到 StiInterruptMatch
    IM->>IM: 本地冷却 2s
    IM->>ST: 转到 StStandby
```

## 手工验证建议

- 在 `StInteracting` 中持续发布满足视觉条件、但 `recent_speech_texts` 不新增的 `UserState`，不应触发 interrupt。
- 在 `StInteracting` 中让 `recent_speech_texts` 出现新增文本，同时满足 `is_in_fov=true`、`is_lip_moving=true`、`gaze_sustained_frame>=10`，应只触发一次 interrupt。
- interrupt 触发后，日志中应看到：
  - watcher 发射 `EvInteractionInterruptRequested`
  - `StiInterruptMatch` 进入 2 秒 cooldown
  - 2 秒后回到 `StStandby`

## 相关代码位置

- `src/sm_tw/src/sm_tw/client_behaviors/st_interacting/cb_interaction_interrupt_watcher.cpp`
- `src/sm_tw/src/sm_tw/states/st_Interacting.cpp`
- `src/sm_tw/src/sm_tw/states/ss_wakeup_inner_states/sti_interrupt_match.cpp`
- `src/sm_tw/include/sm_tw/events/derived_events.hpp`
