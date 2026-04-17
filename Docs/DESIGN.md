# 卡牌消除游戏程序设计文档

## 目录
1. [项目概述](#1-项目概述)
2. [架构设计](#2-架构设计)
3. [核心模块详解](#3-核心模块详解)
4. [回退系统设计](#4-回退系统设计)
5. [扩展指南](#5-扩展指南)
6. [类图](#6-类图)

---

## 1. 项目概述

### 1.1 游戏规则
- 玩家点击桌面主牌区的卡牌与手牌区顶部牌进行匹配
- 匹配规则：点数差为1（如底牌为"8"，可匹配"7"或"9"）
- 无花色限制
- 支持回退操作，可撤销之前的操作

### 1.2 技术栈
- 游戏引擎：Cocos2d-x 3.17
- 开发语言：C++11
- 设计分辨率：1080×2080
- 架构模式：MVC（Model-View-Controller）+ Command Pattern

---

## 2. 架构设计

### 2.1 整体架构图

```
┌─────────────────────────────────────────────────────────────────┐
│                          GameScene                              │
│                     (cocos2d::Scene)                           │
└───────────────────────────┬─────────────────────────────────────┘
                            │
            ┌───────────────┼───────────────┐
            ▼               ▼               ▼
    ┌───────────────┐ ┌───────────────┐ ┌───────────────┐
    │   GameView    │ │ GameController│ │   GameData    │
    │   (视图层)    │◀───▶│  (控制层)   │◀───▶│   (数据层)   │
    └───────────────┘ └───────┬───────┘ └───────────────┘
            │                 │
            ▼                 ▼
    ┌───────────────┐ ┌───────────────┐
    │   CardView    │ │CommandManager │
    │  (卡牌视图)   │ │  (命令管理)   │
    └───────────────┘ └───────┬───────┘
                              │
                              ▼
                      ┌───────────────┐
                      │   Command     │
                      │  (命令基类)   │
                      └───────┬───────┘
                              │
              ┌───────────────┼───────────────┐
              ▼               ▼               ▼
      ┌─────────────┐ ┌─────────────┐ ┌─────────────┐
      │FlipCommand  │ │MatchCommand │ │  新命令...  │
      └─────────────┘ └─────────────┘ └─────────────┘
```

### 2.2 目录结构

```
CardGame/
├── Classes/
│   ├── Model/              # 数据层
│   │   ├── Card.h/cpp      # 卡牌数据模型
│   │   └── GameData.h/cpp  # 游戏数据管理
│   ├── View/               # 视图层
│   │   ├── CardView.h/cpp  # 卡牌视图组件
│   │   └── GameView.h/cpp  # 游戏主视图
│   ├── Controller/         # 控制层
│   │   ├── GameController.h/cpp  # 游戏控制器
│   ├── Command/            # 命令模式
│   │   ├── Command.h/cpp   # 命令基类
│   │   └── CommandManager.h/cpp  # 命令管理器
│   ├── GameScene.h/cpp     # 游戏场景
│   ├── AppDelegate.h/cpp   # 应用入口
│   └── main.cpp            # 主函数
├── Resources/              # 资源文件
├── Docs/                   # 文档目录
│   └── DESIGN.md           # 本设计文档
└── CMakeLists.txt          # CMake配置
```

---

## 3. 核心模块详解

### 3.1 数据层 (Model)

#### 3.1.1 Card 类
**职责**：表示单张卡牌的纯数据结构

```cpp
class Card {
private:
    Suit _suit;    // 花色
    int _rank;     // 点数 (1-13)
    
public:
    // 匹配判断：点数差是否为1
    bool canMatchWith(const Card& other) const;
    
    // 获取显示信息
    std::string getDisplayText() const;  // 如 "♥A"
    Color3B getColor() const;            // 红色或黑色
};
```

#### 3.1.2 GameData 类
**职责**：管理所有游戏数据，提供数据操作接口

```cpp
class GameData {
private:
    std::vector<Card> _tableauCards;  // 桌面牌
    std::vector<Card> _handPile;      // 手牌堆
    
public:
    // 初始化
    void initialize();                // 创建并洗牌、发牌
    
    // 查询
    bool canMatchTableauCard(int index) const;
    const Card* getHandTopCard() const;
    
    // 操作
    bool matchTableauCard(int index); // 匹配桌面牌
    bool flipHandCard(int index);     // 翻牌
};
```

### 3.2 视图层 (View)

#### 3.2.1 CardView 类
**职责**：单张卡牌的显示和交互

```cpp
class CardView : public Node {
private:
    Card _card;
    Sprite* _background;
    Label* _rankLabel;
    Label* _suitLabel;
    
public:
    // 显示控制
    void updateDisplay();
    void setHighlighted(bool highlighted);
    
    // 动画
    void moveTo(const Vec2& target, float duration, 
                std::function<void()> onComplete);
};
```

#### 3.2.2 GameView 类
**职责**：管理整体界面布局

```cpp
class GameView : public Node {
private:
    Node* _tableauArea;              // 桌面区域容器
    Node* _handPileArea;             // 手牌区域容器
    std::vector<CardView*> _tableauCardViews;
    CardView* _handTopCardView;
    Button* _undoButton;
    
public:
    // 回调设置
    void setTableauCardClickCallback(Callback cb);
    void setUndoCallback(Callback cb);
    
    // 更新显示
    void updateTableauCards(const std::vector<Card>& cards);
    void updateHandTopCard(const Card* card);
    
    // 动画控制
    void moveCardToHandTop(CardView* card, Callback onComplete);
};
```

### 3.3 控制层 (Controller)

#### GameController 类
**职责**：连接模型和视图，处理用户交互

```cpp
class GameController {
private:
    std::unique_ptr<GameData> _gameData;
    std::unique_ptr<CommandManager> _commandManager;
    GameView* _gameView;
    
public:
    void initialize();
    void onTableauCardClicked(int index);
    void onUndo();
};
```

---

## 4. 回退系统设计

### 4.1 命令模式 (Command Pattern)

回退系统基于命令模式实现，核心思想是**将每个操作封装成一个命令对象**。

```
┌─────────────┐     execute()      ┌─────────────┐
│   Client    │ ──────────────────▶│  Command    │
│(GameControl)│                    │  Manager    │
└─────────────┘     undo()         └──────┬──────┘
       ▲            ◀──────────────────────┘
       │                                   │
       │            ┌──────────────────────┘
       │            │
       ▼            ▼
┌─────────────────────────────────────────────────┐
│                   Command                        │
│  ┌──────────────────────────────────────────┐  │
│  │ - execute(): 执行操作                     │  │
│  │ - undo(): 撤销操作                        │  │
│  │ - 保存操作前状态                          │  │
│  └──────────────────────────────────────────┘  │
└─────────────────────────────────────────────────┘
```

### 4.2 命令类设计

```cpp
// 命令基类
class Command {
public:
    virtual bool execute() = 0;  // 执行
    virtual bool undo() = 0;     // 撤销
    virtual std::string getDescription() const = 0;
};

// 匹配命令
class MatchCardCommand : public Command {
private:
    GameData* _gameData;
    int _tableauIndex;
    Card _matchedCard;         // 被匹配的牌
    Card _previousTopCard;     // 执行前的手牌区顶部牌
    
public:
    bool execute() override {
        // 1. 保存当前状态
        _previousTopCard = *_gameData->getHandTopCard();
        _matchedCard = _gameData->getTableauCard(_tableauIndex);
        
        // 2. 执行匹配
        return _gameData->matchTableauCard(_tableauIndex);
    }
    
    bool undo() override {
        // 1. 恢复桌面牌
        _gameData->restoreTableauCard(_tableauIndex, _matchedCard);
        
        // 2. 恢复手牌区顶部牌
        _gameData->setHandTopCard(_previousTopCard);
        
        return true;
    }
};
```

### 4.3 命令管理器

```cpp
class CommandManager {
private:
    std::stack<std::unique_ptr<Command>> _undoStack;
    
public:
    bool executeCommand(std::unique_ptr<Command> cmd) {
        if (cmd->execute()) {
            _undoStack.push(std::move(cmd));
            return true;
        }
        return false;
    }
    
    bool undoLastCommand() {
        if (_undoStack.empty()) return false;
        
        auto& cmd = _undoStack.top();
        bool result = cmd->undo();
        _undoStack.pop();
        
        return result;
    }
};
```

---

## 5. 扩展指南

### 5.1 添加新卡牌类型（如：特殊牌）

**步骤1：扩展 Card 类**

```cpp
// Model/Card.h
enum class CardType {
    NORMAL,      // 普通牌
    JOKER,       // 大小王
    BONUS,       // 奖励牌
    OBSTACLE     // 障碍牌
};

class Card {
private:
    CardType _type;  // 新增：牌类型
    
public:
    CardType getType() const { return _type; }
    
    // 扩展匹配逻辑
    bool canMatchWith(const Card& other) const {
        // 大小王可以匹配任意牌
        if (_type == CardType::JOKER) return true;
        if (other.getType() == CardType::JOKER) return true;
        
        // 障碍牌不能被匹配
        if (_type == CardType::OBSTACLE) return false;
        
        // 默认规则
        return std::abs(_rank - other.getRank()) == 1;
    }
};
```

**步骤2：更新视图显示**

```cpp
// View/CardView.cpp
void CardView::updateDisplay() {
    // 根据卡牌类型设置不同外观
    switch (_card.getType()) {
    case CardType::JOKER:
        _background->setColor(Color3B(255, 215, 0));  // 金色
        break;
    case CardType::BONUS:
        _background->setColor(Color3B(0, 255, 127));  // 绿色
        break;
    case CardType::OBSTACLE:
        _background->setColor(Color3B(128, 128, 128)); // 灰色
        break;
    default:
        // 普通牌的默认处理
        break;
    }
}
```

**步骤3：创建卡牌时指定类型**

```cpp
// Model/GameData.cpp
void GameData::createDeck() {
    // 创建普通牌
    for (int suit = 0; suit < 4; ++suit) {
        for (int rank = 1; rank <= 13; ++rank) {
            Card card(static_cast<Suit>(suit), rank);
            card.setType(CardType::NORMAL);
            deck.push_back(card);
        }
    }
    
    // 添加大小王
    Card joker(Suit::SPADES, 0);
    joker.setType(CardType::JOKER);
    deck.push_back(joker);
}
```

---

### 5.2 添加新回退功能（如：洗牌回退）

**步骤1：创建新命令类**

```cpp
// Command/Command.h
class ShuffleCommand : public Command {
private:
    GameData* _gameData;
    std::vector<Card> _previousOrder;  // 洗牌前的顺序
    
public:
    ShuffleCommand(GameData* gameData) 
        : _gameData(gameData) {}
    
    bool execute() override {
        // 保存当前顺序
        _previousOrder = _gameData->getTableauCards();
        
        // 执行洗牌
        _gameData->shuffleTableau();
        return true;
    }
    
    bool undo() override {
        // 恢复洗牌前的顺序
        _gameData->setTableauCards(_previousOrder);
        return true;
    }
    
    std::string getDescription() const override {
        return "洗牌操作";
    }
    
    std::string getType() const override { 
        return "Shuffle"; 
    }
};
```

**步骤2：在控制器中使用新命令**

```cpp
// Controller/GameController.cpp
void GameController::onShuffleButtonClicked() {
    auto command = std::make_unique<ShuffleCommand>(_gameData.get());
    _commandManager->executeCommand(std::move(command));
    updateView();
    _gameView->updateUndoButton(_commandManager->canUndo());
}
```

---

### 5.3 添加新UI功能（如：计分系统）

**步骤1：扩展数据层**

```cpp
// Model/GameData.h
class GameData {
private:
    int _score;
    int _combo;  // 连击数
    
public:
    void addScore(int points) {
        _score += points * (1 + _combo * 0.1f);
    }
    
    void incrementCombo() { _combo++; }
    void resetCombo() { _combo = 0; }
    int getScore() const { return _score; }
};
```

**步骤2：扩展视图层**

```cpp
// View/GameView.h
class GameView : public Node {
private:
    Label* _scoreLabel;
    
public:
    void updateScore(int score) {
        _scoreLabel->setString("分数: " + std::to_string(score));
    }
};
```

**步骤3：在控制器中连接**

```cpp
// Controller/GameController.cpp
void GameController::executeMatchWithAnimation(int index) {
    // ... 原有逻辑 ...
    
    // 更新分数
    _gameData->addScore(10);
    _gameView->updateScore(_gameData->getScore());
}
```

---

## 6. 类图

### 6.1 核心类关系图

```
┌─────────────────────────────────────────────────────────────────┐
│                         <<Scene>>                               │
│                        GameScene                                │
├─────────────────────────────────────────────────────────────────┤
│ - _gameView: GameView*                                          │
│ - _gameController: GameController*                              │
├─────────────────────────────────────────────────────────────────┤
│ + createScene(): Scene*                                         │
│ + init(): bool                                                  │
│ - setupGame(): void                                             │
└───────────────────────────┬─────────────────────────────────────┘
                            │ creates
            ┌───────────────┴───────────────┐
            ▼                               ▼
┌─────────────────────┐         ┌─────────────────────────────────┐
│    <<View>>         │         │     <<Controller>>              │
│     GameView        │◀────────│      GameController             │
├─────────────────────┤ controls├─────────────────────────────────┤
│ - _tableauArea: Node│         │ - _gameData: unique_ptr<GameData>│
│ - _handPileArea: Node│        │ - _commandManager: unique_ptr<   │
│ - _tableauCardViews:│         │   CommandManager>                │
│   vector<CardView*> │         │ - _gameView: GameView*           │
│ - _handTopCardView: │         │ - _isAnimating: bool             │
│   CardView*         │         ├─────────────────────────────────┤
│ - _undoButton: Button│        │ + initialize(): void             │
├─────────────────────┤         │ + onTableauCardClicked(): void   │
│ + updateTableauCards│         │ + onUndo(): void                 │
│   (cards): void     │         │ - executeMatchWithAnimation()    │
│ + updateHandTopCard │         │ - updateView(): void             │
│   (card): void      │         └──────────────┬──────────────────┘
│ + moveCardToHandTop │                        │ manages
│   (card, cb): void  │                        ▼
│ + setClickCallbacks │         ┌─────────────────────────────────┐
│   (callbacks): void │         │      <<Model>>                  │
└──────────┬──────────┘         │        GameData                 │
           │ contains           ├─────────────────────────────────┤
           ▼                    │ - _tableauCards: vector<Card>    │
┌─────────────────────┐         │ - _handPile: vector<Card>        │
│    <<View>>         │         ├─────────────────────────────────┤
│     CardView        │         │ + initialize(): void             │
├─────────────────────┤         │ + canMatchTableauCard(): bool    │
│ - _card: Card       │         │ + matchTableauCard(): bool       │
│ - _background:Sprite│         │ + getHandTopCard(): Card*        │
│ - _rankLabel: Label │         │ + restoreTableauCard(): void     │
│ - _suitLabel: Label │         └──────────────┬──────────────────┘
├─────────────────────┤                        │ contains
│ + updateDisplay()   │                        ▼
│ + setHighlighted()  │         ┌─────────────────────────────────┐
│ + moveTo(): void    │         │       <<Value Object>>          │
└─────────────────────┘         │           Card                  │
                                ├─────────────────────────────────┤
                                │ - _suit: Suit                    │
                                │ - _rank: int                     │
                                ├─────────────────────────────────┤
                                │ + canMatchWith(): bool           │
                                │ + getDisplayText(): string       │
                                │ + getColor(): Color3B            │
                                └─────────────────────────────────┘
```

### 6.2 命令模式类图

```
                    ┌─────────────────────────┐
                    │    <<interface>>        │
                    │       Command           │
                    ├─────────────────────────┤
                    │ + execute(): bool       │
                    │ + undo(): bool          │
                    │ + getDescription()      │
                    │ + getType(): string     │
                    └───────────┬─────────────┘
                                │
          ┌─────────────────────┼─────────────────────┐
          │                     │                     │
          ▼                     ▼                     ▼
┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐
│ FlipCardCommand │  │MatchCardCommand │  │ ShuffleCommand  │
│     (已实现)    │  │    (已实现)     │  │   (扩展示例)    │
├─────────────────┤  ├─────────────────┤  ├─────────────────┤
│ - _gameData     │  │ - _gameData     │  │ - _gameData     │
│ - _cardIndex    │  │ - _tableauIndex │  │ - _previousOrder│
│ - _previousTop  │  │ - _matchedCard  │  │                 │
│ - _executed     │  │ - _previousTop  │  │ - _executed     │
├─────────────────┤  │ - _executed     │  ├─────────────────┤
│ + execute()     │  ├─────────────────┤  │ + execute()     │
│ + undo()        │  │ + execute()     │  │ + undo()        │
└─────────────────┘  │ + undo()        │  └─────────────────┘
                     └─────────────────┘

                    ┌─────────────────────────┐
                    │   CommandManager        │
                    ├─────────────────────────┤
                    │ - _undoStack:           │
                    │   stack<unique_ptr<     │
                    │   Command>>             │
                    ├─────────────────────────┤
                    │ + executeCommand()      │
                    │ + undoLastCommand()     │
                    │ + canUndo(): bool       │
                    │ + getUndoCount(): int   │
                    └─────────────────────────┘
```

---

## 附录

### A. 编译说明

```bash
# 1. 确保 Cocos2d-x 3.17 已安装
# 2. 设置环境变量
export COCOS2DX_ROOT=/path/to/cocos2d-x-3.17

# 3. 创建构建目录
mkdir build && cd build

# 4. 生成项目
cmake ..

# 5. 编译
make -j4

# 6. 运行
./CardGame
```

### B. 资源文件说明

```
Resources/
├── fonts/
│   └── arial.ttf      # 字体文件
├── images/
│   ├── card_bg.png    # 卡牌背景（可选）
│   └── button.png     # 按钮图片（可选）
└── sounds/
    ├── match.mp3      # 匹配音效（可选）
    └── flip.mp3       # 翻牌音效（可选）
```

### C. 版本历史

| 版本 | 日期 | 说明 |
|------|------|------|
| 1.0 | 2025-01-XX | 初始版本，实现基本功能 |

---

**文档编写**: AI Assistant  
**最后更新**: 2025年1月
