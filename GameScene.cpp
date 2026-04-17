#include "GameScene.h"
#include "GameView.h"
#include "GameController.h"

USING_NS_CC;

Scene* GameScene::createScene() { return GameScene::create(); }

bool GameScene::init()
{
    if (!Scene::init()) return false;
    setupGame();
    return true;
}

void GameScene::setupGame()
{
    _gameView = GameView::create();
    addChild(_gameView);
    
    _gameController = GameController::create(_gameView);
    _gameController->initialize();
}
