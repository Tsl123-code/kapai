# 架构目录补充说明

为兼顾 Cocos2d-x 引擎入口与业务分层，目录分为两层语义：

- 引擎入口层（框架必需）
  - `Classes/AppDelegate.*`：应用启动与分辨率初始化。
  - `Classes/bootstrap/GameScene.*`：场景装配层，仅负责把 View/Controller 组装起来。

- 业务分层（MVC + Manager + Service）
  - `Classes/configs`
  - `Classes/models`
  - `Classes/views`
  - `Classes/controllers`
  - `Classes/managers`
  - `Classes/services`
  - `Classes/utils`

约束：
- 业务逻辑不放在 `AppDelegate` 和 `bootstrap`。
- `bootstrap` 只做依赖装配和场景生命周期托管。
