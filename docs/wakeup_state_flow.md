# sm_tw 主导的跨模块状态转换流程（融合 user_state_manager + robot_comm）

> 文档目标：以 `sm_tw` 状态切换为主轴，串联 `user_state_manager` 与 `robot_comm` 的 topic/service/gRPC 流程。

## 图例与边界

- `solid` 线：当前实现中已生效路径。
- 标记 `[TODO]` / `[Mock]`：当前占位或模拟路径（逻辑入口存在，但行为未完整落地）。
- 关键超时参数：`cloud_timeout_seconds`（`SmTw` 参数，默认 `3.0s`，向上取整为 `cloud_timeout_ticks`）。

实现边界说明：
- `SmTw::entry_reason` 默认是 `EntryReason::WAKEUP`。
- `EntryReason::INTERRUPT` / `EntryReason::END` 路由在状态机中可达，但当前仓内未看到外部显式赋值入口。
- `StInteracting` 当前无出边（终点态/待扩展）。

## 状态图（Mermaid）

```mermaid
stateDiagram-v2
    [*] --> StInitializing
    StInitializing --> StStandby: EvTimer(CbTimerCountdownOnce, OrTimer) 2s

    StStandby --> SsWakeup: EvWakeByKeyword
    StStandby --> SsWakeup: EvWakeByAVFusion
    StStandby --> SsWakeup: EvWakeByGesture
    StStandby --> SsWakeup: EvWakeByGaze

    SsWakeup --> StInteracting: EvCloudReplyReceived
    SsWakeup --> StStandby: EvSessionStartFailed
    SsWakeup --> StStandby: EvTimer(CbTimerCountdownOnce, OrTimer) cloud timeout
    SsWakeup --> StStandby: EvIntentTimeout Mock

    state SsWakeup {
        [*] --> StiEntryRouter

        StiEntryRouter --> StiWakeupMatch: EntryReason WAKEUP default
        StiEntryRouter --> StiInterruptMatch: EntryReason INTERRUPT TODO external setter
        StiEntryRouter --> StiEndMatch: EntryReason END TODO external setter

        StiWakeupMatch --> [*]: EvWakeupMatchFinished
        StiWakeupMatch --> [*]: EvSessionStartFailed

        StiInterruptMatch --> StiCloudInference: EvMatchFinished Mock onEntry postEvent

        StiEndMatch --> StiCloudInference: EvIntentDetected TODO intent behavior
        StiEndMatch --> [*]: EvIntentTimeout Mock onEntry postEvent

        StiCloudInference --> [*]: EvCloudReplyReceived
        StiCloudInference --> [*]: EvTimer(CbTimerCountdownOnce, OrTimer)
    }
```

状态机落地解读（对应当前代码）：
- 主运行链：`StInitializing -> StStandby -> SsWakeup -> StInteracting`。
- `SsWakeup` 内部当前最主要分支是 `StiWakeupMatch -> StiCloudInference`。
- `StiWakeupMatch` 在 `session_control(start)` 失败时会直接回退到 `StStandby`。
- `StiCloudInference` 等待 `/audio_stream` 首包，若超时则回退 `StStandby`。

## 跨模块时序图（Mermaid）

```mermaid
sequenceDiagram
    autonumber
    participant USM as user_state_manager
    participant ST as sm_tw
    participant RC as robot_comm
    participant Cloud as VoiceAgent(gRPC)

    Note over USM: 订阅多源感知(含 audio_asr)
    USM->>ST: 发布 /user_manager/primary_user_state (robot_msg/UserState, 10Hz)

    Note over ST: StStandby + CbPassiveWakeWatcher
    ST->>ST: 解析 UserState
    ST->>ST: 满足条件后 post ev2::EvWakeBy* 
    ST->>ST: 状态切换: StStandby -> SsWakeup/StiEntryRouter -> StiWakeupMatch

    Note over ST: CbWakeupMatch onEntry
    ST->>RC: 调用 /session_control(command="start", robot_id)
    RC->>RC: SessionService.handle_session_control(start)
    RC->>RC: SessionManager.start(): 新建session_id/队列/流线程
    RC->>Cloud: 建立 StreamSession(stream AudioRequest)
    RC-->>ST: 返回 session_id

    loop 每次 UserState 更新
      USM->>ST: /user_manager/primary_user_state (recent_speech_texts)
      ST->>ST: CbWakeupMatch 计算快照+增量
      ST->>RC: 发布 /user/asr_stream (robot_msg/AsrText{session_id,text})
      RC->>RC: AudioASRSubscriber -> enqueue_text
      RC->>Cloud: 发送 AudioRequest(meta["text"]=text)
    end

    Cloud-->>RC: AudioResponse(type=AUDIO, audio_chunk)
    RC->>ST: 发布 /audio_stream (std_msgs/UInt8MultiArray)

    Note over ST: StiCloudInference + CbWaitCloudAudioFirstPacket
    ST->>ST: 收到 /audio_stream 首个非空包
    ST->>ST: post ev2::EvCloudReplyReceived
    ST->>ST: 状态切换: StiCloudInference -> StInteracting

    opt CbWakeupMatch 结束条件触发
      ST->>RC: 调用 /session_control(command="end", session_id)
      RC->>RC: SessionManager.end(): 发送 end_of_stream + sentinel
      RC->>Cloud: 关闭客户端发送流
    end

    alt startSession 失败
      RC-->>ST: success=false
      ST->>ST: post ev2::EvSessionStartFailed
      ST->>ST: 状态切换到 StStandby
    else 云端首包超时(>cloud_timeout_seconds)
      ST->>ST: EvTimer<CbTimerCountdownOnce, OrTimer>
      ST->>ST: 状态切换到 StStandby
    end
```

## 接口与类型映射（不新增接口，仅梳理）

- `robot_msg/UserState`
  - 发布：`/user_manager/primary_user_state`（`user_state_manager`）
  - 订阅：`sm_tw::ClUserStateSubscribers`
- `robot_msg/AsrText`
  - 发布：`/user/asr_stream`（`sm_tw::ClUserAsrPublisher`）
  - 订阅：`robot_comm::AudioASRSubscriber`
- `robot_msg/SessionControl`
  - 服务：`/session_control`（`robot_comm::SessionService`）
  - 客户端：`sm_tw::ClSessionService`
- `std_msgs/UInt8MultiArray`
  - 发布：`/audio_stream`（`robot_comm` 云端音频回包）
  - 订阅：`sm_tw::ClAudioStreamSub`

## 一致性检查清单（与代码对照）

- Topic 名称：`/user_manager/primary_user_state`、`/user/asr_stream`、`/audio_stream`
- Service 名称：`/session_control`
- 超时分支：`StiCloudInference` 的 `EvTimer<CbTimerCountdownOnce, OrTimer>`
- 占位分支：`StiInterruptMatch`、`StiEndMatch` 均已明确 `[TODO]/[Mock]`

## 假设与默认值

- `entry_reason` 默认 `WAKEUP`，因此当前最常进入 `StiWakeupMatch`。
- `INTERRUPT/END` 分支可达性依赖外部在进入 `SsWakeup` 前设置 `entry_reason`。
- `StInteracting` 当前无后续转移定义，本图按现状呈现。
