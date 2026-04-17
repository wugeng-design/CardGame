#include "Card.h"

USING_NS_CC;

Card::Card() : _suit(Suit::SPADES), _rank(1) {}

Card::Card(Suit suit, int rank) : _suit(suit), _rank(rank) {}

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
    return getSuitSymbol() + getRankDisplayText(_rank);
}

Color3B Card::getColor() const
{
    if (_suit == Suit::HEARTS || _suit == Suit::DIAMONDS)
        return Color3B(220, 50, 50);
    return Color3B(30, 30, 30);
}

bool Card::canMatchWith(const Card& other) const
{
    int diff = std::abs(_rank - other.getRank());
    return diff == 1;
}

bool Card::operator==(const Card& other) const
{
    return _suit == other._suit && _rank == other._rank;
}

bool Card::operator!=(const Card& other) const
{
    return !(*this == other);
}
