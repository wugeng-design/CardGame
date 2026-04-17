#include "FlipReplaceCommand.h"
#include <sstream>

FlipReplaceCommand::FlipReplaceCommand(std::vector<Card>* handPile, int sourceIndex)
    : _handPile(handPile)
    , _sourceIndex(sourceIndex)
    , _sourceCard(Suit::SPADES, 1)
    , _previousTopCard(Suit::SPADES, 1)
    , _previousTopIndex(-1)
    , _executed(false)
{
}

FlipReplaceCommand::~FlipReplaceCommand()
{
}

bool FlipReplaceCommand::execute()
{
    if (_executed || _handPile == nullptr)
    {
        return false;
    }
    
    // 检查索引有效性
    if (_sourceIndex < 0 || _sourceIndex >= static_cast<int>(_handPile->size()) - 1)
    {
        return false;  // 不能翻顶部牌自己
    }
    
    // 保存状态
    _sourceCard = (*_handPile)[_sourceIndex];
    _previousTopCard = _handPile->back();
    _previousTopIndex = static_cast<int>(_handPile->size()) - 1;
    
    // 执行翻牌：将指定位置的牌移到顶部
    Card card = (*_handPile)[_sourceIndex];
    _handPile->erase(_handPile->begin() + _sourceIndex);
    _handPile->push_back(card);
    
    _executed = true;
    return true;
}

bool FlipReplaceCommand::undo()
{
    if (!_executed || _handPile == nullptr)
    {
        return false;
    }
    
    // 撤销：将顶部牌移回原位置
    Card topCard = _handPile->back();
    _handPile->pop_back();
    
    // 插入到原位置（注意：索引可能需要调整）
    int insertIndex = _sourceIndex;
    if (insertIndex > static_cast<int>(_handPile->size()))
    {
        insertIndex = static_cast<int>(_handPile->size());
    }
    _handPile->insert(_handPile->begin() + insertIndex, topCard);
    
    _executed = false;
    return true;
}

std::string FlipReplaceCommand::getDescription() const
{
    std::ostringstream oss;
    oss << "翻牌替换：将手牌区第 " << _sourceIndex << " 张牌 "
        << _sourceCard.getDisplayText() << " 翻到顶部";
    return oss.str();
}

