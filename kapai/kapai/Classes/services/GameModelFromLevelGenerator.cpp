#include "services/GameModelFromLevelGenerator.h"

GameModel GameModelFromLevelGenerator::generate(const LevelConfig& levelConfig,
                                                const cocos2d::Vec2& topCardPosition,
                                                const cocos2d::Vec2& reserveStartPosition,
                                                const float reserveXStep)
{
    GameModel model;
    int nextId = 1;

    for (const auto& cfg : levelConfig.playfield)
    {
        CardModel card;
        card.cardId = nextId++;
        card.face = cfg.face;
        card.suit = cfg.suit;
        card.zone = CZT_PLAYFIELD;
        card.position = cfg.position;
        model.cards.push_back(card);
    }

    for (int i = 0; i < static_cast<int>(levelConfig.stack.size()); ++i)
    {
        const auto& cfg = levelConfig.stack[i];
        CardModel card;
        card.cardId = nextId++;
        card.face = cfg.face;
        card.suit = cfg.suit;

        if (i == static_cast<int>(levelConfig.stack.size()) - 1)
        {
            card.zone = CZT_TOP;
            card.position = topCardPosition;
            model.topCardId = card.cardId;
        }
        else
        {
            card.zone = CZT_STACK_RESERVE;
            card.reserveOrder = i;
            card.position = cocos2d::Vec2(reserveStartPosition.x + reserveXStep * i, reserveStartPosition.y);
        }

        model.cards.push_back(card);
    }

    return model;
}