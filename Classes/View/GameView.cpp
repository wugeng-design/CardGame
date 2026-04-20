#include "GameView.h"
#include "ui/CocosGUI.h"

USING_NS_CC;
using namespace ui;

constexpr float GameView::DESIGN_WIDTH;
constexpr float GameView::DESIGN_HEIGHT;
constexpr float GameView::TABLEAU_HEIGHT;
constexpr float GameView::HAND_PILE_HEIGHT;
constexpr float GameView::CARD_WIDTH;
constexpr float GameView::CARD_HEIGHT;
constexpr int GameView::HAND_CARDS_DISPLAY;

GameView::GameView() 
    : _tableauArea(nullptr), _handPileArea(nullptr)
    , _handTopCardView(nullptr), _undoButton(nullptr), _undoButtonBg(nullptr)
    , _scoreLabel(nullptr), _comboLabel(nullptr)
{}

GameView::~GameView() {}

GameView* GameView::create()
{
    GameView* v = new GameView();
    if (v && v->init()) { v->autorelease(); return v; }
    CC_SAFE_DELETE(v);
    return nullptr;
}

bool GameView::init()
{
    if (!Node::init()) return false;
    setupLayout();
    return true;
}

void GameView::setupLayout()
{
    createBackground();
    createScoreLabels();
    createTableauArea();
    createHandPileArea();
    createUndoButton();
}

void GameView::createScoreLabels()
{
    _scoreLabel = Label::createWithSystemFont("分数: 0", "Arial", 48);
    if (_scoreLabel) {
        _scoreLabel->setPosition(Vec2(120, DESIGN_HEIGHT - 80));
        _scoreLabel->setAnchorPoint(Vec2(0, 0.5f));
        _scoreLabel->setColor(Color3B::WHITE);
        addChild(_scoreLabel, 10);
    }
    
    _comboLabel = Label::createWithSystemFont("", "Arial", 36);
    if (_comboLabel) {
        _comboLabel->setPosition(Vec2(120, DESIGN_HEIGHT - 140));
        _comboLabel->setAnchorPoint(Vec2(0, 0.5f));
        _comboLabel->setColor(Color3B(255, 215, 0));
        _comboLabel->setVisible(false);
        addChild(_comboLabel, 10);
    }
}

void GameView::updateScore(int score)
{
    if (_scoreLabel) {
        _scoreLabel->setString("分数: " + std::to_string(score));
    }
}

void GameView::updateCombo(int combo)
{
    if (_comboLabel) {
        if (combo > 0) {
            _comboLabel->setString("连击: " + std::to_string(combo));
            _comboLabel->setVisible(true);
        } else {
            _comboLabel->setVisible(false);
        }
    }
}

void GameView::showScorePopup(int points, bool isJokerBonus)
{
    std::string text = "+" + std::to_string(points);
    if (isJokerBonus) {
        text += " (大小王翻倍!)";
    }
    
    auto popup = Label::createWithSystemFont(text, "Arial", 42);
    if (popup) {
        popup->setPosition(Vec2(DESIGN_WIDTH / 2, DESIGN_HEIGHT / 2));
        popup->setColor(isJokerBonus ? Color3B(255, 215, 0) : Color3B::WHITE);
        popup->setScale(0.5f);
        addChild(popup, 100);
        
        auto scaleUp = ScaleTo::create(0.2f, 1.5f);
        auto scaleDown = ScaleTo::create(0.1f, 1.2f);
        auto fadeOut = FadeOut::create(0.5f);
        auto moveUp = MoveBy::create(0.8f, Vec2(0, 100));
        
        auto spawn = Spawn::create(moveUp, fadeOut, nullptr);
        auto sequence = Sequence::create(scaleUp, scaleDown, spawn, RemoveSelf::create(), nullptr);
        
        popup->runAction(sequence);
    }
}

void GameView::createBackground()
{
    auto bg = Sprite::create();
    bg->setTextureRect(Rect(0, 0, DESIGN_WIDTH, DESIGN_HEIGHT));
    bg->setColor(Color3B(34, 85, 51));
    bg->setPosition(Vec2(DESIGN_WIDTH/2, DESIGN_HEIGHT/2));
    addChild(bg, -1);
}

void GameView::createTableauArea()
{
    _tableauArea = Node::create();
    _tableauArea->setPosition(Vec2(DESIGN_WIDTH/2, DESIGN_HEIGHT - TABLEAU_TOP_MARGIN - TABLEAU_HEIGHT/2));
    addChild(_tableauArea, 1);
}

void GameView::createHandPileArea()
{
    _handPileArea = Node::create();
    float tableauBottom = DESIGN_HEIGHT - TABLEAU_TOP_MARGIN - TABLEAU_HEIGHT;
    float spacing = 80.0f;
    float handPileCenter = tableauBottom - spacing - HAND_PILE_HEIGHT/2;
    _handPileArea->setPosition(Vec2(DESIGN_WIDTH/2, handPileCenter));
    addChild(_handPileArea, 2);
}

void GameView::createUndoButton()
{
    // 使用普通按钮，设置透明背景，通过颜色来显示
    _undoButton = Button::create();
    if (_undoButton) {
        _undoButton->setTitleText("回退");
        _undoButton->setTitleFontSize(30); // 减小字体大小
        _undoButton->setContentSize(Size(100, 140)); // 匹配新的卡牌大小
        _undoButton->setTitleColor(Color3B(0, 0, 0));
        
        // 创建一个背景精灵
        _undoButtonBg = LayerColor::create(Color4B(220, 220, 220, 255), 100, 140);
        _undoButtonBg->setPosition(Vec2(-50, -70)); // 相对于按钮中心的偏移
        _undoButton->addChild(_undoButtonBg, -1);
        
        // 计算位置：手牌区右侧，间隔50px
        float tableauBottom = DESIGN_HEIGHT - TABLEAU_TOP_MARGIN - TABLEAU_HEIGHT;
        float spacing = 80.0f;
        float handPileCenter = tableauBottom - spacing - HAND_PILE_HEIGHT/2;
        
        // 计算手牌区最右侧位置
        float handPileRight = DESIGN_WIDTH/2 + (HAND_CARDS_DISPLAY - 1) * (CARD_WIDTH + 5) + CARD_WIDTH/2;
        // 回退按钮位置：手牌区右侧 + 50px间隔 + 按钮半宽
        float buttonX = handPileRight + 50 + 50; // 50px间隔 + 按钮半宽(50)
        
        _undoButton->setPosition(Vec2(buttonX, handPileCenter));
        _undoButton->addClickEventListener(CC_CALLBACK_1(GameView::onUndoButtonClicked, this));
        addChild(_undoButton, 10);
    }
    updateUndoButton(false);
}

void GameView::onUndoButtonClicked(Ref*) { if (_undoCallback) _undoCallback(); }

void GameView::updateUndoButton(bool can)
{
    if (_undoButton) {
        _undoButton->setEnabled(can);
        _undoButton->setTitleColor(can ? Color3B(0, 0, 0) : Color3B(128,128,128));
        if (_undoButtonBg) {
            _undoButtonBg->setColor(can ? Color3B(220, 220, 220) : Color3B(200, 200, 200));
        }
    }
}

Vec2 GameView::getTableauCardPosition(int index) const
{
    int col = index % 7;
    int row = index / 7;
    float x = -DESIGN_WIDTH/2 + CARD_WIDTH/2 + 20 + col * (CARD_WIDTH + 10);
    float y = TABLEAU_HEIGHT/2 - CARD_HEIGHT/2 - 20 - row * (CARD_HEIGHT * 0.3f);
    return Vec2(x, y);
}

// 手牌区顶部牌位置（最右侧）
Vec2 GameView::getHandTopCardPosition() const 
{ 
    // 顶部牌在手牌区的最右侧
    float offset = (HAND_CARDS_DISPLAY - 1) * (CARD_WIDTH + 5);
    return Vec2(offset, 0); 
}

// 手牌区指定索引的牌位置
Vec2 GameView::getHandCardPosition(int index) const
{
    if (index < 0) return getHandTopCardPosition();
    float x = index * (CARD_WIDTH + 5);
    return Vec2(x, 0);
}

void GameView::updateTableauCards(const std::vector<Card>& cards)
{
    for (auto v : _tableauCardViews) if (v) v->removeFromParent();
    _tableauCardViews.clear();
    
    for (int i = 0; i < (int)cards.size(); ++i) {
        auto cv = CardView::create(cards[i], CARD_WIDTH, CARD_HEIGHT);
        if (cv) {
            cv->setIndex(i);
            cv->setPosition(getTableauCardPosition(i));
            cv->setClickCallback([this](CardView* v) { onTableauCardClicked(v); });
            _tableauArea->addChild(cv, i);
            _tableauCardViews.push_back(cv);
        }
    }
}

// 需求1：更新手牌堆显示
void GameView::updateHandPileCards(const std::vector<Card>& cards, int topIndex)
{
    // 清理旧的手牌视图
    for (auto v : _handCardViews) if (v) v->removeFromParent();
    _handCardViews.clear();
    
    // 计算要显示的牌的起始索引
    int totalCards = (int)cards.size();
    if (totalCards == 0) return;
    
    // 显示最后HAND_CARDS_DISPLAY张牌
    int startIndex = std::max(0, totalCards - HAND_CARDS_DISPLAY);
    int displayCount = std::min(HAND_CARDS_DISPLAY, totalCards);
    
    for (int i = 0; i < displayCount; ++i) {
        int cardIndex = startIndex + i;
        if (cardIndex >= totalCards) break;
        
        const Card& card = cards[cardIndex];
        auto cv = CardView::create(card, CARD_WIDTH, CARD_HEIGHT);
        if (cv) {
            cv->setIndex(cardIndex);
            cv->setPosition(getHandCardPosition(i));
            // 标记是否为顶部牌
            if (cardIndex == totalCards - 1) {
                cv->setHighlighted(true);
            }
            // 点击回调
            cv->setClickCallback([this](CardView* v) { onHandCardClicked(v); });
            _handPileArea->addChild(cv, i);
            _handCardViews.push_back(cv);
        }
    }
}

void GameView::updateHandTopCard(const Card* card)
{
    if (!card) { 
        if (_handTopCardView) _handTopCardView->setVisible(false); 
        return; 
    }
    if (!_handTopCardView) {
        _handTopCardView = CardView::create(*card, CARD_WIDTH, CARD_HEIGHT);
        _handTopCardView->setPosition(getHandTopCardPosition());
        _handPileArea->addChild(_handTopCardView, 100);
    } else {
        _handTopCardView->setCard(*card);
        _handTopCardView->updateDisplay();
        _handTopCardView->setVisible(true);
    }
}

void GameView::onTableauCardClicked(CardView* v)
{
    if (_tableauCardClickCallback) _tableauCardClickCallback(v->getIndex());
}

// 需求1：手牌区点击处理
void GameView::onHandCardClicked(CardView* cardView)
{
    if (_handCardClickCallback) {
        _handCardClickCallback(cardView->getIndex());
    }
}

CardView* GameView::getTableauCardView(int i)
{
    return (i >= 0 && i < (int)_tableauCardViews.size()) ? _tableauCardViews[i] : nullptr;
}

CardView* GameView::getHandCardViewByGlobalIndex(int globalIndex)
{
    for (auto v : _handCardViews) {
        if (v && v->getIndex() == globalIndex) {
            return v;
        }
    }
    return nullptr;
}

int GameView::getHandDisplayIndexByGlobalIndex(int globalIndex) const
{
    for (int i = 0; i < (int)_handCardViews.size(); ++i) {
        if (_handCardViews[i] && _handCardViews[i]->getIndex() == globalIndex) {
            return i;
        }
    }
    return -1;
}

void GameView::moveCardToHandTop(CardView* cv, std::function<void()> cb)
{
    if (!cv) return;
    cv->retain();
    cv->removeFromParentAndCleanup(false);
    _handPileArea->addChild(cv);
    cv->release();
    cv->moveTo(getHandTopCardPosition(), 0.3f, cb);
}

void GameView::clearAllCards()
{
    for (auto v : _tableauCardViews) if (v) v->removeFromParent();
    _tableauCardViews.clear();
    for (auto v : _handCardViews) if (v) v->removeFromParent();
    _handCardViews.clear();
    if (_handTopCardView) { _handTopCardView->removeFromParent(); _handTopCardView = nullptr; }
}
