#pragma once

#include <algorithm>
#include <cmath>
#include "Data/Strings.h"

namespace CppCLRWinFormsProject {

    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public enum class CardType { Rock, Paper, Scissors };

    public ref class Form1 : public Form
    {
    public:
        Form1()
        {
            localizedControls = gcnew Dictionary<Control^, array<String^>^>();
            localizedKeys = gcnew Dictionary<Control^, String^>();
            CardDuel::Strings::SetLanguage(CardDuel::Language::En);
            rng = gcnew Random();
            bg = Color::FromArgb(24, 17, 22); panel = Color::FromArgb(48, 29, 31);
            panel2 = Color::FromArgb(67, 39, 39); gold = Color::FromArgb(226, 177, 112);
            muted = Color::FromArgb(205, 169, 139);
            InitializeGame();
            BuildInterface();
            BuildHomeScreen();
            UpdateInterface();
        }

    protected:
        ~Form1()
        {
            if (components) delete components;
        }

    private:
        System::ComponentModel::Container^ components;
        Random^ rng;
        List<CardType>^ playerHand;
        List<CardType>^ cpuHand;
        List<CardType>^ discardPile;
        array<bool>^ playerItems;
        array<bool>^ cpuItems;
        array<String^>^ itemNames;
        array<String^>^ itemDescriptions;
        array<Button^>^ handButtons;
        array<Button^>^ itemButtons;

        int playerHp;
        int cpuHp;
        int roundNumber;
        int selectedCardIndex;
        int difficulty; // 0 = Easy, 1 = Normal, 2 = Hard
        int playerShield;
        int cpuShield;
        int playerBonusDamage;
        int cpuBonusDamage;
        bool gameOver;
        bool roundAwaitingContinue;
        bool playerUsedItemThisRound;
        bool cpuUsedItemThisRound;
        bool crystalBallActive;
        bool traditionalChinese;
        CardType lastPlayerCard;
        CardType lastCpuCard;
        bool hasLastPlayerCard;
        bool hasLastCpuCard;
        array<int>^ playerHistory;
        array<int>^ cpuHistory;
        array<int>^ usedDeckCounts;
        array<int>^ playerInitialCounts;
        array<int>^ cpuInitialCounts;
        List<String^>^ usedCardHistory;

        Label^ playerHpLabel;
        Label^ cpuHpLabel;
        Label^ roundLabel;
        Label^ playerHandCountLabel;
        Label^ cpuHandCountLabel;
        Panel^ initialCompositionPanel;
        Button^ initialCompositionConfirmButton;
        array<Label^>^ initialPlayerCardDisplays;
        array<Label^>^ initialCpuCardDisplays;
        array<Label^>^ initialPlayerCountLabels;
        array<Label^>^ initialCpuCountLabels;
        Label^ playerCardDisplay;
        Label^ cpuCardDisplay;
        Panel^ cpuHandFanPanel;
        Label^ resultLabel;
        Label^ statusLabel;
        TextBox^ battleLog;
        Button^ playAgainButton;
        Button^ playCardButton;
        Button^ settingsButton;
        Button^ itemBoxButton;
        Button^ itemBoxCloseButton;
        Panel^ itemBoxPanel;
        ToolTip^ itemToolTip;

        Color bg; Color panel; Color panel2; Color gold; Color muted;
        Panel^ homePanel;
        Panel^ settingsPanel;
        Panel^ resultPanel;
        Label^ resultTitleLabel;
        Label^ resultDetailLabel;
        ComboBox^ homeDifficultyBox;
        ComboBox^ homeLanguageBox;
        ComboBox^ settingsDifficultyBox;
        ComboBox^ settingsLanguageBox;
        ComboBox^ startDifficultyBox;
        Panel^ difficultyPanel;
        Dictionary<Control^, array<String^>^>^ localizedControls;
        Dictionary<Control^, String^>^ localizedKeys;

        void InitializeGame()
        {
            playerHand = gcnew List<CardType>();
            cpuHand = gcnew List<CardType>();
            discardPile = gcnew List<CardType>();
            playerItems = gcnew array<bool>(8);
            cpuItems = gcnew array<bool>(8);
            playerHistory = gcnew array<int>(3);
            cpuHistory = gcnew array<int>(3);
            usedDeckCounts = gcnew array<int>(3);
            playerInitialCounts = gcnew array<int>(3);
            cpuInitialCounts = gcnew array<int>(3);
            usedCardHistory = gcnew List<String^>();
            itemNames = gcnew array<String^>{
                L"Magnifying Glass", L"Crystal Ball", L"Card Cutter", L"Cursed Dagger",
                L"Shield", L"Health Potion", L"Transformer", L"Exchanger"
            };
            itemDescriptions = gcnew array<String^>{
                L"Reveal one random card in the opponent's hand.",
                L"Remove one unselected card from the opponent's hand this round.",
                L"Remove one random card from the opponent's hand.",
                L"Deal +1 damage if your next round is a win.",
                L"Block the next damage you receive.",
                L"Restore 1 HP (maximum 3).",
                L"Change one random card in your hand.",
                L"Exchange one random card with the opponent."
            };
            StartNewGame();
        }

        void StartNewGame()
        {
            playerHp = 3;
            cpuHp = 3;
            roundNumber = 1;
            selectedCardIndex = -1;
            playerShield = cpuShield = 0;
            playerBonusDamage = cpuBonusDamage = 0;
            gameOver = false;
            if (resultPanel != nullptr) resultPanel->Visible = false;
            if (itemBoxPanel != nullptr) itemBoxPanel->Visible = false;
            roundAwaitingContinue = false;
            playerUsedItemThisRound = cpuUsedItemThisRound = false;
            crystalBallActive = false;
            hasLastPlayerCard = hasLastCpuCard = false;
            Array::Clear(playerItems, 0, playerItems->Length);
            Array::Clear(cpuItems, 0, cpuItems->Length);
            Array::Clear(playerHistory, 0, playerHistory->Length);
            Array::Clear(cpuHistory, 0, cpuHistory->Length);
            Array::Clear(usedDeckCounts, 0, usedDeckCounts->Length);
            Array::Clear(playerInitialCounts, 0, playerInitialCounts->Length);
            Array::Clear(cpuInitialCounts, 0, cpuInitialCounts->Length);
            usedCardHistory->Clear();
            playerHand->Clear();
            cpuHand->Clear();
            discardPile->Clear();

            // One shared 10-card deck: 3 Rock, 3 Scissors, 4 Paper.
            List<CardType>^ deck = gcnew List<CardType>();
            for (int i = 0; i < 3; ++i) deck->Add(CardType::Rock);
            for (int i = 0; i < 3; ++i) deck->Add(CardType::Scissors);
            for (int i = 0; i < 4; ++i) deck->Add(CardType::Paper);
            Shuffle(deck);
            for (int i = 0; i < deck->Count; ++i)
                (i < 5 ? playerHand : cpuHand)->Add(deck[i]);

            for each (CardType card in playerHand)
                ++playerInitialCounts[static_cast<int>(card)];
            for each (CardType card in cpuHand)
                ++cpuInitialCounts[static_cast<int>(card)];

            if (battleLog != nullptr)
                battleLog->Clear();
            Log(L"New duel started. The shared 10-card deck has been shuffled and dealt.");
            Log(L"You and the CPU each have 3 HP. Choose a card to begin.");
        }

        void Shuffle(List<CardType>^ cards)
        {
            for (int i = cards->Count - 1; i > 0; --i) {
                int j = rng->Next(i + 1);
                CardType temp = cards[i];
                cards[i] = cards[j];
                cards[j] = temp;
            }
        }

        String^ CardName(CardType card)
        {
            if (card == CardType::Rock) return L"ROCK";
            if (card == CardType::Paper) return L"PAPER";
            return L"SCISSORS";
        }

        String^ CardSymbol(CardType card)
        {
            if (card == CardType::Rock) return L"R";
            if (card == CardType::Paper) return L"P";
            return L"S";
        }

        Color CardColor(CardType card)
        {
            if (card == CardType::Rock) return Color::FromArgb(111, 130, 153);
            if (card == CardType::Paper) return Color::FromArgb(190, 166, 119);
            return Color::FromArgb(164, 111, 123);
        }


        String^ AssetPath(String^ relativePath)
        {
            return System::IO::Path::Combine(Application::StartupPath, relativePath);
        }

        Bitmap^ LoadAsset(String^ relativePath)
        {
            String^ path = AssetPath(relativePath);
            if (!System::IO::File::Exists(path))
                return nullptr;
            Image^ source = Image::FromFile(path);
            Bitmap^ copy = gcnew Bitmap(source);
            delete source;
            return copy;
        }

        Bitmap^ LoadScaledAsset(String^ relativePath, int width, int height)
        {
            Bitmap^ source = LoadAsset(relativePath);
            if (source == nullptr) return nullptr;
            Bitmap^ scaled = gcnew Bitmap(width, height);
            Graphics^ g = Graphics::FromImage(scaled);
            g->Clear(Color::Transparent);
            g->InterpolationMode = Drawing2D::InterpolationMode::NearestNeighbor;
            g->PixelOffsetMode = Drawing2D::PixelOffsetMode::Half;
            g->DrawImage(source, Rectangle(0, 0, width, height));
            delete g;
            delete source;
            return scaled;
        }

        Bitmap^ CreateCardImage(CardType card)
        {
            String^ path = card == CardType::Rock ? L"Assets\\Cards\\card_rock.png" :
                (card == CardType::Paper ? L"Assets\\Cards\\card_paper.png" :
                    L"Assets\\Cards\\card_scissors.png");
            return LoadScaledAsset(path, 75, 105);
        }

        Bitmap^ CreateCardBackImage()
        {
            return LoadScaledAsset(L"Assets\\Cards\\card_back.png", 75, 105);
        }

        void ShowCardBackImage(Label^ display)
        {
            if (display->Image != nullptr) { delete display->Image; display->Image = nullptr; }
            display->Text = L"";
            display->Image = CreateCardBackImage();
            display->ImageAlign = ContentAlignment::MiddleCenter;
            display->BackColor = panel;
            display->Visible = true;
        }

        void DrawCpuHandFan(Object^ sender, PaintEventArgs^ e)
        {
            int count = cpuHand == nullptr ? 0 : cpuHand->Count;
            if (count == 0) return;
            Bitmap^ back = LoadScaledAsset(L"Assets\\Cards\\card_back.png", 56, 82);
            if (back == nullptr) return;
            Graphics^ g = e->Graphics;
            g->InterpolationMode = Drawing2D::InterpolationMode::NearestNeighbor;
            g->PixelOffsetMode = Drawing2D::PixelOffsetMode::Half;
            int cardW = 56, cardH = 82;
            float maxAngle = Math::Min(30.0f, 10.0f * Math::Max(0, count - 1));
            for (int i = 0; i < count; ++i) {
                float angle = count == 1
                    ? 0.0f
                    : -maxAngle + (2.0f * maxAngle * i / (count - 1));
                float offset = (i - (count - 1) / 2.0f) * 50.0f;
                float y = 64.0f + Math::Abs(angle) * 0.2f;
                Drawing2D::GraphicsState^ state = g->Save();
                float x = cpuHandFanPanel->Width / 2.0f + offset;
                g->TranslateTransform(x, y);
                g->RotateTransform(angle);
                g->DrawImage(back, Rectangle(-cardW / 2, -cardH / 2, cardW, cardH));
                g->Restore(state);
                delete state;
            }
            delete back;
        }

        void ShowCardImage(Label^ display, CardType card)
        {
            if (display->Image != nullptr) {
                delete display->Image;
                display->Image = nullptr;
            }
            display->Text = L"";
            display->Image = CreateCardImage(card);
            display->ImageAlign = ContentAlignment::MiddleCenter;
            display->BackColor = Color::Transparent;
            display->Visible = true;
        }

        void ClearCardImage(Label^ display)
        {
            if (display->Image != nullptr) {
                delete display->Image;
                display->Image = nullptr;
            }
            display->Text = L"";
            display->BackColor = panel;
            display->Visible = false;
        }

        String^ TextForLanguage(String^ english, String^ chinese)
        {
            return traditionalChinese ? chinese : english;
        }

        String^ Text(String^ key)
        {
            return CardDuel::Strings::Get(key);
        }

        void RegisterLocalized(Control^ control, String^ english, String^ chinese)
        {
            localizedControls[control] = gcnew array<String^>{ english, chinese };
            control->Text = TextForLanguage(english, chinese);
        }

        void RegisterLocalizedKey(Control^ control, String^ key)
        {
            localizedKeys[control] = key;
            control->Text = CardDuel::Strings::Get(key);
        }

        void ApplyLanguage()
        {
            for each (KeyValuePair<Control^, String^> entry in localizedKeys)
                entry.Key->Text = CardDuel::Strings::Get(entry.Value);

            for each (KeyValuePair<Control^, array<String^>^> entry in localizedControls)
                entry.Key->Text = TextForLanguage(entry.Value[0], entry.Value[1]);

            this->Text = TextForLanguage(
                L"Rock-Paper-Scissors: Card Duel", L"剪刀石頭布：卡牌對決");
            if (homeDifficultyBox != nullptr) {
                homeDifficultyBox->Items[0] = TextForLanguage(L"Easy", L"簡單");
                homeDifficultyBox->Items[1] = TextForLanguage(L"Normal", L"普通");
                homeDifficultyBox->Items[2] = TextForLanguage(L"Hard", L"困難");
            }
            if (settingsDifficultyBox != nullptr) {
                settingsDifficultyBox->Items[0] = TextForLanguage(L"Easy", L"簡單");
                settingsDifficultyBox->Items[1] = TextForLanguage(L"Normal", L"普通");
                settingsDifficultyBox->Items[2] = TextForLanguage(L"Hard", L"困難");
            }
            itemNames = traditionalChinese
                ? gcnew array<String^>{ L"放大鏡", L"水晶球", L"切牌器", L"詛咒匕首", L"護盾", L"生命藥水", L"變換器", L"交換器" }
                : gcnew array<String^>{ L"Magnifying Glass", L"Crystal Ball", L"Card Cutter", L"Cursed Dagger", L"Shield", L"Health Potion", L"Transformer", L"Exchanger" };
            itemDescriptions = traditionalChinese
                ? gcnew array<String^>{ L"查看對手手牌中的一張隨機卡牌。", L"本回合移除對手一張未選擇的卡牌。", L"移除對手一張隨機卡牌。", L"下回合獲勝時額外造成 1 點傷害。", L"抵擋下一次受到的傷害。", L"恢復 1 點生命值（最多 3 點）。", L"改變手牌中的一張隨機卡牌。", L"與對手交換一張隨機卡牌。" }
                : gcnew array<String^>{ L"Reveal one random card in the opponent's hand.", L"Remove one unselected card from the opponent's hand this round.", L"Remove one random card from the opponent's hand.", L"Deal +1 damage if your next round is a win.", L"Block the next damage you receive.", L"Restore 1 HP (maximum 3).", L"Change one random card in your hand.", L"Exchange one random card with the opponent." };
            if (itemButtons != nullptr && itemToolTip != nullptr)
                for (int i = 0; i < itemButtons->Length; ++i)
                    itemToolTip->SetToolTip(itemButtons[i], itemNames[i] + L"\r\n" + itemDescriptions[i]);
            UpdateInterface();
        }

        void OnLanguageChanged(Object^ sender, EventArgs^ e)
        {
            if (settingsLanguageBox == nullptr || settingsLanguageBox->SelectedIndex < 0) return;
            traditionalChinese = settingsLanguageBox->SelectedIndex == 1;
            CardDuel::Strings::SetLanguage(
                traditionalChinese ? CardDuel::Language::ZhTW : CardDuel::Language::En);
            ApplyLanguage();
        }

        int CompareCards(CardType a, CardType b)
        {
            if (a == b) return 0;
            if ((a == CardType::Rock && b == CardType::Scissors) ||
                (a == CardType::Scissors && b == CardType::Paper) ||
                (a == CardType::Paper && b == CardType::Rock)) return 1;
            return -1;
        }

        void BuildInterface()
        {
            this->SuspendLayout();
            this->Text = L"Rock-Paper-Scissors: Card Duel";
            this->StartPosition = FormStartPosition::CenterScreen;
            this->ClientSize = Drawing::Size(1120, 735);
            this->MinimumSize = this->Size;
            this->BackColor = bg;
            this->ForeColor = Color::White;
            this->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Regular);

            Color portraitColor = Color::FromArgb(43, 27, 31);

            settingsButton = MakeButton(L"SETTINGS", 22, 18, 112, 34, panel2, Color::White);
            RegisterLocalizedKey(settingsButton, L"ui.settings");
            settingsButton->Click += gcnew EventHandler(this, &Form1::OnSettingsClick);
            this->Controls->Add(settingsButton);

            // ===== LEFT: arena (22,62)-(722,482) =====
            Panel^ arena = MakePanel(22, 62, 700, 420);
            this->Controls->Add(arena);

            roundLabel = MakeLabel(L"ROUND 01", 287, 72, 170, 28, 13, gold, true);
            roundLabel->BackColor = panel;
            roundLabel->TextAlign = ContentAlignment::MiddleCenter;

            cpuHpLabel = MakeLabel(L"CPU HP: 3 / 3", 510, 72, 190, 28, 14, Color::FromArgb(241, 115, 126), true);
            cpuHpLabel->BackColor = panel;

            cpuCardDisplay = MakeLabel(L"", 297, 118, 150, 105, 38, Color::White, true);
            cpuCardDisplay->BackColor = panel;
            cpuCardDisplay->BorderStyle = BorderStyle::None;
            cpuCardDisplay->TextAlign = ContentAlignment::MiddleCenter;
            cpuCardDisplay->Visible = false;

            resultLabel = MakeLabel(L"Choose a card from your hand", 112, 236, 520, 32, 12, gold, true);
            resultLabel->BackColor = panel;
            resultLabel->TextAlign = ContentAlignment::MiddleCenter;

            playerCardDisplay = MakeLabel(L"", 297, 282, 150, 105, 38, Color::White, true);
            playerCardDisplay->BackColor = panel;
            playerCardDisplay->BorderStyle = BorderStyle::None;
            playerCardDisplay->TextAlign = ContentAlignment::MiddleCenter;
            playerCardDisplay->Visible = false;

            playerHpLabel = MakeLabel(L"PLAYER HP: 3 / 3", 42, 436, 230, 26, 14, Color::FromArgb(128, 218, 160), true);
            playerHpLabel->BackColor = panel;

            this->Controls->Add(roundLabel);
            this->Controls->Add(cpuHpLabel);
            this->Controls->Add(cpuCardDisplay);
            this->Controls->Add(resultLabel);
            this->Controls->Add(playerCardDisplay);
            this->Controls->Add(playerHpLabel);

            // ===== LEFT: hand (y 498-636) =====
            Label^ handTitle = MakeLabel(L"YOUR HAND  /  SELECT ONE CARD", 28, 498, 450, 22, 10, muted, true);
            RegisterLocalizedKey(handTitle, L"ui.hand.select");
            this->Controls->Add(handTitle);
            handButtons = gcnew array<Button^>(5);
            for (int i = 0; i < 5; ++i) {
                handButtons[i] = MakeButton(L"", 28 + i * 135, 524, 122, 112, panel2, Color::White);
                handButtons[i]->Font = gcnew Drawing::Font(L"Segoe UI Symbol", 14, FontStyle::Bold);
                handButtons[i]->TextAlign = ContentAlignment::MiddleCenter;
                handButtons[i]->Tag = i;
                handButtons[i]->Click += gcnew EventHandler(this, &Form1::OnHandCardClick);
                this->Controls->Add(handButtons[i]);
            }

            playCardButton = MakeButton(L"PLAY CARD", 205, 652, 330, 54, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(playCardButton, L"ui.playcard");
            playCardButton->Font = gcnew Drawing::Font(L"Segoe UI", 13, FontStyle::Bold);
            playCardButton->Enabled = false;
            playCardButton->Click += gcnew EventHandler(this, &Form1::OnPlayCardClick);
            this->Controls->Add(playCardButton);

            playAgainButton = MakeButton(L"PLAY AGAIN", 28, 652, 165, 54, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalized(playAgainButton, L"PLAY AGAIN", L"再玩一次");
            playAgainButton->Visible = false;
            playAgainButton->Click += gcnew EventHandler(this, &Form1::OnNewGame);
            this->Controls->Add(playAgainButton);

            statusLabel = MakeLabel(L"", 0, 0, 0, 0, 9, muted, false);

            // ===== RIGHT: opponent hand (744,62)-(1098,232) =====
            Panel^ portraitPanel = MakePanel(744, 62, 354, 170);
            portraitPanel->BackColor = portraitColor;
            this->Controls->Add(portraitPanel);

            Label^ portraitCaption = MakeLabel(L"OPPONENT HAND", 758, 70, 326, 18, 9, gold, true);
            RegisterLocalized(portraitCaption, L"OPPONENT HAND", L"對手手牌");
            portraitCaption->BackColor = portraitColor;
            portraitCaption->TextAlign = ContentAlignment::MiddleCenter;
            this->Controls->Add(portraitCaption);

            cpuHandFanPanel = gcnew Panel();
            cpuHandFanPanel->Location = Point(758, 94);
            cpuHandFanPanel->Size = Drawing::Size(326, 132);
            cpuHandFanPanel->BackColor = portraitColor;
            cpuHandFanPanel->Paint += gcnew PaintEventHandler(this, &Form1::DrawCpuHandFan);
            this->Controls->Add(cpuHandFanPanel);

            // ===== RIGHT: used cards (744,244)-(1098,620) =====
            Panel^ logPanel = MakePanel(744, 244, 354, 376);
            this->Controls->Add(logPanel);
            Label^ logTitle = MakeLabel(L"USED CARDS", 752, 252, 338, 22, 10, gold, true);
            RegisterLocalized(logTitle, L"USED CARDS", L"已使用卡牌");
            logTitle->BackColor = panel;
            logTitle->TextAlign = ContentAlignment::MiddleCenter;
            this->Controls->Add(logTitle);

            battleLog = gcnew TextBox();
            battleLog->Multiline = true;
            battleLog->ReadOnly = true;
            battleLog->ScrollBars = ScrollBars::None;
            battleLog->BorderStyle = BorderStyle::None;
            battleLog->BackColor = Color::FromArgb(35, 24, 27);
            battleLog->ForeColor = Color::FromArgb(226, 205, 179);
            battleLog->Font = gcnew Drawing::Font(L"Consolas", 10, FontStyle::Bold);
            battleLog->Location = Point(758, 280);
            battleLog->Size = Drawing::Size(326, 328);
            battleLog->TabStop = false;
            this->Controls->Add(battleLog);

            // ===== RIGHT: item box button, aligned with PLAY CARD row =====
            itemBoxButton = MakeButton(L"OPEN ITEM BOX", 744, 652, 354, 54, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalized(itemBoxButton, L"OPEN ITEM BOX", L"開啟道具箱");
            itemBoxButton->Font = gcnew Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            itemBoxButton->Click += gcnew EventHandler(this, &Form1::OnItemBoxClick);
            this->Controls->Add(itemBoxButton);

            // Item box popup covers only the used-cards area, never the button.
            itemBoxPanel = MakePanel(744, 244, 354, 332);
            itemBoxPanel->Visible = false;
            Label^ itemTitle = MakeLabel(L"ITEM BOX / SELECT AN ITEM", 12, 8, 330, 28, 11, gold, true);
            RegisterLocalized(itemTitle, L"ITEM BOX / SELECT AN ITEM", L"道具箱／選擇道具");
            itemTitle->TextAlign = ContentAlignment::MiddleCenter;
            itemBoxPanel->Controls->Add(itemTitle);

            itemButtons = gcnew array<Button^>(8);
            itemToolTip = gcnew ToolTip();
            itemToolTip->InitialDelay = 350;
            itemToolTip->ReshowDelay = 100;
            itemToolTip->AutoPopDelay = 12000;
            array<String^>^ itemAssets = gcnew array<String^>{
                L"item_magnifying_glass.png", L"item_crystal_ball.png",
                    L"item_card_cutter.png", L"item_cursed_dagger.png",
                    L"item_shield.png", L"item_health_potion.png",
                    L"item_transformer.png", L"item_exchanger.png"
            };
            for (int i = 0; i < 8; ++i) {
                int col = i % 2;
                int row = i / 2;
                itemButtons[i] = MakeButton(itemNames[i],
                    12 + col * 166, 44 + row * 60, 158, 52, panel2, Color::White);
                itemButtons[i]->Font = gcnew Drawing::Font(L"Segoe UI", 8.0f, FontStyle::Bold);
                itemButtons[i]->TextAlign = ContentAlignment::MiddleLeft;
                itemButtons[i]->Image = LoadScaledAsset(L"Assets\\Items\\" + itemAssets[i], 40, 40);
                itemButtons[i]->ImageAlign = ContentAlignment::MiddleLeft;
                itemButtons[i]->TextImageRelation = TextImageRelation::ImageBeforeText;
                itemButtons[i]->Tag = i;
                itemButtons[i]->Click += gcnew EventHandler(this, &Form1::OnItemClick);
                itemButtons[i]->FlatAppearance->BorderColor = Color::FromArgb(132, 78, 65);
                itemToolTip->SetToolTip(itemButtons[i], itemNames[i] + L"\r\n" + itemDescriptions[i]);
                itemBoxPanel->Controls->Add(itemButtons[i]);
            }

            itemBoxCloseButton = MakeButton(L"CLOSE", 102, 284, 150, 36, panel2, Color::White);
            RegisterLocalized(itemBoxCloseButton, L"CLOSE", L"關閉");
            itemBoxCloseButton->Click += gcnew EventHandler(this, &Form1::OnItemBoxCloseClick);
            itemBoxPanel->Controls->Add(itemBoxCloseButton);
            this->Controls->Add(itemBoxPanel);

            this->KeyPreview = true;
            this->KeyDown += gcnew KeyEventHandler(this, &Form1::OnFormKeyDown);
            BuildSettingsScreen();
            BuildResultScreen();
            BuildInitialCompositionScreen();
            BuildDifficultyScreen();

            arena->SendToBack();
            portraitPanel->SendToBack();
            logPanel->SendToBack();
            settingsPanel->BringToFront();
            resultPanel->Visible = false;

            this->ResumeLayout(false);
        }

        void BuildInitialCompositionScreen()
        {
            initialCompositionPanel = gcnew Panel();
            initialCompositionPanel->Size = Drawing::Size(700, 300);
            initialCompositionPanel->Location = Point(
                (this->ClientSize.Width - initialCompositionPanel->Width) / 2,
                (this->ClientSize.Height - initialCompositionPanel->Height) / 2);
            initialCompositionPanel->BackColor = Color::FromArgb(30, 32, 42);
            initialCompositionPanel->BorderStyle = BorderStyle::FixedSingle;

            Label^ title = MakeLabel(L"INITIAL CARD COMPOSITION", 20, 20, 660, 42, 22, gold, true);
            RegisterLocalized(title, L"INITIAL CARD COMPOSITION", L"初始卡組");
            title->TextAlign = ContentAlignment::MiddleCenter;
            initialCompositionPanel->Controls->Add(title);

            array<CardType>^ order = gcnew array<CardType>{
                CardType::Rock, CardType::Paper, CardType::Scissors
            };
            initialPlayerCardDisplays = gcnew array<Label^>(3);
            initialCpuCardDisplays = gcnew array<Label^>(3);
            initialPlayerCountLabels = gcnew array<Label^>(3);
            initialCpuCountLabels = gcnew array<Label^>(3);

            Label^ cpuTitle = MakeLabel(L"COMBINED INITIAL DECK", 20, 78, 660, 24, 11, muted, true);
            RegisterLocalized(cpuTitle, L"COMBINED INITIAL DECK", L"合計初始卡組");
            cpuTitle->TextAlign = ContentAlignment::MiddleCenter;
            initialCompositionPanel->Controls->Add(cpuTitle);

            for (int i = 0; i < 3; ++i) {
                int x = 85 + i * 190;

                initialCpuCardDisplays[i] = MakeLabel(L"", x, 108, 150, 105, 10, Color::White, true);
                initialCpuCardDisplays[i]->BackColor = Color::Transparent;
                initialCpuCardDisplays[i]->BorderStyle = BorderStyle::None;
                initialCompositionPanel->Controls->Add(initialCpuCardDisplays[i]);

                initialCpuCountLabels[i] = MakeLabel(L"", x, 225, 130, 24, 11, Color::White, true);
                initialCpuCountLabels[i]->TextAlign = ContentAlignment::MiddleCenter;
                initialCompositionPanel->Controls->Add(initialCpuCountLabels[i]);

                initialPlayerCardDisplays[i] = MakeLabel(L"", x, 298, 150, 105, 10, Color::White, true);
                initialPlayerCardDisplays[i]->BackColor = Color::Transparent;
                initialPlayerCardDisplays[i]->BorderStyle = BorderStyle::None;
                initialPlayerCardDisplays[i]->Visible = false;

                initialPlayerCountLabels[i] = MakeLabel(L"", x, 392, 130, 24, 11, Color::White, true);
                initialPlayerCountLabels[i]->TextAlign = ContentAlignment::MiddleCenter;
                initialPlayerCountLabels[i]->Visible = false;
            }

            initialCompositionConfirmButton = MakeButton(
                L"CONFIRM", 530, 250, 150, 42, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalized(initialCompositionConfirmButton, L"CONFIRM", L"確認");
            initialCompositionConfirmButton->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            initialCompositionConfirmButton->Click += gcnew EventHandler(this, &Form1::OnInitialCompositionConfirm);
            initialCompositionPanel->Controls->Add(initialCompositionConfirmButton);

            this->Controls->Add(initialCompositionPanel);
            initialCompositionPanel->Visible = false;
        }

        void ShowInitialCompositionScreen()
        {
            array<CardType>^ order = gcnew array<CardType>{
                CardType::Rock, CardType::Paper, CardType::Scissors
            };
            for (int i = 0; i < 3; ++i) {
                ShowCardImage(initialCpuCardDisplays[i], order[i]);
                int cardType = static_cast<int>(order[i]);
                int totalCount = playerInitialCounts[cardType] + cpuInitialCounts[cardType];
                initialCpuCountLabels[i]->Text = String::Format(L"x{0}", totalCount);
                initialCpuCountLabels[i]->Visible = true;
            }
            initialCompositionPanel->Visible = true;
            initialCompositionPanel->BringToFront();
        }

        void OnInitialCompositionConfirm(Object^ sender, EventArgs^ e)
        {
            initialCompositionPanel->Visible = false;
        }

        void BuildResultScreen()
        {
            resultPanel = gcnew Panel();
            resultPanel->Size = Drawing::Size(560, 360);
            resultPanel->Location = Point(
                (this->ClientSize.Width - resultPanel->Width) / 2,
                (this->ClientSize.Height - resultPanel->Height) / 2);
            resultPanel->BackColor = Color::FromArgb(30, 32, 42);
            resultPanel->BorderStyle = BorderStyle::FixedSingle;

            resultTitleLabel = MakeLabel(L"VICTORY", 35, 42, 490, 70, 32, Color::FromArgb(128, 218, 160), true);
            RegisterLocalized(resultTitleLabel, L"VICTORY", L"勝利");
            resultTitleLabel->TextAlign = ContentAlignment::MiddleCenter;
            resultDetailLabel = MakeLabel(L"You defeated the opponent.", 45, 125, 470, 52, 13, Color::White, false);
            RegisterLocalized(resultDetailLabel, L"You defeated the opponent.", L"你擊敗了對手。");
            resultDetailLabel->TextAlign = ContentAlignment::MiddleCenter;

            Button^ againButton = MakeButton(L"PLAY AGAIN", 70, 235, 190, 52, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalized(againButton, L"PLAY AGAIN", L"再玩一次");
            againButton->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            againButton->Click += gcnew EventHandler(this, &Form1::OnNewGame);

            Button^ homeButton = MakeButton(L"RETURN TO HOME", 300, 235, 190, 52, panel2, Color::White);
            RegisterLocalized(homeButton, L"RETURN TO HOME", L"返回首頁");
            homeButton->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            homeButton->Click += gcnew EventHandler(this, &Form1::OnReturnHome);

            resultPanel->Controls->Add(resultTitleLabel);
            resultPanel->Controls->Add(resultDetailLabel);
            resultPanel->Controls->Add(againButton);
            resultPanel->Controls->Add(homeButton);
            this->Controls->Add(resultPanel);
            resultPanel->BringToFront();
        }

        void ShowEndGameScreen()
        {
            if (resultPanel == nullptr) return;

            bool won = cpuHp <= 0;
            resultTitleLabel->Text = won
                ? TextForLanguage(L"VICTORY", L"勝利")
                : TextForLanguage(L"DEFEAT", L"失敗");
            resultTitleLabel->ForeColor = won
                ? Color::FromArgb(128, 218, 160)
                : Color::FromArgb(241, 115, 126);
            resultDetailLabel->Text = won
                ? TextForLanguage(L"You defeated the CPU opponent.", L"你擊敗了 CPU 對手。")
                : TextForLanguage(L"Your HP has reached zero. The CPU wins this duel.", L"你的生命值歸零，CPU 贏得這場對決。");
            resultPanel->Visible = true;
            resultPanel->BringToFront();
        }

        void OnReturnHome(Object^ sender, EventArgs^ e)
        {
            if (resultPanel != nullptr) resultPanel->Visible = false;
            if (settingsPanel != nullptr) settingsPanel->Visible = false;
            if (difficultyPanel != nullptr) difficultyPanel->Visible = false;
            homePanel->Visible = true;
            homePanel->BringToFront();
        }

        void BuildSettingsScreen()
        {
            settingsPanel = gcnew Panel();
            settingsPanel->Size = Drawing::Size(520, 410);
            settingsPanel->Location = Point(
                (this->ClientSize.Width - settingsPanel->Width) / 2,
                (this->ClientSize.Height - settingsPanel->Height) / 2);
            settingsPanel->BackColor = panel;
            settingsPanel->BorderStyle = BorderStyle::FixedSingle;

            Label^ title = MakeLabel(L"GAME SETTINGS", 30, 25, 460, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"ui.settings.title");
            title->TextAlign = ContentAlignment::MiddleCenter;

            Button^ homeButton = MakeButton(L"RETURN TO HOME", 35, 85, 215, 48, panel2, Color::White);
            RegisterLocalized(homeButton, L"RETURN TO HOME", L"返回首頁");
            homeButton->Click += gcnew EventHandler(this, &Form1::OnReturnHome);

            Button^ restartButton = MakeButton(L"START NEW GAME", 270, 95, 215, 48, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(restartButton, L"ui.start.new");
            restartButton->Click += gcnew EventHandler(this, &Form1::OnStartNewGameFromSettings);

            Label^ languageTitle = MakeLabel(L"LANGUAGE", 35, 155, 450, 28, 11, muted, true);
            RegisterLocalized(languageTitle, L"LANGUAGE", L"?y??");
            languageTitle->TextAlign = ContentAlignment::MiddleCenter;

            settingsLanguageBox = gcnew ComboBox();
            settingsLanguageBox->DropDownStyle = ComboBoxStyle::DropDownList;
            settingsLanguageBox->Items->AddRange(gcnew array<Object^>{ L"English", L"?c?餤??" });
            settingsLanguageBox->SelectedIndex = traditionalChinese ? 1 : 0;
            settingsLanguageBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            settingsLanguageBox->Location = Point(140, 188);
            settingsLanguageBox->Size = Drawing::Size(240, 38);
            settingsLanguageBox->BackColor = panel2;
            settingsLanguageBox->ForeColor = Color::White;
            settingsLanguageBox->FlatStyle = FlatStyle::Flat;
            settingsLanguageBox->SelectedIndexChanged += gcnew EventHandler(this, &Form1::OnLanguageChanged);

            Label^ difficultyTitle = MakeLabel(L"NEW GAME DIFFICULTY", 35, 245, 450, 28, 11, muted, true);
            RegisterLocalized(difficultyTitle, L"NEW GAME DIFFICULTY", L"新遊戲難度");
            difficultyTitle->TextAlign = ContentAlignment::MiddleCenter;

            settingsDifficultyBox = gcnew ComboBox();
            settingsDifficultyBox->DropDownStyle = ComboBoxStyle::DropDownList;
            settingsDifficultyBox->Items->AddRange(gcnew array<Object^>{ L"Easy", L"Normal", L"Hard" });
            settingsDifficultyBox->SelectedIndex = difficulty;
            settingsDifficultyBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            settingsDifficultyBox->Location = Point(140, 278);
            settingsDifficultyBox->Size = Drawing::Size(240, 38);
            settingsDifficultyBox->BackColor = panel2;
            settingsDifficultyBox->ForeColor = Color::White;
            settingsDifficultyBox->FlatStyle = FlatStyle::Flat;

            Label^ hint = MakeLabel(L"Difficulty takes effect when starting a new game.", 25, 338, 470, 22, 9, muted, false);
            RegisterLocalized(hint, L"Difficulty takes effect when starting a new game.", L"難度會在開始新遊戲時生效。");
            hint->TextAlign = ContentAlignment::MiddleCenter;

            settingsPanel->Controls->Add(title);
            settingsPanel->Controls->Add(homeButton);
            settingsPanel->Controls->Add(restartButton);
            settingsPanel->Controls->Add(languageTitle);
            settingsPanel->Controls->Add(settingsLanguageBox);
            settingsPanel->Controls->Add(difficultyTitle);
            settingsPanel->Controls->Add(settingsDifficultyBox);
            settingsPanel->Controls->Add(hint);
            settingsPanel->Visible = false;
            this->Controls->Add(settingsPanel);
            settingsPanel->BringToFront();
        }

        void OnSettingsClick(Object^ sender, EventArgs^ e)
        {
            if (homePanel != nullptr && homePanel->Visible)
                homePanel->Visible = false;
            settingsPanel->Visible = !settingsPanel->Visible;
            if (settingsPanel->Visible) settingsPanel->BringToFront();
        }

        void OnFormKeyDown(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode == Keys::Escape) {
                if (homePanel != nullptr && homePanel->Visible) return;
                settingsPanel->Visible = !settingsPanel->Visible;
                if (settingsPanel->Visible) settingsPanel->BringToFront();
                e->Handled = true;
            }
        }

        void OnStartNewGameFromSettings(Object^ sender, EventArgs^ e)
        {
            if (settingsDifficultyBox->SelectedIndex >= 0)
                difficulty = settingsDifficultyBox->SelectedIndex;
            if (homeDifficultyBox != nullptr)
                homeDifficultyBox->SelectedIndex = difficulty;
            StartNewGame();
            ClearCardImage(playerCardDisplay);
            ClearCardImage(cpuCardDisplay);
            resultLabel->Text = TextForLanguage(L"Choose a card from your hand", L"請從手牌選擇一張卡牌");
            resultLabel->ForeColor = gold;
            statusLabel->Text = TextForLanguage(
                L"Tip: items are consumable. Used cards return to the discard pile.",
                L"提示：道具為消耗品。使用過的卡牌會回到棄牌堆。");
            UpdateInterface();
            settingsPanel->Visible = false;
            if (initialCompositionPanel != nullptr) ShowInitialCompositionScreen();
        }

        void BuildHomeScreen()
        {
            homePanel = gcnew Panel();
            homePanel->Dock = DockStyle::Fill;
            homePanel->BackColor = bg;

            Label^ description = MakeLabel(
                L"A strategic card battle based on the classic game.",
                170, 270, 780, 30, 11, Color::FromArgb(205, 207, 216), false);
            RegisterLocalized(description,
                L"A strategic card battle based on the classic game.",
                L"?H?g??C??????????????d?P??M?C");
            description->TextAlign = ContentAlignment::MiddleCenter;

            Button^ startButton = MakeButton(L"START GAME", 390, 400, 340, 58, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(startButton, L"ui.start");
            startButton->Font = gcnew Drawing::Font(L"Segoe UI", 14, FontStyle::Bold);
            startButton->Click += gcnew EventHandler(this, &Form1::OnStartGame);

            Button^ settingsHomeButton = MakeButton(L"SETTINGS", 390, 475, 340, 48, panel2, Color::White);
            RegisterLocalizedKey(settingsHomeButton, L"ui.settings");
            settingsHomeButton->Click += gcnew EventHandler(this, &Form1::OnSettingsClick);

            Button^ exitButton = MakeButton(L"EXIT GAME", 430, 540, 260, 44, panel2, Color::White);
            RegisterLocalized(exitButton, L"EXIT GAME", L"???}?C??");
            exitButton->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            exitButton->Click += gcnew EventHandler(this, &Form1::OnExitGame);

            Label^ footer = MakeLabel(L"Press START GAME to choose difficulty and begin your duel.", 170, 650, 780, 24, 9, muted, false);
            RegisterLocalized(footer, L"Press START GAME to choose difficulty and begin your duel.", L"???}?l?C??H?????????}?l??M?C");
            footer->TextAlign = ContentAlignment::MiddleCenter;

            homePanel->Controls->Add(description);
            homePanel->Controls->Add(startButton);
            homePanel->Controls->Add(settingsHomeButton);
            homePanel->Controls->Add(exitButton);
            homePanel->Controls->Add(footer);
            this->Controls->Add(homePanel);
            homePanel->BringToFront();
        }

        void BuildDifficultyScreen()
        {
            difficultyPanel = gcnew Panel();
            difficultyPanel->Size = Drawing::Size(520, 300);
            difficultyPanel->Location = Point(
                (this->ClientSize.Width - difficultyPanel->Width) / 2,
                (this->ClientSize.Height - difficultyPanel->Height) / 2);
            difficultyPanel->BackColor = panel;
            difficultyPanel->BorderStyle = BorderStyle::FixedSingle;

            Label^ title = MakeLabel(L"SELECT CPU DIFFICULTY", 30, 30, 460, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"ui.select.difficulty");
            title->TextAlign = ContentAlignment::MiddleCenter;

            startDifficultyBox = gcnew ComboBox();
            startDifficultyBox->DropDownStyle = ComboBoxStyle::DropDownList;
            startDifficultyBox->Items->AddRange(gcnew array<Object^>{ L"Easy", L"Normal", L"Hard" });
            startDifficultyBox->SelectedIndex = difficulty;
            startDifficultyBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            startDifficultyBox->Location = Point(140, 105);
            startDifficultyBox->Size = Drawing::Size(240, 38);
            startDifficultyBox->BackColor = panel2;
            startDifficultyBox->ForeColor = Color::White;
            startDifficultyBox->FlatStyle = FlatStyle::Flat;

            Button^ confirm = MakeButton(L"CONFIRM", 160, 190, 200, 48, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(confirm, L"ui.confirm");
            confirm->Click += gcnew EventHandler(this, &Form1::OnDifficultyConfirmed);

            difficultyPanel->Controls->Add(title);
            difficultyPanel->Controls->Add(startDifficultyBox);
            difficultyPanel->Controls->Add(confirm);
            this->Controls->Add(difficultyPanel);
            difficultyPanel->Visible = false;
        }

        void OnDifficultyConfirmed(Object^ sender, EventArgs^ e)
        {
            if (startDifficultyBox->SelectedIndex >= 0)
                difficulty = startDifficultyBox->SelectedIndex;
            StartNewGame();
            if (resultPanel != nullptr) resultPanel->Visible = false;
            ClearCardImage(playerCardDisplay);
            ClearCardImage(cpuCardDisplay);
            resultLabel->Text = TextForLanguage(L"Choose a card from your hand", L"??q??P???@?i?d?P");
            resultLabel->ForeColor = gold;
            statusLabel->Text = TextForLanguage(
                L"Tip: items are consumable. Used cards return to the discard pile.",
                L"????G?D??????~?C??ιL???d?P?|?^???P??C");
            UpdateInterface();
            difficultyPanel->Visible = false;
            ShowInitialCompositionScreen();
        }

        void OnHomeDifficultyChanged(Object^ sender, EventArgs^ e)
        {
            if (homeDifficultyBox->SelectedIndex < 0) return;
            difficulty = homeDifficultyBox->SelectedIndex;
            if (settingsDifficultyBox != nullptr)
                settingsDifficultyBox->SelectedIndex = difficulty;
        }

        void OnStartGame(Object^ sender, EventArgs^ e)
        {
            homePanel->Visible = false;
            difficultyPanel->Visible = true;
            difficultyPanel->BringToFront();
        }

        void OnExitGame(Object^ sender, EventArgs^ e)
        {
            Application::Exit();
        }

        Panel^ MakePanel(int x, int y, int w, int h)
        {
            Panel^ p = gcnew Panel();
            p->Location = Point(x, y);
            p->Size = Drawing::Size(w, h);
            p->BackColor = panel;
            p->BorderStyle = BorderStyle::FixedSingle;
            return p;
        }

        Label^ MakeLabel(String^ text, int x, int y, int w, int h, float size, Color color, bool bold)
        {
            Label^ l = gcnew Label();
            l->Text = text;
            l->Location = Point(x, y);
            l->Size = Drawing::Size(w, h);
            l->ForeColor = color;
            l->BackColor = Color::Transparent;
            l->Font = gcnew Drawing::Font(L"Segoe UI", size, bold ? FontStyle::Bold : FontStyle::Regular);
            l->TextAlign = ContentAlignment::MiddleLeft;
            return l;
        }

        Button^ MakeButton(String^ text, int x, int y, int w, int h, Color back, Color fore)
        {
            Button^ b = gcnew Button();
            b->Text = text;
            b->Location = Point(x, y);
            b->Size = Drawing::Size(w, h);
            b->BackColor = back;
            b->ForeColor = fore;
            b->FlatStyle = FlatStyle::Flat;
            b->FlatAppearance->BorderColor = Color::FromArgb(87, 89, 104);
            b->FlatAppearance->MouseOverBackColor = Color::FromArgb(72, 70, 75);
            b->Cursor = Cursors::Hand;
            b->UseVisualStyleBackColor = false;
            return b;
        }

        void UpdateDeckTracker()
        {
            if (battleLog == nullptr) return;

            if (usedCardHistory->Count == 0) {
                battleLog->Text = TextForLanguage(L"No cards have been used yet.", L"尚未使用任何卡牌。");
                return;
            }

            String^ view = L"";
            for each (String^ entry in usedCardHistory)
                view += entry + L"\r\n";
            battleLog->Text = view;
            battleLog->SelectionStart = battleLog->Text->Length;
            battleLog->ScrollToCaret();
        }

        void Log(String^ message)
        {
            // This panel now tracks used cards instead of battle events.
            UpdateDeckTracker();
        }

        String^ ItemIcon(int index)
        {
            return L"";
        }

        void UpdateInterface()
        {
            if (playerHpLabel == nullptr) return;
            UpdateDeckTracker();
            playerHpLabel->Text = String::Format(TextForLanguage(L"PLAYER HP: {0} / 3", L"玩家生命值：{0} / 3"), playerHp);
            cpuHpLabel->Text = String::Format(TextForLanguage(L"CPU HP: {0} / 3", L"CPU 生命值：{0} / 3"), cpuHp);
            roundLabel->Text = String::Format(TextForLanguage(L"ROUND {0:00}", L"第 {0:00} 回合"), roundNumber);
            if (cpuHandFanPanel != nullptr) cpuHandFanPanel->Invalidate();

            for (int i = 0; i < handButtons->Length; ++i) {
                if (i < playerHand->Count && !gameOver) {
                    CardType c = playerHand[i];
                    handButtons[i]->Text = L"";
                    handButtons[i]->Image = CreateCardImage(c);
                    handButtons[i]->ImageAlign = ContentAlignment::MiddleCenter;
                    handButtons[i]->BackColor = Color::Transparent;
                    handButtons[i]->FlatAppearance->BorderSize = 0;
                    handButtons[i]->ForeColor = Color::FromArgb(25, 27, 34);
                    handButtons[i]->AccessibleName = CardName(c);
                    handButtons[i]->Enabled = !roundAwaitingContinue;
                    // Temporarily remove the selected card from the hand area.
                    handButtons[i]->Visible = (i != selectedCardIndex);
                }
                else {
                    handButtons[i]->Text = L"";
                    handButtons[i]->Image = nullptr;
                    handButtons[i]->BackColor = panel2;
                    handButtons[i]->Enabled = false;
                    handButtons[i]->Visible = false;
                }
            }

            if (playCardButton != nullptr) {
                playCardButton->Visible = !gameOver;
                playCardButton->Text = roundAwaitingContinue
                    ? TextForLanguage(L"CONTINUE", L"繼續")
                    : TextForLanguage(L"PLAY CARD", L"出牌");
                playCardButton->Enabled = !gameOver &&
                    (roundAwaitingContinue || (selectedCardIndex >= 0 && selectedCardIndex < playerHand->Count));
            }

            bool canUseItem = !gameOver && !roundAwaitingContinue && !playerUsedItemThisRound;
            itemBoxButton->Enabled = canUseItem;
            itemBoxButton->Text = playerUsedItemThisRound
                ? TextForLanguage(L"ITEM BOX  /  USED THIS ROUND", L"道具箱／本回合已使用")
                : TextForLanguage(L"OPEN ITEM BOX", L"開啟道具箱");
            for (int i = 0; i < itemButtons->Length; ++i) {
                bool used = playerItems[i];
                itemButtons[i]->Enabled = canUseItem && !used;
                itemButtons[i]->BackColor = used ? Color::FromArgb(55, 56, 62) : panel2;
                itemButtons[i]->ForeColor = used ? Color::FromArgb(115, 117, 126) : Color::White;
                itemButtons[i]->Text = (used ? TextForLanguage(L"[USED] ", L"[已使用] ") : L"") + itemNames[i];
            }
            if (!canUseItem) itemBoxPanel->Visible = false;
            playAgainButton->Visible = false;
            if (gameOver) ShowEndGameScreen();
        }

        void OnHandCardClick(Object^ sender, EventArgs^ e)
        {
            if (gameOver || roundAwaitingContinue) return;
            Button^ button = safe_cast<Button^>(sender);
            int index = safe_cast<int>(button->Tag);
            if (index < 0 || index >= playerHand->Count) return;
            selectedCardIndex = index;
            CardType selected = playerHand[index];
            ShowCardBackImage(playerCardDisplay);
            ShowCardBackImage(cpuCardDisplay);
            resultLabel->Text = TextForLanguage(
                L"Card selected. Press PLAY CARD to reveal both cards.",
                L"已選擇卡牌。按下出牌以揭示雙方卡牌。");
            resultLabel->ForeColor = gold;
            statusLabel->Text = TextForLanguage(
                L"Card selected. You can choose another card or press PLAY CARD.",
                L"已選擇卡牌。你可以改選其他卡牌或按下出牌。");
            UpdateInterface();
        }

        void OnPlayCardClick(Object^ sender, EventArgs^ e)
        {
            if (gameOver) return;

            if (roundAwaitingContinue) {
                // Clear the revealed cards before the next round so they cannot be
                // mistaken for the cards currently in either hand.
                roundAwaitingContinue = false;
                selectedCardIndex = -1;
                ClearCardImage(playerCardDisplay);
                ClearCardImage(cpuCardDisplay);
                resultLabel->Text = TextForLanguage(L"Choose a card from your hand", L"請從手牌選擇一張卡牌");
                resultLabel->ForeColor = gold;
                statusLabel->Text = TextForLanguage(
                    L"Previous round cleared. Select an item (optional), then choose a card.",
                    L"上一回合已清除。可選擇使用道具，然後選擇一張卡牌。");
                UpdateInterface();
                return;
            }

            if (selectedCardIndex < 0 || selectedCardIndex >= playerHand->Count) return;
            PlayRound(selectedCardIndex);
        }

        void OnItemBoxClick(Object^ sender, EventArgs^ e)
        {
            if (gameOver || roundAwaitingContinue || playerUsedItemThisRound) return;
            itemBoxPanel->Visible = !itemBoxPanel->Visible;
            if (itemBoxPanel->Visible) itemBoxPanel->BringToFront();
        }

        void OnItemBoxCloseClick(Object^ sender, EventArgs^ e)
        {
            itemBoxPanel->Visible = false;
        }

        void OnItemClick(Object^ sender, EventArgs^ e)
        {
            if (gameOver || roundAwaitingContinue || playerUsedItemThisRound) return;
            Button^ button = safe_cast<Button^>(sender);
            int item = safe_cast<int>(button->Tag);
            if (playerItems[item]) return;
            if (item == 5 && playerHp >= 3) {
                statusLabel->Text = L"Your HP is already full.";
                return;
            }
            if (item == 6 && playerHand->Count == 0) return;
            if (item == 7 && (playerHand->Count == 0 || cpuHand->Count == 0)) return;

            // Item effects can change the hand, so require a fresh card selection afterward.
            selectedCardIndex = -1;
            ClearCardImage(playerCardDisplay);
            ClearCardImage(cpuCardDisplay);
            playerItems[item] = true;
            playerUsedItemThisRound = true;
            switch (item) {
            case 0:
                if (cpuHand->Count > 0) {
                    int i = rng->Next(cpuHand->Count);
                    Log(L"Magnifying Glass reveals one CPU card: " + CardName(cpuHand[i]) + L".");
                }
                break;
            case 1:
                crystalBallActive = true;
                Log(L"Crystal Ball prepared: an unselected CPU card will be removed after the reveal.");
                break;
            case 2:
                if (cpuHand->Count > 0) {
                    int i = rng->Next(cpuHand->Count);
                    CardType removed = cpuHand[i];
                    cpuHand->RemoveAt(i);
                    discardPile->Add(removed);
                    Log(L"Card Cutter removed one card from the CPU hand.");
                }
                break;
            case 3:
                playerBonusDamage = 1;
                Log(L"Cursed Dagger armed: +1 damage on your next win.");
                break;
            case 4:
                playerShield = 1;
                Log(L"Shield activated: the next damage you take is blocked.");
                break;
            case 5:
                playerHp = Math::Min(3, playerHp + 1);
                Log(L"Health Potion restored 1 HP.");
                break;
            case 6:
                if (playerHand->Count > 0) {
                    int i = rng->Next(playerHand->Count);
                    CardType oldCard = playerHand[i];
                    CardType newCard = static_cast<CardType>(rng->Next(3));
                    playerHand[i] = newCard;
                    Log(L"Transformer changed " + CardName(oldCard) + L" into " + CardName(newCard) + L".");
                }
                break;
            case 7:
                if (playerHand->Count > 0 && cpuHand->Count > 0) {
                    int pi = rng->Next(playerHand->Count);
                    int ci = rng->Next(cpuHand->Count);
                    CardType temp = playerHand[pi];
                    playerHand[pi] = cpuHand[ci];
                    cpuHand[ci] = temp;
                    Log(L"Exchanger swapped one random card between the hands.");
                }
                break;
            }
            itemBoxPanel->Visible = false;
            statusLabel->Text = L"Item used: " + itemNames[item] + L". Choose a card to play.";
            UpdateInterface();
        }

        void PlayRound(int playerIndex)
        {
            if (playerHand->Count == 0 || cpuHand->Count == 0) RedealIfNeeded();
            if (playerHand->Count == 0 || cpuHand->Count == 0) return;

            CardType playerCard = playerHand[playerIndex];
            int cpuIndex = ChooseCpuCard();
            CardType cpuCard = cpuHand[cpuIndex];

            // Crystal Ball removes a different, unselected CPU card.
            if (crystalBallActive && cpuHand->Count > 1) {
                crystalBallActive = false;
                List<int>^ candidates = gcnew List<int>();
                for (int i = 0; i < cpuHand->Count; ++i)
                    if (i != cpuIndex) candidates->Add(i);
                int removeIndex = candidates[rng->Next(candidates->Count)];
                CardType removedCard = cpuHand[removeIndex];
                cpuHand->RemoveAt(removeIndex);
                if (removeIndex < cpuIndex) --cpuIndex;
                discardPile->Add(removedCard);
                // Keep the selected CPU card intact; removed card is discarded.
                Log(L"Crystal Ball removed one unselected CPU card.");
            }

            playerHand->RemoveAt(playerIndex);
            selectedCardIndex = -1;
            cpuHand->RemoveAt(cpuIndex);
            discardPile->Add(playerCard);
            discardPile->Add(cpuCard);
            ++usedDeckCounts[static_cast<int>(playerCard)];
            ++usedDeckCounts[static_cast<int>(cpuCard)];
            usedCardHistory->Add(String::Format(L"R{0:00}  PLAYER  {1}", roundNumber, CardName(playerCard)));
            usedCardHistory->Add(String::Format(L"R{0:00}  CPU     {1}", roundNumber, CardName(cpuCard)));

            ShowCardImage(playerCardDisplay, playerCard);
            ShowCardImage(cpuCardDisplay, cpuCard);

            int outcome = CompareCards(playerCard, cpuCard);
            playerHistory[static_cast<int>(playerCard)]++;
            cpuHistory[static_cast<int>(cpuCard)]++;
            hasLastPlayerCard = hasLastCpuCard = true;
            lastPlayerCard = playerCard;
            lastCpuCard = cpuCard;

            if (outcome == 0) {
                resultLabel->Text = L"IT'S A TIE";
                resultLabel->ForeColor = gold;
                Log(L"You played " + CardName(playerCard) + L"; CPU played " + CardName(cpuCard) + L". Tie - no damage.");
                playerBonusDamage = cpuBonusDamage = 0;
            }
            else if (outcome > 0) {
                int damage = 1 + playerBonusDamage;
                resultLabel->Text = L"YOU WIN  /  -" + damage.ToString() + L" CPU HP";
                resultLabel->ForeColor = Color::FromArgb(128, 218, 160);
                ApplyDamage(false, damage);
                Log(L"You played " + CardName(playerCard) + L"; CPU played " + CardName(cpuCard) + L". You win and deal " + damage.ToString() + L" damage.");
                playerBonusDamage = 0;
                cpuBonusDamage = 0;
            }
            else {
                int damage = 1 + cpuBonusDamage;
                resultLabel->Text = L"CPU WINS  /  -" + damage.ToString() + L" YOUR HP";
                resultLabel->ForeColor = Color::FromArgb(241, 115, 126);
                ApplyDamage(true, damage);
                Log(L"You played " + CardName(playerCard) + L"; CPU played " + CardName(cpuCard) + L". CPU wins and deals " + damage.ToString() + L" damage.");
                playerBonusDamage = 0;
                cpuBonusDamage = 0;
            }

            ++roundNumber;
            playerUsedItemThisRound = false;
            cpuUsedItemThisRound = false;
            crystalBallActive = false;

            if (playerHp <= 0 || cpuHp <= 0) {
                gameOver = true;
                resultLabel->Text = cpuHp <= 0 ? L"VICTORY - YOU DEFEATED THE CPU" : L"DEFEAT - THE CPU WINS";
                resultLabel->ForeColor = gold;
                statusLabel->Text = L"Match finished. Press PLAY AGAIN to start a new duel.";
                Log(cpuHp <= 0 ? L"Victory! You won the duel." : L"Defeat. The CPU won the duel.");
                ShowEndGameScreen();
            }
            else {
                if (playerHand->Count == 0 || cpuHand->Count == 0)
                    RedealIfNeeded();
                statusLabel->Text = L"Round complete. Select an item (optional), then play a card.";
            }
            roundAwaitingContinue = !gameOver;
            UpdateInterface();
        }

        void ApplyDamage(bool toPlayer, int damage)
        {
            if (toPlayer) {
                if (playerShield > 0) {
                    --playerShield;
                    Log(L"Your Shield blocked the damage.");
                    return;
                }
                playerHp = Math::Max(0, playerHp - damage);
            }
            else {
                if (cpuShield > 0) {
                    --cpuShield;
                    Log(L"CPU Shield blocked the damage.");
                    return;
                }
                cpuHp = Math::Max(0, cpuHp - damage);
            }
        }

        int ChooseCpuCard()
        {
            if (cpuHand->Count == 1) return 0;
            if (difficulty == 0) return rng->Next(cpuHand->Count);

            // Normal/Hard estimate the player's most frequent previous choice.
            int predicted = 0;
            for (int i = 1; i < 3; ++i)
                if (playerHistory[i] > playerHistory[predicted]) predicted = i;
            if (difficulty == 1 && rng->Next(100) < 55) return rng->Next(cpuHand->Count);

            CardType counter = predicted == 0 ? CardType::Paper :
                (predicted == 1 ? CardType::Scissors : CardType::Rock);
            List<int>^ candidates = gcnew List<int>();
            for (int i = 0; i < cpuHand->Count; ++i)
                if (cpuHand[i] == counter) candidates->Add(i);
            if (candidates->Count > 0) return candidates[rng->Next(candidates->Count)];
            return rng->Next(cpuHand->Count);
        }

        void RedealIfNeeded()
        {
            if (playerHand->Count != 0 && cpuHand->Count != 0) return;
            for each (CardType card in playerHand) discardPile->Add(card);
            for each (CardType card in cpuHand) discardPile->Add(card);
            playerHand->Clear(); cpuHand->Clear();
            if (discardPile->Count == 0) return;
            Shuffle(discardPile);
            int split = (discardPile->Count + 1) / 2;
            for (int i = 0; i < discardPile->Count; ++i)
                (i < split ? playerHand : cpuHand)->Add(discardPile[i]);
            discardPile->Clear();
            Array::Clear(usedDeckCounts, 0, usedDeckCounts->Length);
            usedCardHistory->Clear();
            Log(L"A hand ran out. Remaining cards and the discard pile were shuffled and redealt at random.");
        }

        void OnNewGame(Object^ sender, EventArgs^ e)
        {
            StartNewGame();
            if (playerCardDisplay != nullptr) {
                ClearCardImage(playerCardDisplay);
                ClearCardImage(cpuCardDisplay);
                resultLabel->Text = L"Choose a card from your hand";
                resultLabel->ForeColor = gold;
                statusLabel->Text = L"Tip: items are consumable. Used cards return to the discard pile.";
                UpdateInterface();
                if (initialCompositionPanel != nullptr) ShowInitialCompositionScreen();
            }
        }
    };
}
