#ifndef CARD_MODEL_H
#define CARD_MODEL_H

#include "cocos2d.h"
#include "models/CardTypes.h"

/**
 * Card runtime model for one card instance.
 * Stores card data and current logical zone/position.
 */
class CardModel
{
public:
    int cardId = -1;
    CardFaceType face = CFT_NONE;
    CardSuitType suit = CST_NONE;
    CardZoneType zone = CZT_NONE;
    cocos2d::Vec2 position = cocos2d::Vec2::ZERO;
    int reserveOrder = -1;
    bool isRemoved = false;
    bool isFaceUp = true;

    cocos2d::ValueMap toValueMap() const;
    static CardModel fromValueMap(const cocos2d::ValueMap& valueMap);
};

#endif
