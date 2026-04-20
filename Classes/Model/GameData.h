#ifndef __GAME_DATA_H__
#define __GAME_DATA_H__

#include "Card.h"
#include <vector>
#include <functional>

class GameData
{
public:
    static constexpr int BASE_SCORE = 10;
    static constexpr int JOKER_MULTIPLIER = 2;
    
    GameData();
    ~GameData();
    
    void initialize();
    
    const std::vector<Card>& getTableauCards() const { return _tableauCards; }
    Card& getTableauCard(int index);
    const Card& getTableauCard(int index) const;
    int getTableauCardCount() const { return static_cast<int>(_tableauCards.size()); }
    
    const std::vector<Card>& getHandPile() const { return _handPile; }
    int getHandPileCount() const { return static_cast<int>(_handPile.size()); }
    
    const Card* getHandTopCard() const;
    Card* getHandTopCard();
    
    bool flipHandCard(int index);
    bool canFlipHandCard(int index) const;
    bool restoreFlippedCard(int originalIndex);
    bool canMatchTableauCard(int tableauIndex) const;
    bool matchTableauCard(int tableauIndex);
    void removeTableauCard(int index);
    void setHandTopCard(const Card& card);
    void restoreTableauCard(int index, const Card& card);
    
    int getScore() const { return _score; }
    void setScore(int score) { _score = score; }
    void addScore(int points);
    int calculateMatchScore(int tableauIndex) const;
    bool wasLastMatchWithJoker() const { return _lastMatchWithJoker; }
    void setLastMatchWithJoker(bool value) { _lastMatchWithJoker = value; }
    int getCombo() const { return _combo; }
    void setCombo(int combo) { _combo = combo; }
    void incrementCombo() { _combo++; }
    void resetCombo() { _combo = 0; }

private:
    void createDeck();
    void shuffleDeck(std::vector<Card>& deck);
    
    std::vector<Card> _tableauCards;
    std::vector<Card> _handPile;
    int _lastMatchedTableauIndex;
    int _score;
    int _combo;
    bool _lastMatchWithJoker;
};

#endif
