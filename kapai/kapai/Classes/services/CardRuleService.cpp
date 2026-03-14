#include "services/CardRuleService.h"
#include <cstdlib>

bool CardRuleService::canMatch(const CardFaceType a, const CardFaceType b)
{
    if (a <= CFT_NONE || b <= CFT_NONE)
    {
        return false;
    }
    return std::abs(static_cast<int>(a) - static_cast<int>(b)) == 1;
}