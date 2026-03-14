#include "models/GameModel.h"

CardModel* GameModel::findCard(const int cardId)
{
    for (auto& card : cards)
    {
        if (card.cardId == cardId)
        {
            return &card;
        }
    }
    return nullptr;
}

const CardModel* GameModel::findCard(const int cardId) const
{
    for (const auto& card : cards)
    {
        if (card.cardId == cardId)
        {
            return &card;
        }
    }
    return nullptr;
}

cocos2d::ValueMap GameModel::toValueMap() const
{
    cocos2d::ValueMap out;
    cocos2d::ValueVector cardValues;
    for (const auto& card : cards)
    {
        cardValues.emplace_back(cocos2d::Value(card.toValueMap()));
    }
    out["topCardId"] = topCardId;
    out["cards"] = cardValues;
    return out;
}

GameModel GameModel::fromValueMap(const cocos2d::ValueMap& valueMap)
{
    GameModel game;
    game.topCardId = valueMap.at("topCardId").asInt();
    const auto cards = valueMap.at("cards").asValueVector();
    for (const auto& value : cards)
    {
        game.cards.push_back(CardModel::fromValueMap(value.asValueMap()));
    }
    return game;
}