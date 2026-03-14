#include "views/GameView.h"

USING_NS_CC;

GameView* GameView::create(const Size& designSize)
{
    auto* layer = new (std::nothrow) GameView();
    if (layer && layer->init(designSize))
    {
        layer->autorelease();
        return layer;
    }
    delete layer;
    return nullptr;
}

bool GameView::init(const Size& designSize)
{
    if (!LayerColor::initWithColor(Color4B(35, 120, 70, 255), designSize.width, designSize.height))
    {
        return false;
    }

    const float playfieldHeight = 1500.0f;
    const float stackHeight = 580.0f;

    _playfieldBg = DrawNode::create();
    _playfieldBg->drawSolidRect(Vec2(0, stackHeight), Vec2(designSize.width, stackHeight + playfieldHeight), Color4F(0.69f, 0.50f, 0.28f, 1.0f));
    addChild(_playfieldBg, 0);

    _stackBg = DrawNode::create();
    _stackBg->drawSolidRect(Vec2(0, 0), Vec2(designSize.width, stackHeight), Color4F(0.58f, 0.13f, 0.60f, 1.0f));
    addChild(_stackBg, 0);

    _topCardAnchor = Vec2(760.0f, 280.0f);
    _reserveStart = Vec2(220.0f, 280.0f);
    _reserveXStep = 120.0f;

    auto* topLabel = Label::createWithSystemFont("TOP", "Arial", 28);
    topLabel->setPosition(_topCardAnchor + Vec2(0, 190));
    addChild(topLabel, 1);

    auto* undoLabel = Label::createWithSystemFont("UNDO", "Arial", 36);
    auto* undoItem = MenuItemLabel::create(undoLabel, [this](Ref*) {
        if (_onUndoClick)
        {
            _onUndoClick();
        }
    });
    undoItem->setPosition(Vec2(930.0f, 90.0f));

    auto* menu = Menu::create(undoItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 10);

    return true;
}

void GameView::bindCardModels(const GameModel* gameModel)
{
    _gameModel = gameModel;

    for (auto& pair : _cardViews)
    {
        if (pair.second)
        {
            pair.second->removeFromParent();
        }
    }
    _cardViews.clear();

    for (const auto& card : gameModel->cards)
    {
        auto* view = CardView::create(card, _cardSize);
        view->setClickCallback([this](const int cardId) {
            if (_onCardClick)
            {
                _onCardClick(cardId);
            }
        });
        addChild(view, 5);
        _cardViews[card.cardId] = view;
    }
}

void GameView::setOnCardClick(const std::function<void(int)>& callback)
{
    _onCardClick = callback;
}

void GameView::setOnUndoClick(const std::function<void()>& callback)
{
    _onUndoClick = callback;
}

void GameView::syncCard(const CardModel& cardModel)
{
    auto it = _cardViews.find(cardModel.cardId);
    if (it == _cardViews.end())
    {
        return;
    }
    it->second->updateFromModel(cardModel);
}

void GameView::moveCardTo(const int cardId, const Vec2& target, const float duration, const std::function<void()>& onDone)
{
    auto it = _cardViews.find(cardId);
    if (it == _cardViews.end())
    {
        if (onDone)
        {
            onDone();
        }
        return;
    }

    auto* cardView = it->second;
    cardView->stopAllActions();
    cardView->runAction(Sequence::create(MoveTo::create(duration, target), CallFunc::create([onDone]() {
        if (onDone)
        {
            onDone();
        }
    }), nullptr));
}

Vec2 GameView::getTopCardAnchor() const
{
    return _topCardAnchor;
}

Vec2 GameView::getReserveStart() const
{
    return _reserveStart;
}

float GameView::getReserveXStep() const
{
    return _reserveXStep;
}
