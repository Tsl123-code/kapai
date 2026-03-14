#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include <vector>
#include "models/CardModel.h"

/**
 * Core runtime game model.
 * Owns all card models and current top card state.
 */
class GameModel
{
public:
    /** All card runtime data in current level. */
    std::vector<CardModel> cards;

    /** Current top-card id in tray area. */
    int topCardId = -1;

    /** Find mutable card model by id. */
    CardModel* findCard(int cardId);

    /** Find readonly card model by id. */
    const CardModel* findCard(int cardId) const;

    /** Serialize model for save/load. */
    cocos2d::ValueMap toValueMap() const;

    /** Deserialize model from saved map. */
    static GameModel fromValueMap(const cocos2d::ValueMap& valueMap);
};

#endif
