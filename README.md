# SM_TW - tw_mvp 机器人核心状态机

> **⚠️ 注意 / WARNING**
>
> 本项目目前处于 **开发中 (Under Development)** 阶段，具体实现细节和接口可能会频繁变动。
> This project is currently **Under Development**. Implementation details and interfaces are subject to frequent changes.

## 简介

`sm_tw` 是基于 SMACC2 框架开发的事件驱动状态机，旨在协调 tw_mvp 机器人的核心业务流程。它通过 ROS2 Lifecycle 协议管理外部的视觉和语音节点，实现低功耗待机、语音唤醒及人机交互等功能的有序调度。

详细状态流转与跨模块时序图请见：
- [docs/wakeup_state_flow.md](docs/wakeup_state_flow.md)
- [docs/interaction_interrupt_v1.md](docs/interaction_interrupt_v1.md)
- [docs/startup_nullptr_timeline.md](docs/startup_nullptr_timeline.md)

## 核心架构大纲

本状态机采用了分层设计与正交组件（Orthogonals）机制，确保业务逻辑与底层控制解耦。

### 核心状态流转

主要业务流程包含以下三个核心状态：

1.  **StStandby (待机状态)**
    *   系统处于低功耗监听模式。
    *   视觉节点关闭，语音节点仅监听唤醒词。
    *   等待外部唤醒信号。

2.  **StWakingUp (唤醒状态)**
    *   收到唤醒信号后进入此状态。
    *   激活所有传感器进行校验（判断是真唤醒还是误触发）。
    *   包含超时机制，若判定失败则退回待机。

3.  **StInteracting (交互状态)**
    *   确认为有效唤醒后进入此状态。
    *   全功能运行，进行完整的人机交互。
    *   交互结束后自动返回唤醒或待机状态。

### 架构图示

```
┌─────────────────────────────────────────────────────────────┐
│                        SmTw (状态机)                         │
├─────────────────────────────────────────────────────────────┤
│                      业务状态层 (States)                      │
│  ┌───────────┐    ┌───────────┐    ┌───────────┐            │
│  │ StStandby │───▶│StWakingUp │───▶│StInteract │            │
│  │  (待机)   │    │  (唤醒)   │    │  (交互)   │              │
│  └───────────┘    └───────────┘    └───────────┘            │
├─────────────────────────────────────────────────────────────┤
│                     正交组件层 (Orthogonals)                  │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐          │
│  │   OrTimer   │  │  OrVision   │  │  OrVoice    │          │
│  │  (定时器)    │  │ (视觉控制)  │  │ (语音控制)   │            │
│  └─────────────┘  └─────────────┘  └─────────────┘          │
└─────────────────────────────────────────────────────────────┘
```

## 依赖框架

*   **ROS 2 Humble**
*   **SMACC2**: 核心状态机库 (State Machine As A Code Component 2)

---
*更多详细文档将在开发稳定后补充。*
