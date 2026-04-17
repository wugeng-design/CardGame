#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"
#include "CardView.h"
#include <vector>
#include <functional>

class Card;

class GameView : public cocos2d::Node
{
public:
    using TableauCardClickCallback = std::function<void(int)>;
    using HandCardClickCallback = std::function<void(int)>;
    using UndoCallback = std::function<void()>;
    
    static GameView* create();
    virtual bool init() override;
    
    void setupLayout();
    void setTableauCardClickCallback(TableauCardClickCallback cb) { _tableauCardClickCallback = cb; }
    void setHandCardClickCallback(HandCardClickCallback cb) { _handCardClickCallback = cb; }
    void setUndoCallback(UndoCallback cb) { _undoCallback = cb; }
    
    // 更新桌面牌显示
    void updateTableauCards(const std::vector<Card>& cards);
    // 更新手牌堆显示（需求1：显示所有手牌）
    void updateHandPileCards(const std::vector<Card>& cards, int topIndex);
    // 更新顶部牌显示
    void updateHandTopCard(const Card* card);
    
    void moveCardToHandTop(CardView* cardView, std::function<void()> onComplete = nullptr);
    CardView* getTableauCardView(int index);
    void updateUndoButton(bool canUndo);
    cocos2d::Vec2 getTableauCardPosition(int index) const;
    cocos2d::Vec2 getHandTopCardPosition() const;
    cocos2d::Vec2 getHandCardPosition(int index) const;
    void clearAllCards();
    
private:
    GameView();
    ~GameView();
    void createBackground();
    void createUndoButton();
    void createTableauArea();
    void createHandPileArea();
    void onTableauCardClicked(CardView* cardView);
    void onHandCardClicked(CardView* cardView);
    void onUndoButtonClicked(cocos2d::Ref* sender);
    
    static constexpr float DESIGN_WIDTH = 1080.0f;
    static constexpr float DESIGN_HEIGHT = 2080.0f;
    static constexpr float TABLEAU_HEIGHT = 1500.0f;
    static constexpr float HAND_PILE_HEIGHT = 580.0f;
    static constexpr float CARD_WIDTH = 120.0f;
    static constexpr float CARD_HEIGHT = 168.0f;
    static constexpr int HAND_CARDS_DISPLAY = 5;  // 手牌区显示的牌数量
    
    cocos2d::Node* _tableauArea;
    cocos2d::Node* _handPileArea;
    std::vector<CardView*> _tableauCardViews;
    std::vector<CardView*> _handCardViews;  // 手牌区显示的牌
    CardView* _handTopCardView;
    cocos2d::ui::Button* _undoButton;
    TableauCardClickCallback _tableauCardClickCallback;
    HandCardClickCallback _handCardClickCallback;
    UndoCallback _undoCallback;
};

#endif
