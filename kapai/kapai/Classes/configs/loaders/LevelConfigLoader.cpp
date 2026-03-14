#include "configs/loaders/LevelConfigLoader.h"

#include "cocos2d.h"
#include "json/document.h"

using namespace cocos2d;

namespace
{
CardFaceType toFace(const int value)
{
    if (value < static_cast<int>(CFT_ACE) || value >= static_cast<int>(CFT_NUM_CARD_FACE_TYPES))
    {
        return CFT_ACE;
    }
    return static_cast<CardFaceType>(value);
}

CardSuitType toSuit(const int value)
{
    if (value < static_cast<int>(CST_CLUBS) || value >= static_cast<int>(CST_NUM_CARD_SUIT_TYPES))
    {
        return CST_CLUBS;
    }
    return static_cast<CardSuitType>(value);
}
}

LevelConfig LevelConfigLoader::loadDefaultLevel()
{
    const std::string path = "configs/level_default.json";
    const std::string json = FileUtils::getInstance()->getStringFromFile(path);
    if (json.empty())
    {
        return _buildFallbackLevel();
    }

    rapidjson::Document doc;
    doc.Parse<0>(json.c_str());
    if (doc.HasParseError() || !doc.IsObject())
    {
        return _buildFallbackLevel();
    }

    LevelConfig config;

    const auto readCards = [](const rapidjson::Value& arr, std::vector<CardConfig>& outCards) {
        if (!arr.IsArray())
        {
            return;
        }
        for (auto it = arr.Begin(); it != arr.End(); ++it)
        {
            if (!it->IsObject())
            {
                continue;
            }
            if (!it->HasMember("CardFace") || !it->HasMember("CardSuit") || !it->HasMember("Position"))
            {
                continue;
            }
            const auto& pos = (*it)["Position"];
            if (!pos.IsObject() || !pos.HasMember("x") || !pos.HasMember("y"))
            {
                continue;
            }

            CardConfig card;
            card.face = toFace((*it)["CardFace"].GetInt());
            card.suit = toSuit((*it)["CardSuit"].GetInt());
            card.position = Vec2(pos["x"].GetFloat(), pos["y"].GetFloat());
            outCards.push_back(card);
        }
    };

    if (doc.HasMember("Playfield"))
    {
        readCards(doc["Playfield"], config.playfield);
    }
    if (doc.HasMember("Stack"))
    {
        readCards(doc["Stack"], config.stack);
    }

    if (config.playfield.empty() || config.stack.empty())
    {
        return _buildFallbackLevel();
    }
    return config;
}

LevelConfig LevelConfigLoader::_buildFallbackLevel()
{
    LevelConfig config;

    config.playfield = {
        { CFT_SIX, CST_CLUBS, Vec2(320.0f, 1240.0f) },
        { CFT_FIVE, CST_DIAMONDS, Vec2(360.0f, 1020.0f) },
        { CFT_FOUR, CST_HEARTS, Vec2(400.0f, 800.0f) },
        { CFT_SIX, CST_SPADES, Vec2(760.0f, 1240.0f) },
        { CFT_SEVEN, CST_CLUBS, Vec2(720.0f, 1020.0f) },
        { CFT_EIGHT, CST_DIAMONDS, Vec2(680.0f, 800.0f) }
    };

    config.stack = {
        { CFT_TEN, CST_HEARTS, Vec2::ZERO },
        { CFT_JACK, CST_SPADES, Vec2::ZERO },
        { CFT_SEVEN, CST_HEARTS, Vec2::ZERO }
    };

    return config;
}
