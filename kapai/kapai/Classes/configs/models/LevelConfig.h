#ifndef LEVEL_CONFIG_H
#define LEVEL_CONFIG_H

#include <vector>
#include "cocos2d.h"
#include "models/CardTypes.h"

/**
 * Static card config entry used in level configuration.
 */
struct CardConfig
{
    CardFaceType face = CFT_NONE;
    CardSuitType suit = CST_NONE;
    cocos2d::Vec2 position = cocos2d::Vec2::ZERO;
};

/**
 * Static level config with playfield cards and stack cards.
 */
struct LevelConfig
{
    std::vector<CardConfig> playfield;
    std::vector<CardConfig> stack;
};

#endif