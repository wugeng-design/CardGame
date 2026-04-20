#include "Command.h"
#include "GameData.h"
#include <sstream>

// ==================== FlipCardCommand ====================

FlipCardCommand::FlipCardCommand(GameData* gameData, int cardIndex, int previousScore, int previousCombo)
    : _gameData(gameData), _cardIndex(cardIndex), _previousTopCard(Suit::SPADES, 1)
    , _previousScore(previousScore), _previousCombo(previousCombo), _executed(false) {}

FlipCardCommand::~FlipCardCommand() {}

bool FlipCardCommand::execute()
{
    if (_executed) return false;
    const Card* topCard = _gameData->getHandTopCard();
    if (topCard) _previousTopCard = *topCard;
    if (_gameData->flipHandCard(_cardIndex)) {
        _executed = true;
        return true;
    }
    return false;
}

bool FlipCardCommand::undo()
{
    if (!_executed) return false;
    if (_gameData->restoreFlippedCard(_cardIndex)) {
        _gameData->setScore(_previousScore);
        _gameData->setCombo(_previousCombo);
        _executed = false;
        return true;
    }
    return false;
}

std::string FlipCardCommand::getDescription() const
{
    std::ostringstream oss;
    oss << "翻牌：将手牌区第 " << _cardIndex << " 张牌翻到顶部";
    return oss.str();
}

// ==================== MatchCardCommand ====================

MatchCardCommand::MatchCardCommand(GameData* gameData, int tableauIndex, 
                                     int previousScore, int previousCombo,
                                     int earnedScore, bool isJokerMatch)
    : _gameData(gameData), _tableauIndex(tableauIndex), _matchedCard(Suit::SPADES, 1)
    , _previousTopCard(Suit::SPADES, 1), _previousScore(previousScore)
    , _previousCombo(previousCombo), _earnedScore(earnedScore)
    , _isJokerMatch(isJokerMatch), _executed(false) {}

MatchCardCommand::~MatchCardCommand() {}

bool MatchCardCommand::execute()
{
    if (_executed) return false;
    const Card* topCard = _gameData->getHandTopCard();
    if (topCard) _previousTopCard = *topCard;
    _matchedCard = _gameData->getTableauCard(_tableauIndex);
    if (_gameData->matchTableauCard(_tableauIndex)) {
        _executed = true;
        return true;
    }
    return false;
}

bool MatchCardCommand::undo()
{
    if (!_executed) return false;
    _gameData->restoreTableauCard(_tableauIndex, _matchedCard);
    _gameData->setHandTopCard(_previousTopCard);
    _gameData->setScore(_previousScore);
    _gameData->setCombo(_previousCombo);
    _executed = false;
    return true;
}

std::string MatchCardCommand::getDescription() const
{
    std::ostringstream oss;
    oss << "匹配：桌面第 " << _tableauIndex << " 张牌 " << _matchedCard.getDisplayText();
    if (_isJokerMatch) {
        oss << " (大小王翻倍 +" << _earnedScore << "分)";
    } else {
        oss << " (+" << _earnedScore << "分)";
    }
    return oss.str();
}
