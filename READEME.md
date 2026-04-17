# 卡牌消除游戏

基于 Cocos2d-x 3.17 开发的卡牌消除游戏，采用 MVC 架构设计，支持完整的回退功能。

## 功能特性

### 核心功能
- ✅ **匹配消除**：点击桌面牌与手牌区顶部牌匹配（点数差1）
- ✅ **翻牌替换**：点击手牌区的牌替换顶部牌
- ✅ **回退功能**：支持连续回退之前的操作
- ✅ **平滑动画**：卡牌移动带有平滑动画效果

### 游戏规则
1. 点击桌面主牌区的卡牌，如果与手牌区顶部牌点数差为1，则匹配成功
2. 匹配成功后，桌面牌移动到手牌区成为新的顶部牌
3. 无花色限制
4. 可随时回退操作

## 项目结构

```
CardGame/
├── Classes/
│   ├── Model/                    # 数据层
│   │   ├── Card.h/cpp           # 卡牌数据模型
│   │   └── GameData.h/cpp       # 游戏数据管理
│   ├── View/                     # 视图层
│   │   ├── CardView.h/cpp       # 卡牌视图组件
│   │   ├── GameView.h/cpp       # 游戏主视图
│   │   └── AnimationManager.h/cpp # 动画管理器
│   ├── Controller/               # 控制层
│   │   └── GameController.h/cpp # 游戏控制器
│   ├── Command/                  # 命令模式（回退系统）
│   │   ├── Command.h/cpp        # 命令基类
│   │   ├── CommandManager.h/cpp # 命令管理器
│   │   └── FlipReplaceCommand.h/cpp # 翻牌替换命令
│   ├── GameScene.h/cpp          # 游戏场景
│   ├── AppDelegate.h/cpp        # 应用入口
│   └── main.cpp                 # 主函数
├── Resources/                    # 资源文件
├── Docs/
│   └── DESIGN.md                # 程序设计文档
├── CMakeLists.txt               # CMake 配置
└── README.md                    # 本文件
```

## 架构设计

### MVC 架构
- **Model（数据层）**：Card、GameData - 纯数据结构，不依赖引擎
- **View（视图层）**：CardView、GameView - 负责显示和用户交互
- **Controller（控制层）**：GameController - 连接模型和视图

### 命令模式（回退系统）
每个操作都封装成命令对象，支持执行和撤销：

```
Command (基类)
├── MatchCardCommand   - 匹配卡牌命令
├── FlipCardCommand    - 翻牌命令
└── FlipReplaceCommand - 翻牌替换命令
```

## 快速开始

### 环境要求
- Cocos2d-x 3.17
- C++11 或更高
- CMake 3.10+

### 编译步骤

```bash
# 1. 克隆项目
git clone <repository-url>
cd CardGame

# 2. 设置 Cocos2d-x 路径
export COCOS2DX_ROOT=/path/to/cocos2d-x-3.17

# 3. 创建构建目录
mkdir build && cd build

# 4. 生成项目
cmake .. -DCOCOS2DX_ROOT_PATH=$COCOS2DX_ROOT

# 5. 编译
make -j4

# 6. 运行
./CardGame
```

## 扩展指南

详细扩展指南请参考 [程序设计文档](Docs/DESIGN.md)，包括：

1. **添加新卡牌类型**：如特殊牌、奖励牌等
2. **添加新回退功能**：如洗牌回退、重排回退等
3. **添加新UI功能**：如计分系统、关卡系统等

### 添加新命令示例

```cpp
// 1. 继承 Command 基类
class MyNewCommand : public Command {
public:
    bool execute() override {
        // 保存状态
        // 执行操作
        return true;
    }
    
    bool undo() override {
        // 恢复状态
        return true;
    }
    
    std::string getDescription() const override {
        return "我的新命令";
    }
    
    std::string getType() const override {
        return "MyNewCommand";
    }
};

// 2. 在控制器中使用
void GameController::onMyAction() {
    auto command = std::make_unique<MyNewCommand>(...);
    _commandManager->executeCommand(std::move(command));
    updateView();
}
```

## 技术细节

- **设计分辨率**：1080×2080
- **窗口大小**：1080×2080（可缩放）
- **桌面主牌区**：1080×1500
- **手牌区**：1080×580
- **卡牌尺寸**：120×168

## 许可证

MIT License

## 更新日志

### v1.0.0 (2025-01)
- 初始版本
- 实现基本匹配消除功能
- 实现翻牌替换功能
- 实现回退功能
