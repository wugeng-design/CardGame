#ifndef __ANIMATION_MANAGER_H__
#define __ANIMATION_MANAGER_H__

#include "cocos2d.h"
#include <functional>
#include <queue>

// 前向声明
class CardView;
class Card;

/**
 * @brief 动画管理器
 *
 * 管理卡牌移动动画，支持队列化执行
 */
class AnimationManager
{
public:
    using AnimationCallback = std::function<void()>;
    
    static AnimationManager* getInstance();
    
    // 执行卡牌移动动画
    void moveCard(CardView* cardView, const cocos2d::Vec2& targetPos,
                  float duration, AnimationCallback onComplete = nullptr);
    
    // 执行翻牌动画
    void flipCard(CardView* cardView, const Card& newCard,
                  float duration, AnimationCallback onComplete = nullptr);
    
    // 是否有动画正在执行
    bool isAnimating() const { return _animating; }
    
    // 设置动画状态
    void setAnimating(bool animating) { _animating = animating; }

private:
    AnimationManager();
    ~AnimationManager();
    
    bool _animating;
};

#endif // __ANIMATION_MANAGER_H__
