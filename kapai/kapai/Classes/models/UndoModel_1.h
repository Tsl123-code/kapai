#ifndef UNDO_MODEL_H
#define UNDO_MODEL_H

#include "cocos2d.h"
#include "models/CardTypes.h"

/**
 * One undo operation record.
 */
struct UndoRecord
{
    int movedCardId = -1;
    CardZoneType fromZone = CZT_NONE;
    cocos2d::Vec2 fromPosition = cocos2d::Vec2::ZERO;
    int fromReserveOrder = -1;

    int previousTopCardId = -1;
};

#endif