#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include <unordered_map>
#include <vector>
#include "models/GameModel.h"
#include "managers/UndoManager.h"
#include "views/GameView.h"

/**
 * Coordinates game interactions between model and view.
 */
class GameController
{
public:
    GameController();

    /** Build game model, bind callbacks, initialize view. */
    bool init(GameView* gameView);

    /** Handle a card click from view layer. */
    void onCardClicked(int cardId);

    /** Handle undo button click. */
    void onUndoClicked();

private:
    bool _tryMatchPlayfieldCard(CardModel* clickedCard);
    bool _tryReplaceTopWithReserveCard(CardModel* reserveCard);

    bool _hasAnyMatchablePlayfieldCard() const;
    bool _isTopReserveCard(int cardId) const;

    void _applyUndoModelState(const UndoRecord& record, CardModel* movedCard, CardModel* oldTop);
    void _finishUndoAnimation(CardModel* movedCard);

    void _buildCoverageGraph();
    void _refreshPlayfieldFaceState();
    void _relayoutReserveCards();
    void _refreshAllCards();

    /** Runtime game data model. */
    GameModel _gameModel;

    /** Undo record stack manager. */
    UndoManager _undoManager;

    /** Bound gameplay view instance. */
    GameView* _gameView = nullptr;

    /** Prevent concurrent actions during animations. */
    bool _isAnimating = false;

    /** Remaining blocker count for each playfield card. */
    std::unordered_map<int, int> _blockerCount;

    /** For one upper card id, which card ids are blocked beneath it. */
    std::unordered_map<int, std::vector<int>> _blocksBelow;
};

#endif
