#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include <functional>
#include <unordered_map>
#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/CardView.h"

/**
 * Main game view. Owns visual containers and animation APIs.
 */
class GameView : public cocos2d::LayerColor
{
public:
    static GameView* create(const cocos2d::Size& designSize);
    bool init(const cocos2d::Size& designSize);

    void bindCardModels(const GameModel* gameModel);
    void setOnCardClick(const std::function<void(int)>& callback);
    void setOnUndoClick(const std::function<void()>& callback);

    void syncCard(const CardModel& cardModel);
    void moveCardTo(int cardId, const cocos2d::Vec2& target, float duration, const std::function<void()>& onDone);

    cocos2d::Vec2 getTopCardAnchor() const;
    cocos2d::Vec2 getReserveStart() const;
    float getReserveXStep() const;

private:
    const GameModel* _gameModel = nullptr;
    std::unordered_map<int, CardView*> _cardViews;
    std::function<void(int)> _onCardClick;
    std::function<void()> _onUndoClick;

    cocos2d::DrawNode* _playfieldBg = nullptr;
    cocos2d::DrawNode* _stackBg = nullptr;
    cocos2d::Vec2 _topCardAnchor = cocos2d::Vec2::ZERO;
    cocos2d::Vec2 _reserveStart = cocos2d::Vec2::ZERO;
    float _reserveXStep = 120.0f;
    cocos2d::Size _cardSize = cocos2d::Size(200.0f, 280.0f);
};

#endif
