#include "controllers/GameController.h"

#include <algorithm>
#include <cmath>
#include "configs/loaders/LevelConfigLoader.h"
#include "services/CardRuleService.h"
#include "services/GameModelFromLevelGenerator.h"

USING_NS_CC;

namespace
{
constexpr float kMoveDuration = 0.2f;

bool isOverlap(const Vec2& a, const Vec2& b)
{
    return std::abs(a.x - b.x) <= 170.0f && std::abs(a.y - b.y) <= 240.0f;
}
}

GameController::GameController() = default;

bool GameController::init(GameView* gameView)
{
    if (!gameView)
    {
        return false;
    }

    _gameView = gameView;
    const auto level = LevelConfigLoader::loadDefaultLevel();
    _gameModel = GameModelFromLevelGenerator::generate(level, _gameView->getTopCardAnchor(), _gameView->getReserveStart(), _gameView->getReserveXStep());

    _buildCoverageGraph();
    _refreshPlayfieldFaceState();

    _gameView->setOnCardClick([this](const int cardId) { onCardClicked(cardId); });
    _gameView->setOnUndoClick([this]() { onUndoClicked(); });
    _gameView->bindCardModels(&_gameModel);
    _refreshAllCards();
    return true;
}

void GameController::onCardClicked(const int cardId)
{
    if (_isAnimating)
    {
        return;
    }

    auto* clicked = _gameModel.findCard(cardId);
    if (!clicked || clicked->isRemoved)
    {
        return;
    }

    if (clicked->zone == CZT_STACK_RESERVE)
    {
        if (_hasAnyMatchablePlayfieldCard() || !_isTopReserveCard(clicked->cardId))
        {
            return;
        }
        _tryReplaceTopWithReserveCard(clicked);
        return;
    }

    _tryMatchPlayfieldCard(clicked);
}

void GameController::onUndoClicked()
{
    if (_isAnimating || !_undoManager.canUndo())
    {
        return;
    }

    const UndoRecord record = _undoManager.pop();
    auto* movedCard = _gameModel.findCard(record.movedCardId);
    auto* oldTop = _gameModel.findCard(record.previousTopCardId);
    if (!movedCard || !oldTop)
    {
        return;
    }

    _isAnimating = true;
    _applyUndoModelState(record, movedCard, oldTop);

    _gameView->syncCard(*oldTop);
    _gameView->syncCard(*movedCard);
    _gameView->moveCardTo(movedCard->cardId, movedCard->position, kMoveDuration, [this, movedCard]() {
        _finishUndoAnimation(movedCard);
    });
}

bool GameController::_tryReplaceTopWithReserveCard(CardModel* reserveCard)
{
    if (!reserveCard || reserveCard->zone != CZT_STACK_RESERVE)
    {
        return false;
    }

    auto* currentTop = _gameModel.findCard(_gameModel.topCardId);
    if (!currentTop)
    {
        return false;
    }

    _isAnimating = true;

    UndoRecord record;
    record.movedCardId = reserveCard->cardId;
    record.fromZone = reserveCard->zone;
    record.fromPosition = reserveCard->position;
    record.fromReserveOrder = reserveCard->reserveOrder;
    record.previousTopCardId = currentTop->cardId;
    _undoManager.push(record);

    currentTop->zone = CZT_DISCARDED;
    currentTop->isRemoved = true;

    reserveCard->zone = CZT_TOP;
    reserveCard->position = _gameView->getTopCardAnchor();
    reserveCard->reserveOrder = -1;
    _gameModel.topCardId = reserveCard->cardId;

    _gameView->syncCard(*currentTop);
    _gameView->syncCard(*reserveCard);

    _gameView->moveCardTo(reserveCard->cardId, reserveCard->position, kMoveDuration, [this]() {
        _relayoutReserveCards();
        _refreshPlayfieldFaceState();
        _refreshAllCards();
        _isAnimating = false;
    });

    return true;
}

bool GameController::_tryMatchPlayfieldCard(CardModel* clickedCard)
{
    if (clickedCard->zone != CZT_PLAYFIELD || !clickedCard->isFaceUp)
    {
        return false;
    }

    const auto* topCard = _gameModel.findCard(_gameModel.topCardId);
    if (!topCard || !CardRuleService::canMatch(clickedCard->face, topCard->face))
    {
        return false;
    }

    auto* currentTop = _gameModel.findCard(_gameModel.topCardId);
    if (!currentTop)
    {
        return false;
    }

    _isAnimating = true;

    UndoRecord record;
    record.movedCardId = clickedCard->cardId;
    record.fromZone = clickedCard->zone;
    record.fromPosition = clickedCard->position;
    record.fromReserveOrder = clickedCard->reserveOrder;
    record.previousTopCardId = currentTop->cardId;
    _undoManager.push(record);

    currentTop->zone = CZT_DISCARDED;
    currentTop->isRemoved = true;

    clickedCard->zone = CZT_TOP;
    clickedCard->position = _gameView->getTopCardAnchor();
    _gameModel.topCardId = clickedCard->cardId;

    for (const int belowId : _blocksBelow[clickedCard->cardId])
    {
        _blockerCount[belowId] = std::max(0, _blockerCount[belowId] - 1);
    }

    _refreshPlayfieldFaceState();
    _gameView->syncCard(*currentTop);
    _gameView->syncCard(*clickedCard);

    _gameView->moveCardTo(clickedCard->cardId, clickedCard->position, kMoveDuration, [this]() {
        _refreshPlayfieldFaceState();
        _refreshAllCards();
        _isAnimating = false;
    });

    return true;
}

bool GameController::_hasAnyMatchablePlayfieldCard() const
{
    const auto* topCard = _gameModel.findCard(_gameModel.topCardId);
    if (!topCard)
    {
        return false;
    }

    for (const auto& card : _gameModel.cards)
    {
        if (card.zone != CZT_PLAYFIELD || card.isRemoved || !card.isFaceUp)
        {
            continue;
        }
        if (CardRuleService::canMatch(card.face, topCard->face))
        {
            return true;
        }
    }
    return false;
}

bool GameController::_isTopReserveCard(const int cardId) const
{
    int maxOrder = -1;
    int topCardId = -1;

    for (const auto& card : _gameModel.cards)
    {
        if (card.zone != CZT_STACK_RESERVE || card.isRemoved)
        {
            continue;
        }
        if (card.reserveOrder > maxOrder)
        {
            maxOrder = card.reserveOrder;
            topCardId = card.cardId;
        }
    }

    return topCardId == cardId;
}

void GameController::_applyUndoModelState(const UndoRecord& record, CardModel* movedCard, CardModel* oldTop)
{
    movedCard->zone = record.fromZone;
    movedCard->position = record.fromPosition;
    movedCard->reserveOrder = record.fromReserveOrder;
    movedCard->isRemoved = false;

    oldTop->zone = CZT_TOP;
    oldTop->position = _gameView->getTopCardAnchor();
    oldTop->isRemoved = false;

    if (record.fromZone == CZT_PLAYFIELD)
    {
        for (const int belowId : _blocksBelow[movedCard->cardId])
        {
            _blockerCount[belowId] += 1;
        }
    }

    _gameModel.topCardId = oldTop->cardId;
    _refreshPlayfieldFaceState();
}

void GameController::_finishUndoAnimation(CardModel*)
{
    _relayoutReserveCards();
    _refreshPlayfieldFaceState();
    _refreshAllCards();
    _isAnimating = false;
}

void GameController::_buildCoverageGraph()
{
    _blockerCount.clear();
    _blocksBelow.clear();

    std::vector<CardModel*> playfield;
    for (auto& card : _gameModel.cards)
    {
        if (card.zone == CZT_PLAYFIELD)
        {
            playfield.push_back(&card);
            _blockerCount[card.cardId] = 0;
        }
    }

    for (size_t i = 0; i < playfield.size(); ++i)
    {
        for (size_t j = 0; j < playfield.size(); ++j)
        {
            if (i == j)
            {
                continue;
            }
            auto* upper = playfield[i];
            auto* lower = playfield[j];
            if (upper->position.y <= lower->position.y || !isOverlap(upper->position, lower->position))
            {
                continue;
            }
            _blocksBelow[upper->cardId].push_back(lower->cardId);
            _blockerCount[lower->cardId] += 1;
        }
    }
}

void GameController::_refreshPlayfieldFaceState()
{
    for (auto& card : _gameModel.cards)
    {
        if (card.zone == CZT_PLAYFIELD && !card.isRemoved)
        {
            card.isFaceUp = _blockerCount[card.cardId] <= 0;
            continue;
        }
        card.isFaceUp = true;
    }
}

void GameController::_relayoutReserveCards()
{
    std::vector<CardModel*> reserve;
    for (auto& card : _gameModel.cards)
    {
        if (!card.isRemoved && card.zone == CZT_STACK_RESERVE)
        {
            reserve.push_back(&card);
        }
    }

    std::sort(reserve.begin(), reserve.end(), [](const CardModel* a, const CardModel* b) {
        return a->reserveOrder < b->reserveOrder;
    });

    for (int i = 0; i < static_cast<int>(reserve.size()); ++i)
    {
        reserve[i]->reserveOrder = i;
        reserve[i]->position = Vec2(_gameView->getReserveStart().x + _gameView->getReserveXStep() * i, _gameView->getReserveStart().y);
        _gameView->syncCard(*reserve[i]);
    }
}

void GameController::_refreshAllCards()
{
    for (const auto& card : _gameModel.cards)
    {
        _gameView->syncCard(card);
    }
}
