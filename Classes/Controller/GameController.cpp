#include "GameController.h"
#include "Command.h"
#include <algorithm>

GameController* GameController::create(GameView* view)
{
    GameController* controller = new GameController(view);
    if (controller)
    {
        return controller;
    }
    CC_SAFE_DELETE(controller);
    return nullptr;
}

GameController::GameController(GameView* view)
    : _gameView(view)
    , _isAnimating(false)
{
    _gameData = std::make_unique<GameData>();
    _commandManager = std::make_unique<CommandManager>();
    
    // 设置视图回调
    if (_gameView)
    {
        _gameView->setTableauCardClickCallback(
            [this](int index) { this->onTableauCardClicked(index); });
        
        _gameView->setHandCardClickCallback(
            [this](int index) { this->onHandCardClicked(index); });
        
        _gameView->setUndoCallback(
            [this]() { this->onUndo(); });
    }
}

GameController::~GameController()
{
}

void GameController::initialize()
{
    _gameData->initialize();
    _commandManager->clearHistory();
    _isAnimating = false;
    
    updateView();
}

void GameController::resetGame()
{
    initialize();
}

void GameController::onTableauCardClicked(int index)
{
    if (_isAnimating) return;
    
    // 需求2：检查是否可以匹配（桌面牌和手牌顶部牌点数差1）
    if (_gameData->canMatchTableauCard(index))
    {
        executeMatchWithAnimation(index);
    }
    else
    {
        // 显示不可匹配提示（可以添加视觉效果）
    }
}

// 需求1：手牌区翻牌替换
void GameController::onHandCardClicked(int index)
{
    if (_isAnimating) return;
    
    // 获取当前手牌堆信息
    int topIndex = _gameData->getHandPileCount() - 1;
    
    // 不能点击顶部牌自己
    if (index == topIndex) return;
    
    // 执行翻牌替换
    executeFlipReplaceWithAnimation(index);
}

// 需求1：执行翻牌替换并播放动画
void GameController::executeFlipReplaceWithAnimation(int handIndex)
{
    _isAnimating = true;
    
    // 创建并执行翻牌替换命令
    auto command = std::make_unique<FlipCardCommand>(_gameData.get(), handIndex);
    if (_commandManager->executeCommand(std::move(command)))
    {
        // 更新回退按钮
        _gameView->updateUndoButton(_commandManager->canUndo());
        
        // 刷新视图
        refreshHandPileView();
        
        _isAnimating = false;
    }
    else
    {
        _isAnimating = false;
    }
}

void GameController::onUndo()
{
    if (_isAnimating) return;
    
    if (_commandManager->canUndo())
    {
        _commandManager->undoLastCommand();
        updateView();
        
        // 更新回退按钮状态
        if (_gameView)
        {
            _gameView->updateUndoButton(_commandManager->canUndo());
        }
    }
}

void GameController::executeMatchWithAnimation(int tableauIndex)
{
    _isAnimating = true;
    
    // 保存被匹配的牌信息
    Card matchedCard = _gameData->getTableauCard(tableauIndex);
    int originalIndex = tableauIndex;
    
    // 创建并执行匹配命令
    auto command = std::make_unique<MatchCardCommand>(_gameData.get(), tableauIndex);
    if (_commandManager->executeCommand(std::move(command)))
    {
        // 更新回退按钮
        _gameView->updateUndoButton(_commandManager->canUndo());
        
        // 播放移动动画
        CardView* cardView = _gameView->getTableauCardView(originalIndex);
        if (cardView)
        {
            // 将卡牌移动到手牌区顶部
            _gameView->moveCardToHandTop(cardView, [this, originalIndex]() {
                // 动画完成后更新视图
                this->refreshTableauView();
                this->refreshHandPileView();
                _isAnimating = false;
            });
        }
        else
        {
            // 如果没有视图，直接更新
            refreshTableauView();
            refreshHandPileView();
            _isAnimating = false;
        }
    }
    else
    {
        _isAnimating = false;
    }
}

void GameController::updateView()
{
    refreshTableauView();
    refreshHandPileView();
}

void GameController::refreshTableauView()
{
    if (_gameView && _gameData)
    {
        _gameView->updateTableauCards(_gameData->getTableauCards());
    }
}

void GameController::refreshHandPileView()
{
    if (_gameView && _gameData)
    {
        // 需求1：更新手牌堆显示
        _gameView->updateHandPileCards(_gameData->getHandPile(), _gameData->getHandPileCount() - 1);
        
        // 同时更新顶部牌
        const Card* topCard = _gameData->getHandTopCard();
        _gameView->updateHandTopCard(topCard);
    }
}
