#ifndef GAME_MODEL_FROM_LEVEL_GENERATOR_H
#define GAME_MODEL_FROM_LEVEL_GENERATOR_H

#include "configs/models/LevelConfig.h"
#include "models/GameModel.h"

/**
 * Converts static LevelConfig into runtime GameModel.
 */
class GameModelFromLevelGenerator
{
public:
    static GameModel generate(const LevelConfig& levelConfig, const cocos2d::Vec2& topCardPosition, const cocos2d::Vec2& reserveStartPosition, float reserveXStep);
};

#endif