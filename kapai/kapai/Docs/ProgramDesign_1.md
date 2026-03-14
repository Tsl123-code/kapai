# 程序设计文档（MVC + 可扩展回退）

## 1. 文档目的
本项目基于 Cocos2d-x 3.17，实现纸牌点击匹配、覆盖翻牌、备用牌替换与回退功能。
本文档说明当前代码结构与扩展方式，重点覆盖：
- 如何新增一个卡牌
- 如何新增一个“新类型回退功能”

## 2. 目录与职责
- `Classes/AppDelegate.*`
  - 引擎入口，负责窗口、分辨率、场景启动。
- `Classes/bootstrap/GameScene.*`
  - 装配层，负责组装 `GameView + GameController`。
- `Classes/configs`
  - 静态配置结构与加载逻辑。
- `Classes/models`
  - 运行时动态数据模型（支持序列化/反序列化）。
- `Classes/views`
  - 纯展示与输入捕获，不放业务规则。
- `Classes/controllers`
  - 业务流程与规则判定，连接 model/view。
- `Classes/managers`
  - 管理型能力（如 UndoManager），作为 controller 成员使用。
- `Classes/services`
  - 无状态通用业务服务（规则、模型生成）。
- `Classes/utils`
  - 通用工具。

## 3. 关键对象说明
- `GameModel`
  - 持有全部 `CardModel` 与 `topCardId`。
- `CardModel`
  - 卡牌点数/花色/区域/位置/翻开状态等。
- `UndoRecord`
  - 一次可回退动作的最小必要信息。
- `UndoManager`
  - 栈式维护历史动作。
- `GameController`
  - 处理点击、匹配、抽牌、回退、翻牌状态刷新。

## 4. 交互流程（当前实现）
1. `CardView` 捕获点击。
2. `GameView` 通过回调把 `cardId` 传给 `GameController::onCardClicked`。
3. `GameController` 执行规则判断：
   - 主牌区：仅翻开牌可匹配（点数差 1）。
   - 备用牌区：仅在“无可匹配主牌”时允许抽牌，且仅可点堆顶牌。
4. 规则通过后：
   - 先记录 `UndoRecord`
   - 更新 `GameModel`
   - 调用 `GameView::moveCardTo` 动画
   - 动画结束后刷新布局与翻牌状态
5. 点击 `UNDO` 时反向应用记录，恢复模型并播放反向动画。

## 5. 如何新增一个卡牌
### 5.1 仅新增关卡里的一张卡
1. 打开配置文件：`Resources/configs/level_default.json`
2. 在 `Playfield` 或 `Stack` 追加一个对象：
   - `CardFace`：1~13（A~K）
   - `CardSuit`：0~3（梅方红黑）
   - `Position`：`x/y`
3. 运行时由 `LevelConfigLoader` 自动解析并生成 `CardModel`。

### 5.2 新增新点数/新花色（扩展枚举）
1. 在 `models/CardTypes.h` 新增枚举值。
2. 在 `views/CardView.cpp` 补充资源映射：
   - `_getFaceToken`
   - `_getSuitToken`
3. 在资源目录放入对应图片。
4. 如涉及规则变化，在 `services/CardRuleService` 扩展匹配逻辑。

## 6. 如何新增一个“新类型回退功能”
当前回退记录 `UndoRecord` 能覆盖“卡牌替换顶部牌”动作。
若要新增动作类型（例如：自动发牌、批量翻牌、道具效果回退），建议按以下步骤：

### 6.1 扩展回退数据结构
1. 在 `models/UndoModel.h` 新增：
   - `enum UndoActionType`（例如 `UAT_REPLACE_TOP`, `UAT_AUTO_DEAL`, `UAT_FLIP_BATCH`）
2. 在 `UndoRecord` 增加 `actionType` 字段。
3. 为新动作补充必要字段（如批量 cardId 列表、翻牌前状态快照等）。

### 6.2 写入记录（正向动作）
1. 在对应控制器动作入口先构造 `UndoRecord`。
2. `UndoManager::push(record)` 后再改 `GameModel`。
3. 最后触发 view 动画。

### 6.3 执行回退（反向动作）
1. 在 `GameController::onUndoClicked` 按 `actionType` 分发到不同私有函数：
   - `_undoReplaceTop(...)`
   - `_undoAutoDeal(...)`
   - `_undoFlipBatch(...)`
2. 每个回退函数只处理一种动作，保持短小、可单测。
3. 回退后统一刷新：
   - 备用牌布局
   - 主牌翻开状态
   - 视图同步

### 6.4 推荐约束
- 任何可改变模型状态的动作都必须先写 UndoRecord。
- 回退逻辑不直接依赖具体 view 节点，只依赖 model 数据。
- 回退分支函数尽量 < 50 行，避免再次膨胀。

## 7. 可维护性建议
- 将“覆盖关系计算”逐步抽到 service（例如 `PlayfieldCoverageService`），减轻 controller 复杂度。
- 关卡配置增加 `levelId` 与多文件支持（`level_001.json`、`level_002.json`）。
- 后续如果有存档，直接复用 `GameModel/CardModel` 的序列化接口。

## 8. 结论
当前结构已具备可持续扩展能力：
- 新增卡牌主要是配置工作，成本低。
- 新增回退类型可以通过 `UndoRecord + actionType + 分发函数` 平滑扩展，不破坏已有流程。
