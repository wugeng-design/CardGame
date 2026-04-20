#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"
#include "ui/CocosGUI.h"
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
    
    void updateTableauCards(const std::vector<Card>& cards);
    void updateHandPileCards(const std::vector<Card>& cards, int topIndex);
    void updateHandTopCard(const Card* card);
    
    void moveCardToHandTop(CardView* cardView, std::function<void()> onComplete = nullptr);
    CardView* getTableauCardView(int index);
    CardView* getHandCardViewByGlobalIndex(int globalIndex);
    int getHandDisplayIndexByGlobalIndex(int globalIndex) const;
    void updateUndoButton(bool canUndo);
    cocos2d::Vec2 getTableauCardPosition(int index) const;
    cocos2d::Vec2 getHandTopCardPosition() const;
    cocos2d::Vec2 getHandCardPosition(int index) const;
    void clearAllCards();
    
    void updateScore(int score);
    void updateCombo(int combo);
    void showScorePopup(int points, bool isJokerBonus);
    
private:
    GameView();
    ~GameView();
    void createBackground();
    void createUndoButton();
    void createScoreLabels();
    void createTableauArea();
    void createHandPileArea();
    void onTableauCardClicked(CardView* cardView);
    void onHandCardClicked(CardView* cardView);
    void onUndoButtonClicked(cocos2d::Ref* sender);
    
    static constexpr float DESIGN_WIDTH = 1080.0f;
    static constexpr float DESIGN_HEIGHT = 2080.0f;
    static constexpr float TABLEAU_HEIGHT = 900.0f;
    static constexpr float HAND_PILE_HEIGHT = 400.0f;
    static constexpr float CARD_WIDTH = 120.0f;
    static constexpr float CARD_HEIGHT = 168.0f;
    static constexpr int HAND_CARDS_DISPLAY = 5;
    static constexpr float TABLEAU_TOP_MARGIN = 150.0f;
    static constexpr float HAND_BOTTOM_MARGIN = 100.0f;
    
    cocos2d::Node* _tableauArea;
    cocos2d::Node* _handPileArea;
    std::vector<CardView*> _tableauCardViews;
    std::vector<CardView*> _handCardViews;
    CardView* _handTopCardView;
    cocos2d::ui::Button* _undoButton;
    
    cocos2d::Label* _scoreLabel;
    cocos2d::Label* _comboLabel;
    
    TableauCardClickCallback _tableauCardClickCallback;
    HandCardClickCallback _handCardClickCallback;
    UndoCallback _undoCallback;
};

#endif
