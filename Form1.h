#pragma once

#include "Data/Strings.h"
#include "GameLogic/MapGenerator.h"
#include "UI/StsControls.h"
#include "Data/EnemyData.h"
#include "Core/GameTypes.h"
#include "Data/ItemData.h"
#include "GameLogic/CardRules.h"
#include "AI/CpuAi.h"
#include "Data/EventData.h"
#include "GameLogic/EventRules.h"
#include "GameLogic/EnemyAbilityLogic.h"
#include "UI/EventScreen.h"

namespace CppCLRWinFormsProject {

    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;
    using CardDuel::CardType;
    using CardDuel::ItemType;


    public ref class BufferedPanel : public Panel
    {
    public:
        BufferedPanel() { this->DoubleBuffered = true; this->ResizeRedraw = true; }
    };

    public ref class Form1 : public Form
    {
    public:
        Form1()
        {
            localizedKeys = gcnew Dictionary<Control^, String^>();
            CardDuel::Strings::SetLanguage(CardDuel::Language::En);
            rng = gcnew Random();
            bg = Color::FromArgb(24, 17, 22); panel = Color::FromArgb(48, 29, 31);
            panel2 = Color::FromArgb(67, 39, 39); gold = Color::FromArgb(226, 177, 112);
            muted = Color::FromArgb(205, 169, 139);
            LoadCardImages();
            enemyFileImages = gcnew Dictionary<String^, Bitmap^>();
            LoadEnemyImages();
            dungeonBackgroundImage = LoadAsset(L"Assets\\Backgrounds\\dungeon_bg.png");
            battleTableImage = LoadAsset(L"Assets\\Backgrounds\\battle_table.png");
            wizardAvatarImage = LoadScaledAsset(L"Assets\\UI\\wizard_avatar.png", 64, 64);
            wizardBigImage = LoadScaledAsset(L"Assets\\UI\\wizard.png", 200, 250);
            inventoryBagImage = LoadScaledAsset(L"Assets\\UI\\inventory_bag.png", 96, 96);
            deckIconImage = LoadScaledAsset(L"Assets\\Cards\\Deck.png", 48, 48);
            introSceneImages = gcnew array<Bitmap^>(3);
            introSceneImages[0] = LoadAsset(L"Assets\\Intro\\intro_wake.png");
            introSceneImages[1] = LoadAsset(L"Assets\\Intro\\intro_items.png");
            introSceneImages[2] = LoadAsset(L"Assets\\Intro\\intro_door.png");
            victorySceneImages = gcnew array<Bitmap^>(3);
            victorySceneImages[0] = LoadAsset(L"Assets\\Victory\\panel_1.png");
            victorySceneImages[1] = LoadAsset(L"Assets\\Victory\\panel_2.png");
            victorySceneImages[2] = LoadAsset(L"Assets\\Victory\\panel_3.png");
            InitializeGame();
            BuildInterface();
            BuildHomeScreen();
            BuildIntroScreen();
            BuildVictoryScreen();
            UpdateInterface();
        }

    protected:
        ~Form1()
        {
            if (introTimer != nullptr) { introTimer->Stop(); delete introTimer; }
            if (components) delete components;
            // Cached images are shared by many controls; release them once here.
            if (introSceneImages != nullptr)
                for (int i = 0; i < introSceneImages->Length; ++i)
                    if (introSceneImages[i] != nullptr) delete introSceneImages[i];
            if (victorySceneImages != nullptr)
                for (int i = 0; i < victorySceneImages->Length; ++i)
                    if (victorySceneImages[i] != nullptr) delete victorySceneImages[i];
            if (cardImages != nullptr)
                for (int i = 0; i < cardImages->Length; ++i)
                    if (cardImages[i] != nullptr) delete cardImages[i];
            if (handCardImages != nullptr)
                for (int i = 0; i < handCardImages->Length; ++i)
                    if (handCardImages[i] != nullptr) delete handCardImages[i];
            if (usedCardImages != nullptr)
                for (int i = 0; i < usedCardImages->Length; ++i)
                    if (usedCardImages[i] != nullptr) delete usedCardImages[i];
            if (cardBackImage != nullptr) delete cardBackImage;
            if (fanBackImage != nullptr) delete fanBackImage;
            if (wizardAvatarImage != nullptr) delete wizardAvatarImage;
            if (wizardBigImage != nullptr) delete wizardBigImage;
            if (inventoryBagImage != nullptr) delete inventoryBagImage;
            if (deckIconImage != nullptr) delete deckIconImage;
            if (dungeonBackgroundImage != nullptr) delete dungeonBackgroundImage;
            if (battleTableImage != nullptr) delete battleTableImage;
            if (enemyImages != nullptr)
                for (int i = 0; i < enemyImages->Length; ++i)
                    if (enemyImages[i] != nullptr) delete enemyImages[i];
            if (enemyFileImages != nullptr)
                for each (KeyValuePair<String^, Bitmap^> kv in enemyFileImages)
                    if (kv.Value != nullptr) delete kv.Value;
        }

    private:
        System::ComponentModel::Container^ components;
        Random^ rng;
        List<CardType>^ playerHand;
        List<CardType>^ cpuHand;
        List<CardType>^ discardPile;
        array<int>^ playerItemCounts;
        array<CardDuel::StsButton^>^ handButtons;
        array<CardDuel::StsButton^>^ itemButtons;

        int playerHp;
        int cpuHp;
        int cpuMaxHp;
        int roundNumber;
        int selectedCardIndex;
        int difficulty; // 0 = Easy, 1 = Normal, 2 = Hard
        int playerShield;
        int cpuShield;
        int playerBonusDamage;
        int cpuBonusDamage;
        bool gameOver;
        bool roundAwaitingContinue;
        bool bossVictoryAwaitingAdvance;
        bool victoryAnimationActive;
        int victoryRevealedPanels;
        bool purpleImpPreparationPending;
        bool playerUsedItemThisRound;
        bool crystalBallActive;
        array<int>^ playerHistory;
        array<int>^ usedDeckCounts;
        array<int>^ playerInitialCounts;
        array<int>^ cpuInitialCounts;
        array<int>^ deckTotals;
        // Each entry: { round, 1 = player / 0 = cpu / -1 = redeal marker, card }
        List<array<int>^>^ usedCardHistory;
        String^ roundNote;

        // Cached images (loaded once, never disposed per-control).
        array<Bitmap^>^ cardImages;
        array<Bitmap^>^ handCardImages;
        Bitmap^ cardBackImage;
        Bitmap^ fanBackImage;
        array<Bitmap^>^ enemyImages;
        Dictionary<String^, Bitmap^>^ enemyFileImages;
        Bitmap^ wizardAvatarImage;
        Bitmap^ wizardBigImage;
        Bitmap^ inventoryBagImage;
        Bitmap^ deckIconImage;
        Bitmap^ dungeonBackgroundImage;
        Bitmap^ battleTableImage;
        Label^ cpuEnemyDisplay;
        Label^ playerAvatarDisplay;

        Label^ playerHpLabel;
        Label^ cpuHpLabel;
        Label^ roundLabel;
        Panel^ initialCompositionPanel;
        Button^ initialCompositionConfirmButton;
        bool introPendingMap;   // true = 剛開始遊戲，確認後要進地圖
        array<Label^>^ initialCpuCardDisplays;
        array<Label^>^ initialCpuCountLabels;
        Label^ playerCardDisplay;
        Label^ cpuCardDisplay;
        Panel^ cpuHandFanPanel;
        Label^ resultLabel;
        Label^ statusLabel;
        array<Bitmap^>^ usedCardImages;
        array<Label^>^ usedCardIcons;
        array<Label^>^ usedCardCountLabels;
        Button^ playCardButton;
        Button^ settingsButton;
        Button^ itemBoxButton;
        Button^ deckButton;
        Button^ itemBoxCloseButton;
        Panel^ itemBoxPanel;
        ToolTip^ itemToolTip;
        Panel^ topBar;
        Panel^ arenaPanel;

        Color bg; Color panel; Color panel2; Color gold; Color muted;
        Panel^ homePanel;
        Panel^ introPanel;
        Button^ introSkipButton;
        Timer^ introTimer;
        int introElapsedMs;
        int introRevealedPanels;
        bool introFinished;
        array<Bitmap^>^ introSceneImages;
        BufferedPanel^ victoryPanel;
        array<Bitmap^>^ victorySceneImages;
        Panel^ settingsPanel;
        Panel^ resultPanel;
        Label^ resultTitleLabel;
        Label^ resultDetailLabel;
        ComboBox^ settingsDifficultyBox;
        ComboBox^ settingsLanguageBox;
        ComboBox^ startDifficultyBox;
        Panel^ difficultyPanel;
        Dictionary<Control^, String^>^ localizedKeys;

        CardDuel::GameMap^ gameMap;
        CardDuel::MapNode^ currentNode;
        CardDuel::EnemyData^ currentEnemy;
        CardDuel::EnemyAbilityLogic^ enemyAbilityLogic;
        Panel^ mapPanel;
        Panel^ mapHeaderPanel;
        Panel^ mapViewport;
        BufferedPanel^ legendPanel;
        BufferedPanel^ mapCanvas;
        Label^ mapHpLabel;
        Label^ mapAvatarLabel;
        Button^ mapBagButton;
        Button^ mapSettingsButton;
        Button^ mapDeckButton;
        Label^ mapStatusLabel;
        Button^ resultAgainButton;
        int runHp;
        int enemySpriteIndex;
        int runDifficulty;
        literal int RestHealPercent = 30;
        literal int MinDeckSize = CardDuel::GameConfig::MinDeckSize;
        array<int>^ runDeckCounts;                 // 索引同 CardType：0 石頭 / 1 布 / 2 剪刀
        CardDuel::StsPanel^ restPanel;
        CardDuel::StsPanel^ restRemovePanel;
        CardDuel::StsButton^ restHealButton;
        CardDuel::StsButton^ restRemoveButton;
        array<CardDuel::StsButton^>^ restCardButtons;
        array<Label^>^ restCountLabels;
        Label^ restDeckLabel;
        Panel^ rewardPanel;
        // Event / Remains
        Panel^ remainsPanel;
        Label^ remainsIconA;
        Label^ remainsIconB;
        Label^ remainsNameA;
        Label^ remainsNameB;
        int remainsItemA;
        int remainsItemB;

        Label^ rewardIconLabel;
        Label^ rewardNameLabel;
        Label^ rewardDescLabel;
        int rewardItem;
        int MaxHp;               // 本次跑圖的最大生命（瘋狂科學家可提高）
        CardDuel::EventScreen^ eventScreen;
        CardDuel::EventContext^ eventCtx;
        CardDuel::MapNode^ hoverNode;
        Label^ battleInfoLabel;
        Panel^ playerHpBar;
        Panel^ cpuHpBar;


        // ------------------------------------------------------------------
        // Text helpers
        // ------------------------------------------------------------------
String^ Tr(String^ key);

String^ CardName(CardType card);

String^ ItemName(int index);
String^ ItemDesc(int index);
String^ ItemIconPath(int index);
int ItemIdx(ItemType t);

void RegisterLocalizedKey(Control^ control, String^ key);

void AddNote(String^ note);

        // ------------------------------------------------------------------
        // Shared painting 
        // ------------------------------------------------------------------
void DrawTopBar(Object^ sender, PaintEventArgs^ e);

void DrawArena(Object^ sender, PaintEventArgs^ e);

void DrawHpBar(Object^ sender, PaintEventArgs^ e);


        // ------------------------------------------------------------------
        // Map
        // ------------------------------------------------------------------
        literal int MapCanvasHeight = 1260;
int FloorY(int floor);
int NodeSpacing();   // lower to make the map narrower (keep >= 70)


Point NodeCenter(CardDuel::MapNode^ n);

int NodeRadius(CardDuel::MapNode^ n);

String^ NodeKey(CardDuel::MapNodeType t);

void BuildMapScreen();

bool IsSelectable(CardDuel::MapNode^ n);


CardDuel::MapNode^ NodeAt(Point p);

        // Ink colour of the node icon on the parchment.
Color NodeInk(CardDuel::MapNodeType t);

        // Vector node icons: crossed swords, skull, campfire, horned skull.
void DrawNodeIcon(Graphics^ g, CardDuel::MapNodeType t, float cx, float cy, float s, Color ink, Color hole);

void RefreshMap();

void ScrollMapToCurrent();

bool MapModalOpen();

void OnMapMouseMove(Object^ sender, MouseEventArgs^ e);

void OnMapMouseClick(Object^ sender, MouseEventArgs^ e);

void EnterNode(CardDuel::MapNode^ node);

void DrawMap(Object^ sender, PaintEventArgs^ e);

void DrawLegend(Object^ sender, PaintEventArgs^ e);

int RestHealAmount();
int DeckSize();

void ResetRunDeck();

void ResetInventory();

void StartRun();

void ShowMapScreen();

void StartBattle(CardDuel::MapNode^ node);


        // ------------------------------------------------------------------
        // Game setup
        // ------------------------------------------------------------------

void InitializeGame();

void StartNewGame();

void Shuffle(List<CardType>^ cards);

int CompareCards(CardType a, CardType b);

        // ------------------------------------------------------------------
        // Event node
        // ------------------------------------------------------------------

void BuildEventScreen();

void SyncFromEvent();

void ShowEventScreen();

void OnEventStateChanged(Object^ sender, EventArgs^ e);

void OnEventFinished(Object^ sender, EventArgs^ e);

        // ------------------------------------------------------------------
        // Adventurer's Remains node
        // ------------------------------------------------------------------
void BuildRemainsScreen();

void RefreshRemainsText();

void ShowRemainsScreen();

void OnRemainsContinue(Object^ sender, EventArgs^ e);

        // ------------------------------------------------------------------
        // Assets
        // ------------------------------------------------------------------
String^ AssetPath(String^ relativePath);

Bitmap^ LoadAsset(String^ relativePath);

Bitmap^ LoadScaledAsset(String^ relativePath, int width, int height);

void LoadCardImages();

void LoadEnemyImages();

        // Fit a single enemy image into 176x176, keeping aspect ratio.
Bitmap^ LoadEnemyFileImage(String^ fileName);

Bitmap^ GetEnemyImage(CardDuel::EnemyData^ enemy);

void ShowCardBackImage(Label^ display);

void ShowCardImage(Label^ display, CardType card);

void ClearCardImage(Label^ display);

        // CPU 的牌在 PlayRound 才真正移出 cpuHand；
        // 玩家選牌後中間已顯示 CPU 的牌背，所以扇形要先少畫一張。
int CpuFanCount();

void DrawCpuHandFan(Object^ sender, PaintEventArgs^ e);

        // ------------------------------------------------------------------
        // Language
        // ------------------------------------------------------------------
void FillDifficultyItems(ComboBox^ box);

void ApplyLanguage();

void OnLanguageChanged(Object^ sender, EventArgs^ e);

        // ------------------------------------------------------------------
        // UI construction
        // ------------------------------------------------------------------
CardDuel::StsPanel^ MakeModal(int w, int h);

void BuildRewardScreen();

void BuildRestScreen();

void RefreshRestPanel();

String^ CardCountName(int type);

void ShowRestChoice();

void OnRestHeal(Object^ sender, EventArgs^ e);

void OnRestRemoveOpen(Object^ sender, EventArgs^ e);

void OnRestRemoveBack(Object^ sender, EventArgs^ e);

void OnRestCardPick(Object^ sender, EventArgs^ e);

void RefreshRewardText();

void ShowRewardScreen();

void OnRewardTake(Object^ sender, EventArgs^ e);

void OnRewardSkip(Object^ sender, EventArgs^ e);

void BuildInterface();

void BuildInitialCompositionScreen();

void ShowInitialCompositionScreen();

void OnInitialCompositionConfirm(Object^ sender, EventArgs^ e);

void BuildResultScreen();

void ShowEndGameScreen();


void OnReturnHome(Object^ sender, EventArgs^ e);

void BuildSettingsScreen();

void OnSettingsClick(Object^ sender, EventArgs^ e);

void OnDeckClick(Object^ sender, EventArgs^ e);

void OnSettingsBackClick(Object^ sender, EventArgs^ e);

void OnFormKeyDown(Object^ sender, KeyEventArgs^ e);

void ResetBoardDisplay();


void BuildHomeScreen();

void BuildIntroScreen();

void OnIntroPaint(Object^ sender, PaintEventArgs^ e);

void OnIntroTick(Object^ sender, EventArgs^ e);

void OnIntroPanelClick(Object^ sender, MouseEventArgs^ e);

void OnIntroSkip(Object^ sender, EventArgs^ e);

void FinishIntro();

void BuildVictoryScreen();

void OnVictoryPaint(Object^ sender, PaintEventArgs^ e);

void OnVictoryPanelClick(Object^ sender, MouseEventArgs^ e);

void StartVictoryAnimation();

void FinishVictoryAnimation();

void BuildDifficultyScreen();

void OnDifficultyConfirmed(Object^ sender, EventArgs^ e);

void OnStartGame(Object^ sender, EventArgs^ e);

void OnStartNewGameFromSettings(Object^ sender, EventArgs^ e);

void OnNewGame(Object^ sender, EventArgs^ e);

void OnExitGame(Object^ sender, EventArgs^ e);

Label^ MakeLabel(String^ text, int x, int y, int w, int h, float size, Color color, bool bold);

CardDuel::StsButton^ MakeButton(String^ text, int x, int y, int w, int h, Color back, Color fore);

        // ------------------------------------------------------------------
        // UI refresh
        // ------------------------------------------------------------------
void UpdateDeckTracker();

        // Item buttons depend on whether the player is on the map (view only) or in a round.
void RefreshItemButtons();

void UpdateInterface();

        // ------------------------------------------------------------------
        // Player actions
        // ------------------------------------------------------------------
void OnHandCardClick(Object^ sender, EventArgs^ e);

void OnPlayCardClick(Object^ sender, EventArgs^ e);

        // The bag works from the map even though gameOver is still true after a win.
void OnItemBoxClick(Object^ sender, EventArgs^ e);

void OnItemBoxCloseClick(Object^ sender, EventArgs^ e);

        // Pick a card type different from `old`.
CardType DifferentCard(CardType old);

void OnItemClick(Object^ sender, EventArgs^ e);

        // ------------------------------------------------------------------
        // Round resolution
        // ------------------------------------------------------------------
void PlayRound(int playerIndex);

        // Returns the damage actually dealt (0 if a shield blocked it).
int ApplyDamage(bool toPlayer, int damage);

        // ------------------------------------------------------------------
        // CPU
        // ------------------------------------------------------------------
        // Choose the CPU card that does best against the weighted guess of the player's card.

int ChooseCpuCard();

void RedealIfNeeded();

    };
}
