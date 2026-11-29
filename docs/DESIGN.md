# Design and debugging record

## Class responsibilities
系统采用分层设计，主要包含四个命名空间，职责明确：
- `warehouse`：数据层，负责管理 `Inventory`、`PickStation` 和 `Order`，维护核心状态。
- `dispatch`：调度层，包含调度器 `Scheduler` 和抽象调度策略接口。
- `audit`：审计层，使用单例模式记录成功的操作轨迹，与核心业务解耦。
- `app`：接口层，负责输入数据的规范化（如 SKU 大写）和程序的统一入口。

## Strategy choice
采用策略模式（Strategy Pattern）实现调度算法。`DispatchPolicy` 是抽象基类。
- `PriorityPolicy`：优先选择站点 ID 字典序最小的候选站。
- `StockPolicy`：优先选择当前库存最大的候选站，若库存相同则选 ID 较小的。
`Scheduler` 在运行时通过工厂模式注入具体的策略，保证了代码的可扩展性。

## Namespace boundaries
严格遵守单向依赖原则。`warehouse` 层完全独立，不依赖 `dispatch` 或 `app` 层；`dispatch` 层只能通过 `warehouse` 暴露的公共接口进行数据交互，防止底层数据被越权修改。

## State transitions
- **派单成功 (Dispatch)**：当站点处于 `idle` 且库存充足时，扣减库存，状态变为 `busy`，并记录当前订单 ID。
- **完成任务 (Complete)**：当站点处于 `busy` 且请求的订单 ID 与当前记录一致时，状态恢复为 `idle`，清空当前订单 ID，且不恢复已扣减的库存。

## Debugging evidence
**根因分析**：原代码在执行派单（submit）时，采用了“先扣减库存，后检查库存是否充足”的错误顺序。在拒绝订单时，未回滚已扣减的库存，导致出现负库存（原输出 `S1 no -1 yes 0`）。
**修复说明**：调整逻辑为“先校验，后扣减”。只有当 `stock >= required` 满足时，才执行扣减和状态修改，保证了原子性。
**验证结果**：重新编译并运行 `./build/debug_task.exe`，终端正确输出 `S1 no 5 yes 0`，验证了拒绝订单不会产生副作用；且 `public_tests.exe` 全部通过（2/2）。