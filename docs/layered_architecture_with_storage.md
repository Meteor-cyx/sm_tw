# sm_tw 架构分层图（含 robot_storage / user_state_manager / robot_comm）

> 目标：把当前以 `sm_tw` 为核心的运行链，与 `robot_storage` 的目标职责放进同一张分层图里。

## 图例

- `solid`：当前代码或现有文档已经能直接证明的链路。
- `dashed`：基于模块职责推导出的目标接入关系，当前未真正接通。

## 分层图（Mermaid）

```mermaid
flowchart TB
    classDef core fill:#eef6ff,stroke:#2563eb,color:#111;
    classDef runtime fill:#eefbf3,stroke:#2f855a,color:#111;
    classDef infra fill:#fff7e6,stroke:#b7791f,stroke-dasharray:5 5,color:#222;
    classDef ext fill:#f7fafc,stroke:#4a5568,color:#111;

    subgraph L1["编排层"]
        ST["sm_tw<br/>SMACC2 状态机核心<br/>States + Orthogonals"]:::core
    end

    subgraph L2["在线运行服务层"]
        USM["user_state_manager<br/>聚合多模态感知并维护 UserState"]:::runtime
        RC["robot_comm<br/>会话控制 / 云端流桥接"]:::runtime
        SENSORS["视觉 / 音频 / 感知节点"]:::runtime
    end

    subgraph L3["持久化基础设施层"]
        RS["robot_storage<br/>本地持久化与配置真源<br/>target role / documented only"]:::infra
    end

    subgraph L4["外部系统"]
        CLOUD["VoiceAgent / Cloud"]:::ext
    end

    SENSORS -->|"感知数据 / 识别结果"| USM
    USM -->|"/user_manager/primary_user_state"| ST
    ST -->|"/session_control<br/>/user/asr_stream"| RC
    RC -->|"/audio_stream"| ST
    RC -->|"gRPC / session stream"| CLOUD

    USM -.->|"身份 / 角色 / 特征真源<br/>target inferred relation"| RS
    RC -.->|"device_id / 本地配置 / 持久化元数据<br/>target inferred relation"| RS
    ST -.->|"低频查询或配置读取<br/>应保持弱耦合，非主运行链"| RS
```

## 怎么读这张图

- `sm_tw` 在最上层，负责业务编排和状态切换，不直接承担“存储真源”的职责。
- `user_state_manager` 是在线用户态势层，负责汇总视觉/音频输入，形成 `UserState` 供 `sm_tw` 消费。
- `robot_comm` 是执行与会话桥接层，负责会话开启、ASR 文本转发、云端音频首包回流。
- `robot_storage` 应放在更下层，作为本地持久化和配置边界，而不是和 `sm_tw` 抢控制权。

## 关系结论

- 当前主链是：`感知节点 -> user_state_manager -> sm_tw -> robot_comm -> cloud`。
- `robot_storage` 当前不在 `sm_tw` 主运行链上，也不是 `sm_tw` 的正交组件。
- 更合理的目标关系是：`robot_storage` 为 `user_state_manager`、`robot_comm` 提供持久化真源，`sm_tw` 仅在必要时通过服务做低频读取，不直接持有数据库职责。
- 换句话说，`sm_tw` 是“决策与编排核心”，`robot_storage` 是“记忆与配置底座”。

## 当前与目标的边界

- 当前已证实：`sm_tw` 直接围绕 `user_state_manager` 与 `robot_comm` 建链。
- 当前未证实：`sm_tw`、`user_state_manager`、`robot_comm` 中任何一个已经直接调用 `robot_storage`。
- 目标上可成立，但仍待实现：把注册用户、角色、特征、设备配置等长期数据下沉到 `robot_storage`，让在线模块只维护运行时工作集。
