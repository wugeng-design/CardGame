#include "Card.h"

USING_NS_CC;

Card::Card() : _suit(Suit::SPADES), _rank(1), _type(CardType::NORMAL) {}

Card::Card(Suit suit, int rank) : _suit(suit), _rank(rank), _type(CardType::NORMAL) {}

Card::Card(CardType type) : _suit(Suit::SPADES), _rank(0), _type(type) {}

Card::~Card() {}

std::string Card::getSuitSymbol() const
{
    switch (_suit)
    {
    case Suit::HEARTS:   return "♥";
    case Suit::DIAMONDS: return "♦";
    case Suit::CLUBS:    return "♣";
    case Suit::SPADES:   return "♠";
    default:             return "?";
    }
}

std::string Card::getSuitName() const
{
    switch (_suit)
    {
    case Suit::HEARTS:   return "Hearts";
    case Suit::DIAMONDS: return "Diamonds";
    case Suit::CLUBS:    return "Clubs";
    case Suit::SPADES:   return "Spades";
    default:             return "Unknown";
    }
}

std::string Card::getRankDisplayText(int rank)
{
    switch (rank)
    {
    case 1:  return "A";
    case 11: return "J";
    case 12: return "Q";
    case 13: return "K";
    default: return std::to_string(rank);
    }
}

std::string Card::getDisplayText() const
{
    if (_type == CardType::JOKER_RED)
        return "大王";
    if (_type == CardType::JOKER_BLACK)
        return "小王";
    return getSuitSymbol() + getRankDisplayText(_rank);
}

Color3B Card::getColor() const
{
    if (_type == CardType::JOKER_RED)
        return Color3B(255, 100, 100);
    if (_type == CardType::JOKER_BLACK)
        return Color3B(100, 100, 100);
    if (_suit == Suit::HEARTS || _suit == Suit::DIAMONDS)
        return Color3B(220, 50, 50);
    return Color3B(30, 30, 30);
}

bool Card::canMatchWith(const Card& other) const
{
    if (isJoker() || other.isJoker())
        return true;
    
    int rank1 = _rank;
    int rank2 = other.getRank();
    int diff = std::abs(rank1 - rank2);
    
    if (diff == 1)
        return true;
    
    if ((rank1 == 1 && rank2 == 13) || (rank1 == 13 && rank2 == 1))
        return true;
    
    return false;
}

bool Card::operator==(const Card& other) const
{
    return _suit == other._suit && _rank == other._rank;
}

bool Card::operator!=(const Card& other) const
{
    return !(*this == other);
}
