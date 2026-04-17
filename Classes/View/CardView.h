#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
#include "Card.h"
#include <functional>

class CardView : public cocos2d::Node
{
public:
    using ClickCallback = std::function<void(CardView*)>;
    static const std::string SUIT_IMAGE_PATH;
    
    static CardView* create(const Card& card, float width, float height);
    static CardView* create(float width, float height);
    
    virtual bool init() override;
    
    void setCard(const Card& card);
    const Card& getCard() const { return _card; }
    void setCardSize(float width, float height);
    void updateDisplay();
    void setClickCallback(ClickCallback callback) { _clickCallback = callback; }
    void setIndex(int index) { _index = index; }
    int getIndex() const { return _index; }
    void setHighlighted(bool highlighted);
    void setDisabled(bool disabled);
    void moveTo(const cocos2d::Vec2& targetPos, float duration = 0.3f, std::function<void()> onComplete = nullptr);
    
    static void setUseImageSuit(bool useImage) { s_useImageSuit = useImage; }
    
protected:
    CardView();
    virtual ~CardView();
    void setupUI();
    void setupTouchListener();
    void updateSuitDisplay();
    std::string getSuitImagePath(Suit suit) const;
    
private:
    Card _card;
    float _cardWidth, _cardHeight;
    int _index;
    bool _highlighted, _disabled;
    cocos2d::Sprite* _background;
    cocos2d::Sprite* _cardFrame;
    cocos2d::Label* _rankLabel;
    cocos2d::Label* _suitLabel;
    cocos2d::Sprite* _suitSprite;
    ClickCallback _clickCallback;
    cocos2d::Vec2 _targetPosition;
    static bool s_useImageSuit;
};

#endif
