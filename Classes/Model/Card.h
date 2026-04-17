#ifndef __CARD_H__
#define __CARD_H__

#include "cocos2d.h"
#include <string>

enum class Suit
{
    HEARTS,     // 红桃 ♥
    DIAMONDS,   // 方块 ♦
    CLUBS,      // 梅花 ♣
    SPADES      // 黑桃 ♠
};

class Card
{
public:
    Card();
    Card(Suit suit, int rank);
    ~Card();

    Suit getSuit() const { return _suit; }
    int getRank() const { return _rank; }
    
    std::string getSuitSymbol() const;
    std::string getSuitName() const;
    std::string getDisplayText() const;
    cocos2d::Color3B getColor() const;
    bool canMatchWith(const Card& other) const;
    static std::string getRankDisplayText(int rank);
    
    bool operator==(const Card& other) const;
    bool operator!=(const Card& other) const;

private:
    Suit _suit;
    int _rank;  // 1-13: A=1, J=11, Q=12, K=13
};

#endif
