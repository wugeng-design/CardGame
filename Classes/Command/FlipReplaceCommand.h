#ifndef __FLIP_REPLACE_COMMAND_H__
#define __FLIP_REPLACE_COMMAND_H__

#include "Command.h"
#include "Card.h"

/**
 * @brief 翻牌替换命令
 *
 * 实现需求1：点击手牌区的牌，替换顶部牌
 *
 * 执行：将指定索引的手牌移到顶部
 * 撤销：将顶部牌移回原索引位置
 */
class FlipReplaceCommand : public Command
{
public:
    /**
     * @brief 构造函数
     * @param handPile 手牌堆数据指针
     * @param sourceIndex 要翻到顶部的牌索引
     */
    FlipReplaceCommand(std::vector<Card>* handPile, int sourceIndex);
    ~FlipReplaceCommand() override;
    
    bool execute() override;
    bool undo() override;
    std::string getDescription() const override;
    std::string getType() const override { return "FlipReplace"; }
    
    // 获取源索引（用于视图动画）
    int getSourceIndex() const { return _sourceIndex; }
    // 获取源卡牌（用于视图动画）
    const Card& getSourceCard() const { return _sourceCard; }
    // 获取之前的顶部牌（用于视图动画）
    const Card& getPreviousTopCard() const { return _previousTopCard; }

private:
    std::vector<Card>* _handPile;
    int _sourceIndex;
    Card _sourceCard;          // 被移动的牌
    Card _previousTopCard;     // 之前的顶部牌
    int _previousTopIndex;     // 之前顶部牌在手牌中的实际索引
    bool _executed;
};

#endif // __FLIP_REPLACE_COMMAND_H__
