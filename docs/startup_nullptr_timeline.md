# `eventsLogPub_` 启动空指针时序图

> 文档目标：只解释这次 `eventsLogPub_` 空指针导致的启动段错误，不覆盖 `CbPassiveWakeWatcher` 的业务判定链路。

## 背景

问题触发条件：

- `user_state_manager` 先启动，已经在持续发布 `/user_manager/primary_user_state`
- 此时再启动 `sm_tw_node`
- `ClUserStateSubscribers` 在状态机 `initializeROS()` 之前就已建立订阅
- 首包进入 `postEvent()` 时，`eventsLogPub_` 仍未初始化

结果：

- `postEvent()` 内部访问 `eventsLogPub_->publish(...)`
- 空 `shared_ptr` 被解引用
- 进程在启动阶段触发段错误

## 10 步时序图

```mermaid
sequenceDiagram
    autonumber
    participant U as user
    participant R as smacc2::run<SmTw>()
    participant S as ISmaccStateMachine
    participant D as SignalDetector(main thread)
    participant I as initiate_impl()(scheduler thread)
    participant M as SmTw::onInitialize()
    participant O as OrUserManager
    participant C as ClUserStateSubscribers / SmaccSubscriberClient
    participant P as user_state_manager

    U->>R: ros2 run sm_tw sm_tw_node
    R->>S: 构造 ISmaccStateMachine()
    S->>D: signalDetector_->initialize(this)
    R->>I: scheduler1.initiate_processor(sm)
    I->>M: 先调用 onInitialize()
    M->>O: createOrthogonal<OrUserManager>()
    O->>C: createClient + initializeClients()<br/>onInitialize() 里 create_subscription(...)
    P-->>D: /user_manager/primary_user_state 已经在发首包
    D->>C: spin_some(nh) -> messageCallback()<br/>postInitialMessageEvent()/postMessageEvent()
    C->>S: postEvent() -> eventsLogPub_->publish(event)<br/>(但 initializeROS() 还没执行，eventsLogPub_ 仍是 nullptr)

    Note over I,S: initializeROS() 在 onInitialize() 和 buildStateMachineInfo() 之后才执行
    Note over S: 空 shared_ptr 被 operator-> 解引用，触发段错误
```

## 对照代码

- `onInitialize()` 先于 `initializeROS()` 执行：
  [smacc_state_machine_base.hpp](/home/cyx/mnt/rdk_x5/tangwen_robot/src/SMACC2/smacc2/include/smacc2/smacc_state_machine_base.hpp#L70)
- `SmTw` 在 `onInitialize()` 中创建 `OrUserManager`：
  [sm_tw.hpp](/home/cyx/mnt/rdk_x5/tangwen_robot/src/sm_tw/include/sm_tw/sm_tw.hpp#L73)
- `OrUserManager` 创建 `ClUserStateSubscribers`：
  [or_user_manager.hpp](/home/cyx/mnt/rdk_x5/tangwen_robot/src/sm_tw/include/sm_tw/orthogonals/or_user_manager.hpp#L19)
- subscriber client 在 `onInitialize()` 里建立订阅，并在首包到来时调用 `postInitialMessageEvent()` / `postMessageEvent()`：
  [smacc_subscriber_client.hpp](/home/cyx/mnt/rdk_x5/tangwen_robot/src/SMACC2/smacc2/include/smacc2/client_bases/smacc_subscriber_client.hpp#L98)
- `eventsLogPub_` 在 `initializeROS()` 中才创建：
  [smacc_state_machine.cpp](/home/cyx/mnt/rdk_x5/tangwen_robot/src/SMACC2/smacc2/src/smacc2/smacc_state_machine.cpp#L164)
- `postEvent()` 会访问 `eventsLogPub_`：
  [smacc_state_machine_impl.hpp](/home/cyx/mnt/rdk_x5/tangwen_robot/src/SMACC2/smacc2/include/smacc2/impl/smacc_state_machine_impl.hpp#L178)

## 检查清单

- 对照 [smacc_state_machine_base.hpp](/home/cyx/mnt/rdk_x5/tangwen_robot/src/SMACC2/smacc2/include/smacc2/smacc_state_machine_base.hpp#L70) 确认 `onInitialize()` 先于 `initializeROS()`
- 对照 [smacc_subscriber_client.hpp](/home/cyx/mnt/rdk_x5/tangwen_robot/src/SMACC2/smacc2/include/smacc2/client_bases/smacc_subscriber_client.hpp#L98) 确认订阅在 client `onInitialize()` 中已建立
- 对照 [smacc_state_machine_impl.hpp](/home/cyx/mnt/rdk_x5/tangwen_robot/src/SMACC2/smacc2/include/smacc2/impl/smacc_state_machine_impl.hpp#L178) 确认 `postEvent()` 会访问 `eventsLogPub_`

## 假设

- 外部发布端 `user_state_manager` 已先启动，且首包能在初始化窗口内到达
- 触发点限定为 `/user_manager/primary_user_state` 这条订阅链
- 本文不讨论其他 subscriber client 是否可能触发同类时序问题
