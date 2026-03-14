#include "bootstrap/GameScene.h"

USING_NS_CC;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    const auto size = Director::getInstance()->getVisibleSize();
    _gameView = GameView::create(size);
    addChild(_gameView);

    _gameController.reset(new (std::nothrow) GameController());
    if (!_gameController || !_gameController->init(_gameView))
    {
        return false;
    }

    return true;
}
