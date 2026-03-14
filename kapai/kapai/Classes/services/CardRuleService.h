#ifndef CARD_RULE_SERVICE_H
#define CARD_RULE_SERVICE_H

#include "models/CardTypes.h"

/**
 * Stateless rules for card matching.
 */
class CardRuleService
{
public:
    static bool canMatch(CardFaceType a, CardFaceType b);
};

#endif