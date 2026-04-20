#ifndef __COMMAND_H__
#define __COMMAND_H__

#include "Card.h"
#include <string>

class GameData;

class Command
{
public:
    virtual ~Command() {}
    virtual bool execute() = 0;
    virtual bool undo() = 0;
    virtual std::string getDescription() const = 0;
    virtual std::string getType() const = 0;
};

class FlipCardCommand : public Command
{
public:
    FlipCardCommand(GameData* gameData, int cardIndex, int previousScore = 0, int previousCombo = 0);
    ~FlipCardCommand() override;
    bool execute() override;
    bool undo() override;
    std::string getDescription() const override;
    std::string getType() const override { return "FlipCard"; }
    int getOriginalIndex() const { return _cardIndex; }
    
private:
    GameData* _gameData;
    int _cardIndex;
    Card _previousTopCard;
    int _previousScore;
    int _previousCombo;
    bool _executed;
};

class MatchCardCommand : public Command
{
public:
    MatchCardCommand(GameData* gameData, int tableauIndex, 
                     int previousScore = 0, int previousCombo = 0,
                     int earnedScore = 0, bool isJokerMatch = false);
    ~MatchCardCommand() override;
    bool execute() override;
    bool undo() override;
    std::string getDescription() const override;
    std::string getType() const override { return "MatchCard"; }
    int getTableauIndex() const { return _tableauIndex; }
    
private:
    GameData* _gameData;
    int _tableauIndex;
    Card _matchedCard;
    Card _previousTopCard;
    int _previousScore;
    int _previousCombo;
    int _earnedScore;
    bool _isJokerMatch;
    bool _executed;
};

#endif
