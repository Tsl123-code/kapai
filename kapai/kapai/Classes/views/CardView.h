#ifndef CARD_VIEW_H
#define CARD_VIEW_H

#include <functional>
#include <string>
#include "cocos2d.h"
#include "models/CardModel.h"

/**
 * Card view component. Handles card rendering and click event forwarding.
 */
class CardView : public cocos2d::Node
{
public:
    /** Factory method. */
    static CardView* create(const CardModel& cardModel, const cocos2d::Size& cardSize);

    /** Initialize card visual node tree and touch logic. */
    bool init(const CardModel& cardModel, const cocos2d::Size& cardSize);

    /** Refresh visual state from runtime model. */
    void updateFromModel(const CardModel& cardModel);

    /** Get current bound card id. */
    int getCardId() const;

    /** Register click callback to upper layer. */
    void setClickCallback(const std::function<void(int)>& callback);

private:
    bool _createCardFrame(const cocos2d::Size& cardSize);
    void _createCardElements(const cocos2d::Size& cardSize);
    void _setupTouchListener();
    bool _isTouchInside(cocos2d::Touch* touch) const;

    static const char* _getFaceToken(CardFaceType face);
    static const char* _getSuitToken(CardSuitType suit);
    static bool _isRedSuit(CardSuitType suit);
    static std::string _getSuitPath(CardSuitType suit);
    static std::string _getNumberPath(CardFaceType face, CardSuitType suit, bool isBig);

    /** Runtime card id currently represented by this view. */
    int _cardId = -1;

    /** Card background frame sprite. */
    cocos2d::Sprite* _bg = nullptr;

    /** Face-down overlay for covered playfield cards. */
    cocos2d::LayerColor* _backMask = nullptr;

    /** Top-left small rank sprite. */
    cocos2d::Sprite* _smallNumber = nullptr;

    /** Center large rank sprite. */
    cocos2d::Sprite* _bigNumber = nullptr;

    /** Top-right suit sprite. */
    cocos2d::Sprite* _suitIcon = nullptr;

    /** Click callback bound by GameView. */
    std::function<void(int)> _onClick;
};

#endif
