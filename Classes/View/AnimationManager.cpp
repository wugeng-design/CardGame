#include "AnimationManager.h"
#include "CardView.h"
#include "Card.h"

USING_NS_CC;

AnimationManager* AnimationManager::getInstance()
{
    static AnimationManager instance;
    return &instance;
}

AnimationManager::AnimationManager() : _animating(false)
{
}

AnimationManager::~AnimationManager()
{
}

void AnimationManager::moveCard(CardView* cardView, const Vec2& targetPos,
                                 float duration, AnimationCallback onComplete)
{
    if (cardView == nullptr)
    {
        if (onComplete) onComplete();
        return;
    }
    
    _animating = true;
    
    auto moveAction = MoveTo::create(duration, targetPos);
    auto callback = CallFunc::create([this, onComplete]() {
        _animating = false;
        if (onComplete) onComplete();
    });
    
    auto sequence = Sequence::create(moveAction, callback, nullptr);
    cardView->runAction(sequence);
}

void AnimationManager::flipCard(CardView* cardView, const Card& newCard,
                                 float duration, AnimationCallback onComplete)
{
    if (cardView == nullptr)
    {
        if (onComplete) onComplete();
        return;
    }
    
    _animating = true;
    
    // 翻牌动画：缩放X -> 更换卡牌 -> 恢复缩放
    float halfDuration = duration / 2.0f;
    
    auto scaleDown = ScaleTo::create(halfDuration, 0.0f, 1.0f);
    auto updateCard = CallFunc::create([cardView, newCard]() {
        cardView->setCard(newCard);
        cardView->updateDisplay();
    });
    auto scaleUp = ScaleTo::create(halfDuration, 1.0f, 1.0f);
    auto callback = CallFunc::create([this, onComplete]() {
        _animating = false;
        if (onComplete) onComplete();
    });
    
    auto sequence = Sequence::create(scaleDown, updateCard, scaleUp, callback, nullptr);
    cardView->runAction(sequence);
}
