#ifndef __GAME_DATA_H__
#define __GAME_DATA_H__

#include "Card.h"
#include <vector>
#include <functional>

class GameData
{
public:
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
    bool canMatchTableauCard(int tableauIndex) const;
    bool matchTableauCard(int tableauIndex);
    void removeTableauCard(int index);
    void setHandTopCard(const Card& card);
    void restoreTableauCard(int index, const Card& card);

private:
    void createDeck();
    void shuffleDeck(std::vector<Card>& deck);
    
    std::vector<Card> _tableauCards;
    std::vector<Card> _handPile;
    int _lastMatchedTableauIndex;
};

#endif
