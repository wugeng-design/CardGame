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

enum class CardType
{
    NORMAL,     // 普通牌
    JOKER_RED,  // 大王（红色）
    JOKER_BLACK // 小王（黑色）
};

class Card
{
public:
    Card();
    Card(Suit suit, int rank);
    Card(CardType type);
    ~Card();

    Suit getSuit() const { return _suit; }
    int getRank() const { return _rank; }
    CardType getType() const { return _type; }
    bool isJoker() const { return _type != CardType::NORMAL; }
    bool isRedJoker() const { return _type == CardType::JOKER_RED; }
    bool isBlackJoker() const { return _type == CardType::JOKER_BLACK; }
    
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
    CardType _type;
};

#endif
