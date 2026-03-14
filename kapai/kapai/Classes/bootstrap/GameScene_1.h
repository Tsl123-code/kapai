#ifndef GAME_SCENE_H
#define GAME_SCENE_H

#include <memory>
#include "cocos2d.h"
#include "controllers/GameController.h"

/**
 * Scene entry for card gameplay demo.
 */
class GameScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    bool init() override;

    CREATE_FUNC(GameScene);

private:
    GameView* _gameView = nullptr;
    std::unique_ptr<GameController> _gameController;
};

#endif