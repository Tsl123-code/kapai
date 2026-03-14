#include "models/CardModel.h"

cocos2d::ValueMap CardModel::toValueMap() const
{
    cocos2d::ValueMap value;
    value["cardId"] = cardId;
    value["face"] = static_cast<int>(face);
    value["suit"] = static_cast<int>(suit);
    value["zone"] = static_cast<int>(zone);
    value["x"] = position.x;
    value["y"] = position.y;
    value["reserveOrder"] = reserveOrder;
    value["isRemoved"] = isRemoved;
    value["isFaceUp"] = isFaceUp;
    return value;
}

CardModel CardModel::fromValueMap(const cocos2d::ValueMap& valueMap)
{
    CardModel model;
    model.cardId = valueMap.at("cardId").asInt();
    model.face = static_cast<CardFaceType>(valueMap.at("face").asInt());
    model.suit = static_cast<CardSuitType>(valueMap.at("suit").asInt());
    model.zone = static_cast<CardZoneType>(valueMap.at("zone").asInt());
    model.position.x = valueMap.at("x").asFloat();
    model.position.y = valueMap.at("y").asFloat();
    model.reserveOrder = valueMap.at("reserveOrder").asInt();
    model.isRemoved = valueMap.at("isRemoved").asBool();
    auto it = valueMap.find("isFaceUp");
    model.isFaceUp = (it == valueMap.end()) ? true : it->second.asBool();
    return model;
}
