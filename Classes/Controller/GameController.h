#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "cocos2d.h"
#include "GameData.h"
#include "GameView.h"
#include "CommandManager.h"
#include <memory>

/**
 * @brief 游戏控制器
 *
 * 负责连接模型和视图，处理游戏逻辑和用户交互
 */
class GameController
{
public:
    static GameController* create(GameView* view);
    
    GameController(GameView* view);
    ~GameController();
    
    // 初始化游戏
    void initialize();
    
    // 重置游戏
    void resetGame();
    
    // 处理桌面牌点击
    void onTableauCardClicked(int index);
    
    // 处理手牌区牌点击
    void onHandCardClicked(int index);
    
    // 处理回退
    void onUndo();
    
    // 更新视图
    void updateView();
    
    // 获取游戏数据
    GameData* getGameData() { return _gameData.get(); }
    
    // 获取命令管理器
    CommandManager* getCommandManager() { return _commandManager.get(); }

private:
    // 执行匹配并播放动画
    void executeMatchWithAnimation(int tableauIndex);
    
    // 执行翻牌并播放动画
    void executeFlipWithAnimation(int handIndex);
    
    // 刷新视图显示
    void refreshTableauView();
    void refreshHandPileView();
    
    std::unique_ptr<GameData> _gameData;
    std::unique_ptr<CommandManager> _commandManager;
    GameView* _gameView;
    
    bool _isAnimating;  // 动画进行中标志
};

#endif // __GAME_CONTROLLER_H__
