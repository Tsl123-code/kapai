# 纸牌点击匹配 Demo 结构说明

## 1. 已实现功能
- 点击 `DRAW` 从备用牌堆抽 1 张牌，执行 `MoveTo` 到顶部牌并替换。
- 点击桌面牌时，只有“已翻开”且与顶部牌点数差 1 才可匹配；匹配后 `MoveTo` 到顶部牌并替换。
- 主牌覆盖/翻开：被上层牌覆盖的牌显示为背面(`##`)，不可点击；上层牌消除后自动翻开。
- 支持连续回退：每次点击 `UNDO`，最近一次操作会反向 `MoveTo` 回原位，直到无记录。

## 2. 目录与职责
- `Classes/configs`
  - `models/LevelConfig.h`: 静态关卡结构。
  - `loaders/LevelConfigLoader.*`: 默认关卡加载（可替换为 JSON 文件解析）。
- `Classes/models`
  - `CardTypes.h`: 牌面、花色、逻辑区域枚举。
  - `CardModel.*`: 单卡运行时数据与序列化（包含 `isFaceUp`）。
  - `GameModel.*`: 游戏运行时数据与序列化。
  - `UndoModel.h`: 回退记录结构。
- `Classes/services`
  - `CardRuleService.*`: 无状态规则（点数差 1）。
  - `GameModelFromLevelGenerator.*`: 静态配置转运行时模型。
- `Classes/managers`
  - `UndoManager.*`: 管理回退栈。
- `Classes/views`
  - `CardView.*`: 卡牌渲染与点击上抛（面朝下样式）。
  - `GameView.*`: 区域布局、动画接口、`DRAW/UNDO` 按钮。
- `Classes/controllers`
  - `GameController.*`: 业务入口，维护覆盖关系图、翻开状态与回退。
- `Classes/scenes`
  - `GameScene.*`: 场景装配入口。

## 3. 关键交互流
1. `CardView` 捕获点击并回调 `GameView`。
2. `GameView` 把点击事件转给 `GameController`。
3. `GameController` 先做规则判断，再：
- 写入 `UndoRecord`
- 更新 `GameModel`
- 调用 `GameView::moveCardTo` 做动画
- 动画结束后 `syncCard` 刷新显示

## 4. 如何新增一张卡牌
1. 在 `LevelConfigLoader` 的 `playfield` 或 `stack` 里新增 `CardConfig`。
2. 不需要改 Controller 主流程；初始化时会自动建模和建图。
3. 如需新花色/牌面文案，在 `CardTypes.h` 和 `CardView::_getFaceText/_getSuitText` 补映射。

## 5. 如何新增“新类型回退”
当前 `UndoRecord` 已包含：
- 被移动牌的来源区域、来源位置、来源顺序
- 替换前顶部牌 ID

扩展建议：
1. 在 `UndoModel.h` 增加 `UndoActionType`（例如 `UAT_MOVE_TO_TOP`、`UAT_DRAW_FROM_STOCK`）。
2. 为新动作补充必要字段（例如翻牌状态变更列表）。
3. 在 `GameController::onUndoClicked` 中按 `UndoActionType` 分发到独立函数。
4. 新动作正向执行时统一先 `UndoManager::push(record)`，再改模型、再播动画。
