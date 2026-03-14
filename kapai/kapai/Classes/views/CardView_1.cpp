#include "views/CardView.h"

USING_NS_CC;

CardView* CardView::create(const CardModel& cardModel, const Size& cardSize)
{
    auto* node = new (std::nothrow) CardView();
    if (node && node->init(cardModel, cardSize))
    {
        node->autorelease();
        return node;
    }
    delete node;
    return nullptr;
}

bool CardView::init(const CardModel& cardModel, const Size& cardSize)
{
    if (!Node::init())
    {
        return false;
    }

    _cardId = cardModel.cardId;
    if (!_createCardFrame(cardSize))
    {
        return false;
    }

    _createCardElements(cardSize);
    _setupTouchListener();
    updateFromModel(cardModel);
    return true;
}

void CardView::updateFromModel(const CardModel& cardModel)
{
    _cardId = cardModel.cardId;
    setPosition(cardModel.position);
    setVisible(!cardModel.isRemoved && cardModel.zone != CZT_DISCARDED);

    const std::string numberSmall = _getNumberPath(cardModel.face, cardModel.suit, false);
    const std::string numberBig = _getNumberPath(cardModel.face, cardModel.suit, true);
    const std::string suit = _getSuitPath(cardModel.suit);

    _smallNumber->setTexture(numberSmall);
    _bigNumber->setTexture(numberBig);
    _suitIcon->setTexture(suit);

    _smallNumber->setVisible(true);
    _bigNumber->setVisible(true);
    _suitIcon->setVisible(true);

    _backMask->setVisible(cardModel.zone == CZT_PLAYFIELD && !cardModel.isFaceUp);
    if (_backMask->isVisible())
    {
        _smallNumber->setVisible(false);
        _bigNumber->setVisible(false);
        _suitIcon->setVisible(false);
    }

    if (cardModel.zone == CZT_TOP)
    {
        setLocalZOrder(40);
    }
    else if (cardModel.zone == CZT_STACK_RESERVE)
    {
        setLocalZOrder(25 + cardModel.reserveOrder);
    }
    else
    {
        setLocalZOrder(10);
    }
}

int CardView::getCardId() const
{
    return _cardId;
}

void CardView::setClickCallback(const std::function<void(int)>& callback)
{
    _onClick = callback;
}

bool CardView::_createCardFrame(const Size& cardSize)
{
    _bg = Sprite::create("art/res/card_general.png");
    if (!_bg)
    {
        _bg = Sprite::create();
        _bg->setTextureRect(Rect(0, 0, cardSize.width, cardSize.height));
        _bg->setColor(Color3B(245, 245, 245));
    }

    if (!_bg)
    {
        return false;
    }

    _bg->setAnchorPoint(Vec2(0.5f, 0.5f));
    _bg->setScaleX(cardSize.width / _bg->getContentSize().width);
    _bg->setScaleY(cardSize.height / _bg->getContentSize().height);
    addChild(_bg);
    return true;
}

void CardView::_createCardElements(const Size& cardSize)
{
    _smallNumber = Sprite::create();
    _smallNumber->setAnchorPoint(Vec2(0.0f, 1.0f));
    _smallNumber->setPosition(Vec2(-cardSize.width * 0.41f, cardSize.height * 0.46f));
    _smallNumber->setScale(1.02f);
    addChild(_smallNumber, 1);

    _suitIcon = Sprite::create();
    _suitIcon->setAnchorPoint(Vec2(1.0f, 1.0f));
    _suitIcon->setPosition(Vec2(cardSize.width * 0.41f, cardSize.height * 0.44f));
    _suitIcon->setScale(0.95f);
    addChild(_suitIcon, 1);

    _bigNumber = Sprite::create();
    _bigNumber->setAnchorPoint(Vec2(0.5f, 0.5f));
    _bigNumber->setPosition(Vec2(0.0f, -18.0f));
    _bigNumber->setScale(0.74f);
    addChild(_bigNumber, 1);

    _backMask = LayerColor::create(Color4B(70, 90, 150, 220), cardSize.width * 0.9f, cardSize.height * 0.9f);
    _backMask->setIgnoreAnchorPointForPosition(false);
    _backMask->setAnchorPoint(Vec2(0.5f, 0.5f));
    _backMask->setPosition(Vec2::ZERO);
    addChild(_backMask, 2);
}

void CardView::_setupTouchListener()
{
    auto* listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* touch, Event*) { return _isTouchInside(touch); };
    listener->onTouchEnded = [this](Touch* touch, Event*) {
        if (_isTouchInside(touch) && _onClick)
        {
            _onClick(_cardId);
        }
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

bool CardView::_isTouchInside(Touch* touch) const
{
    const Vec2 local = convertToNodeSpace(touch->getLocation());
    const Size bgSize = _bg->getContentSize();
    const Vec2 scaled(bgSize.width * _bg->getScaleX(), bgSize.height * _bg->getScaleY());
    const Rect rect(-scaled.x * 0.5f, -scaled.y * 0.5f, scaled.x, scaled.y);
    return rect.containsPoint(local);
}

const char* CardView::_getFaceToken(const CardFaceType face)
{
    static const char* kFaces[] = { "?", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" };
    const int idx = static_cast<int>(face);
    if (idx <= 0 || idx >= CFT_NUM_CARD_FACE_TYPES)
    {
        return "A";
    }
    return kFaces[idx];
}

const char* CardView::_getSuitToken(const CardSuitType suit)
{
    switch (suit)
    {
    case CST_CLUBS: return "club";
    case CST_DIAMONDS: return "diamond";
    case CST_HEARTS: return "heart";
    case CST_SPADES: return "spade";
    default: return "club";
    }
}

bool CardView::_isRedSuit(const CardSuitType suit)
{
    return suit == CST_DIAMONDS || suit == CST_HEARTS;
}

std::string CardView::_getSuitPath(const CardSuitType suit)
{
    return std::string("art/res/suits/") + _getSuitToken(suit) + ".png";
}

std::string CardView::_getNumberPath(const CardFaceType face, const CardSuitType suit, const bool isBig)
{
    const char* sizeToken = isBig ? "big" : "small";
    const char* colorToken = _isRedSuit(suit) ? "red" : "black";
    return std::string("art/res/number/") + sizeToken + "_" + colorToken + "_" + _getFaceToken(face) + ".png";
}
