#pragma once

#include "Data/Strings.h"
#include "GameLogic/MapGenerator.h"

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
            localizedKeys = gcnew Dictionary<Control^, String^>();
            CardDuel::Strings::SetLanguage(CardDuel::Language::En);
            rng = gcnew Random();
            bg = Color::FromArgb(24, 17, 22); panel = Color::FromArgb(48, 29, 31);
            panel2 = Color::FromArgb(67, 39, 39); gold = Color::FromArgb(226, 177, 112);
            muted = Color::FromArgb(205, 169, 139);
            LoadCardImages();
            InitializeGame();
            BuildInterface();
            BuildHomeScreen();
            UpdateInterface();
        }

    protected:
        ~Form1()
        {
            if (components) delete components;
            // Cached card images are shared by many controls; release them once here.
            if (cardImages != nullptr)
                for (int i = 0; i < cardImages->Length; ++i)
                    if (cardImages[i] != nullptr) delete cardImages[i];
            if (cardBackImage != nullptr) delete cardBackImage;
            if (fanBackImage != nullptr) delete fanBackImage;
        }

    private:
        System::ComponentModel::Container^ components;
        Random^ rng;
        List<CardType>^ playerHand;
        List<CardType>^ cpuHand;
        List<CardType>^ discardPile;
        array<bool>^ playerItems;
        array<bool>^ cpuItems;
        array<String^>^ itemKeys;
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
        Bitmap^ cardBackImage;
        Bitmap^ fanBackImage;

        Label^ playerHpLabel;
        Label^ cpuHpLabel;
        Label^ roundLabel;
        Panel^ initialCompositionPanel;
        Button^ initialCompositionConfirmButton;
        array<Label^>^ initialCpuCardDisplays;
        array<Label^>^ initialCpuCountLabels;
        Label^ playerCardDisplay;
        Label^ cpuCardDisplay;
        Panel^ cpuHandFanPanel;
        Label^ resultLabel;
        Label^ statusLabel;
        TextBox^ battleLog;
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
        ComboBox^ settingsDifficultyBox;
        ComboBox^ settingsLanguageBox;
        ComboBox^ startDifficultyBox;
        Panel^ difficultyPanel;
        Dictionary<Control^, String^>^ localizedKeys;

        CardDuel::GameMap^ gameMap;
        CardDuel::MapNode^ currentNode;
        Panel^ mapPanel;
        Label^ mapHpLabel;
        Label^ mapStatusLabel;
        Dictionary<CardDuel::MapNode^, Button^>^ mapButtons;
        Button^ resultAgainButton;
        Button^ resultContinueButton;
        int runHp;
        int runDifficulty;
        literal int RestHeal = 2;


        // ------------------------------------------------------------------
        // Text helpers
        // ------------------------------------------------------------------
        String^ Tr(String^ key)
        {
            return CardDuel::Strings::Get(key);
        }

        String^ CardName(CardType card)
        {
            if (card == CardType::Rock) return Tr(L"card.rock");
            if (card == CardType::Paper) return Tr(L"card.paper");
            return Tr(L"card.scissors");
        }

        String^ ItemName(int index)
        {
            return Tr(L"item." + itemKeys[index] + L".name");
        }

        String^ ItemDesc(int index)
        {
            return Tr(L"item." + itemKeys[index] + L".desc");
        }

        void RegisterLocalizedKey(Control^ control, String^ key)
        {
            localizedKeys[control] = key;
            control->Text = Tr(key);
        }

        void AddNote(String^ note)
        {
            if (roundNote == nullptr || roundNote->Length == 0) roundNote = note;
            else roundNote = roundNote + L"  |  " + note;
        }

        // ------------------------------------------------------------------
        // Map
        // ------------------------------------------------------------------
        Point NodeCenter(CardDuel::MapNode^ n)
        {
            int mid = this->ClientSize.Width / 2;
            int cx = (n->Floor == CardDuel::GameMap::Floors - 1)
                ? mid
                : mid + (int)((n->Col - (CardDuel::GameMap::Cols - 1) / 2.0) * 190);
            int cy = 620 - n->Floor * 115;
            return Point(cx, cy);
        }

        void BuildMapScreen()
        {
            mapPanel = gcnew Panel();
            mapPanel->Dock = DockStyle::Fill;
            mapPanel->BackColor = bg;
            mapPanel->Paint += gcnew PaintEventHandler(this, &Form1::DrawMapEdges);

            Label^ title = MakeLabel(L"", 120, 16, 880, 40, 20, gold, true);
            RegisterLocalizedKey(title, L"map.title");
            title->TextAlign = ContentAlignment::MiddleCenter;

            mapStatusLabel = MakeLabel(L"", 120, 58, 880, 24, 11, muted, true);
            mapStatusLabel->TextAlign = ContentAlignment::MiddleCenter;

            mapHpLabel = MakeLabel(L"", 30, 22, 240, 28, 13, Color::FromArgb(128, 218, 160), true);

            mapPanel->Controls->Add(title);
            mapPanel->Controls->Add(mapStatusLabel);
            mapPanel->Controls->Add(mapHpLabel);
            mapButtons = gcnew Dictionary<CardDuel::MapNode^, Button^>();
            mapPanel->Visible = false;
            this->Controls->Add(mapPanel);
        }

        void RebuildMapButtons()
        {
            for each (KeyValuePair<CardDuel::MapNode^, Button^> kv in mapButtons) {
                localizedKeys->Remove(kv.Value);
                mapPanel->Controls->Remove(kv.Value);
                delete kv.Value;
            }
            mapButtons->Clear();

            for each (CardDuel::MapNode ^ n in gameMap->Nodes) {
                bool isBoss = n->Type == CardDuel::MapNodeType::Boss;
                int size = isBoss ? 96 : 76;
                Point c = NodeCenter(n);
                Button^ b = MakeButton(L"", c.X - size / 2, c.Y - size / 2, size, size, panel2, Color::White);
                b->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
                b->Tag = n;
                b->Click += gcnew EventHandler(this, &Form1::OnMapNodeClick);
                String^ key = isBoss ? L"map.boss"
                    : (n->Type == CardDuel::MapNodeType::Rest ? L"map.rest" : L"map.battle");
                RegisterLocalizedKey(b, key);
                mapPanel->Controls->Add(b);
                mapButtons->Add(n, b);
            }
        }

        bool IsSelectable(CardDuel::MapNode^ n)
        {
            if (currentNode == nullptr) return n->Floor == 0;
            return currentNode->Next->Contains(n);
        }

        void RefreshMap()
        {
            for each (KeyValuePair<CardDuel::MapNode^, Button^> kv in mapButtons) {
                CardDuel::MapNode^ n = kv.Key;
                Button^ b = kv.Value;
                bool sel = IsSelectable(n);
                b->Enabled = sel;
                if (n == currentNode) {
                    b->BackColor = gold; b->ForeColor = Color::FromArgb(28, 28, 32);
                }
                else if (n->Visited) {
                    b->BackColor = Color::FromArgb(55, 56, 62); b->ForeColor = Color::FromArgb(115, 117, 126);
                }
                else if (sel) {
                    b->BackColor = panel2; b->ForeColor = Color::White;
                    b->FlatAppearance->BorderColor = gold;
                }
                else {
                    b->BackColor = panel; b->ForeColor = muted;
                }
            }
            mapHpLabel->Text = String::Format(Tr(L"map.hp"), runHp);
            mapPanel->Invalidate();
        }

        void DrawMapEdges(Object^ sender, PaintEventArgs^ e)
        {
            if (gameMap == nullptr) return;
            Graphics^ g = e->Graphics;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            Pen^ dimPen = gcnew Pen(Color::FromArgb(110, 80, 80), 3.0f);
            Pen^ hotPen = gcnew Pen(gold, 4.0f);
            for each (CardDuel::MapNode ^ n in gameMap->Nodes)
                for each (CardDuel::MapNode ^ nx in n->Next) {
                    bool hot = (n == currentNode) || (n->Visited && nx->Visited);
                    g->DrawLine(hot ? hotPen : dimPen, NodeCenter(n), NodeCenter(nx));
                }
            delete dimPen;
            delete hotPen;
        }

        void StartRun()
        {
            runHp = 3;
            currentNode = nullptr;
            gameMap = CardDuel::GameMap::Generate(rng);
            RebuildMapButtons();
            mapStatusLabel->Text = L"";
            ShowMapScreen();
        }

        void ShowMapScreen()
        {
            resultPanel->Visible = false;
            itemBoxPanel->Visible = false;
            initialCompositionPanel->Visible = false;
            RefreshMap();
            mapPanel->Visible = true;
            mapPanel->BringToFront();
            settingsPanel->BringToFront();
        }

        void OnMapNodeClick(Object^ sender, EventArgs^ e)
        {
            CardDuel::MapNode^ node = safe_cast<CardDuel::MapNode^>(safe_cast<Button^>(sender)->Tag);
            if (!IsSelectable(node)) return;
            currentNode = node;
            node->Visited = true;

            if (node->Type == CardDuel::MapNodeType::Rest) {
                int before = runHp;
                runHp = Math::Min(3, runHp + RestHeal);
                mapStatusLabel->Text = String::Format(Tr(L"map.rest.healed"), runHp - before);
                RefreshMap();
                return;
            }
            mapStatusLabel->Text = L"";
            mapPanel->Visible = false;
            StartBattle(node->Type == CardDuel::MapNodeType::Boss);
        }

        void StartBattle(bool boss)
        {
            difficulty = boss ? 2 : runDifficulty;   // Boss 固定困難
            StartNewGame();
            ResetBoardDisplay();
            ShowInitialCompositionScreen();
        }

        void OnResultContinue(Object^ sender, EventArgs^ e)
        {
            runHp = playerHp;       // 帶著剩餘 HP 回地圖
            ShowMapScreen();
        }

        // ------------------------------------------------------------------
        // Game setup
        // ------------------------------------------------------------------
        
        void InitializeGame()
        {
            runHp = 3;
            runDifficulty = 0;
            playerHand = gcnew List<CardType>();
            cpuHand = gcnew List<CardType>();
            discardPile = gcnew List<CardType>();
            playerItems = gcnew array<bool>(8);
            cpuItems = gcnew array<bool>(8);
            playerHistory = gcnew array<int>(3);
            usedDeckCounts = gcnew array<int>(3);
            playerInitialCounts = gcnew array<int>(3);
            cpuInitialCounts = gcnew array<int>(3);
            deckTotals = gcnew array<int>(3);
            usedCardHistory = gcnew List<array<int>^>();
            roundNote = L"";
            itemKeys = gcnew array<String^>{
                L"magnifier", L"crystalball", L"cardcutter", L"dagger",
                L"shield", L"potion", L"transformer", L"exchanger"
            };
            StartNewGame();
        }

        void StartNewGame()
        {
            playerHp = runHp;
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
            roundNote = L"";
            Array::Clear(playerItems, 0, playerItems->Length);
            Array::Clear(cpuItems, 0, cpuItems->Length);
            // The CPU never peeks at hidden cards, so it cannot use these two items.
            cpuItems[0] = true;
            cpuItems[1] = true;
            Array::Clear(playerHistory, 0, playerHistory->Length);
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
            for (int i = 0; i < 3; ++i)
                deckTotals[i] = playerInitialCounts[i] + cpuInitialCounts[i];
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

        int CompareCards(CardType a, CardType b)
        {
            if (a == b) return 0;
            if ((a == CardType::Rock && b == CardType::Scissors) ||
                (a == CardType::Scissors && b == CardType::Paper) ||
                (a == CardType::Paper && b == CardType::Rock)) return 1;
            return -1;
        }

        // ------------------------------------------------------------------
        // Assets
        // ------------------------------------------------------------------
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

        void LoadCardImages()
        {
            cardImages = gcnew array<Bitmap^>(3);
            cardImages[0] = LoadScaledAsset(L"Assets\\Cards\\card_rock.png", 75, 105);
            cardImages[1] = LoadScaledAsset(L"Assets\\Cards\\card_paper.png", 75, 105);
            cardImages[2] = LoadScaledAsset(L"Assets\\Cards\\card_scissors.png", 75, 105);
            cardBackImage = LoadScaledAsset(L"Assets\\Cards\\card_back.png", 75, 105);
            fanBackImage = LoadScaledAsset(L"Assets\\Cards\\card_back.png", 56, 82);
        }

        void ShowCardBackImage(Label^ display)
        {
            display->Image = cardBackImage;
            display->Text = cardBackImage == nullptr ? L"?" : L"";
            display->ImageAlign = ContentAlignment::MiddleCenter;
            display->BackColor = panel;
            display->Visible = true;
        }

        void ShowCardImage(Label^ display, CardType card)
        {
            Bitmap^ img = cardImages[static_cast<int>(card)];
            display->Image = img;
            display->Text = img == nullptr ? CardName(card) : L"";
            display->ImageAlign = ContentAlignment::MiddleCenter;
            display->BackColor = Color::Transparent;
            display->Visible = true;
        }

        void ClearCardImage(Label^ display)
        {
            display->Image = nullptr;
            display->Text = L"";
            display->BackColor = panel;
            display->Visible = false;
        }

        void DrawCpuHandFan(Object^ sender, PaintEventArgs^ e)
        {
            int count = cpuHand == nullptr ? 0 : cpuHand->Count;
            if (count == 0 || fanBackImage == nullptr) return;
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
                g->DrawImage(fanBackImage, Rectangle(-cardW / 2, -cardH / 2, cardW, cardH));
                g->Restore(state);
            }
        }

        // ------------------------------------------------------------------
        // Language
        // ------------------------------------------------------------------
        void FillDifficultyItems(ComboBox^ box)
        {
            if (box == nullptr) return;
            int selected = box->SelectedIndex;
            box->Items->Clear();
            box->Items->Add(Tr(L"ui.easy"));
            box->Items->Add(Tr(L"ui.normal"));
            box->Items->Add(Tr(L"ui.hard"));
            box->SelectedIndex = selected >= 0 ? selected : difficulty;
        }

        void ApplyLanguage()
        {
            for each (KeyValuePair<Control^, String^> entry in localizedKeys)
                entry.Key->Text = Tr(entry.Value);

            this->Text = Tr(L"ui.title");
            FillDifficultyItems(settingsDifficultyBox);
            FillDifficultyItems(startDifficultyBox);

            if (itemButtons != nullptr && itemToolTip != nullptr)
                for (int i = 0; i < itemButtons->Length; ++i)
                    itemToolTip->SetToolTip(itemButtons[i], ItemName(i) + L"\r\n" + ItemDesc(i));
            if (!roundAwaitingContinue && !gameOver && resultLabel != nullptr && selectedCardIndex < 0)
                resultLabel->Text = L"";
            UpdateInterface();
        }

        void OnLanguageChanged(Object^ sender, EventArgs^ e)
        {
            if (settingsLanguageBox == nullptr || settingsLanguageBox->SelectedIndex < 0) return;
            CardDuel::Strings::SetLanguage(
                settingsLanguageBox->SelectedIndex == 1 ? CardDuel::Language::ZhTW : CardDuel::Language::En);
            ApplyLanguage();
        }

        // ------------------------------------------------------------------
        // UI construction
        // ------------------------------------------------------------------
        void BuildInterface()
        {
            this->SuspendLayout();
            this->Text = Tr(L"ui.title");
            this->StartPosition = FormStartPosition::CenterScreen;
            this->ClientSize = Drawing::Size(1120, 735);
            this->MinimumSize = this->Size;
            this->BackColor = bg;
            this->ForeColor = Color::White;
            this->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Regular);

            Color portraitColor = Color::FromArgb(43, 27, 31);

            settingsButton = MakeButton(L"", 22, 18, 112, 34, panel2, Color::White);
            RegisterLocalizedKey(settingsButton, L"ui.settings");
            settingsButton->Click += gcnew EventHandler(this, &Form1::OnSettingsClick);
            this->Controls->Add(settingsButton);

            // ===== LEFT: arena (22,62)-(722,482) =====
            Panel^ arena = MakePanel(22, 62, 700, 420);
            this->Controls->Add(arena);

            roundLabel = MakeLabel(L"", 287, 72, 170, 28, 13, gold, true);
            roundLabel->BackColor = panel;
            roundLabel->TextAlign = ContentAlignment::MiddleCenter;

            cpuHpLabel = MakeLabel(L"", 510, 72, 190, 28, 14, Color::FromArgb(241, 115, 126), true);
            cpuHpLabel->BackColor = panel;

            cpuCardDisplay = MakeLabel(L"", 334, 118, 75, 105, 12, Color::White, true);
            cpuCardDisplay->BackColor = panel;
            cpuCardDisplay->BorderStyle = BorderStyle::None;
            cpuCardDisplay->TextAlign = ContentAlignment::MiddleCenter;
            cpuCardDisplay->Visible = false;

            resultLabel = MakeLabel(L"", 112, 232, 520, 28, 12, gold, true);
            resultLabel->BackColor = panel;
            resultLabel->TextAlign = ContentAlignment::MiddleCenter;

            // Secondary message line: item effects, CPU item use, and shield blocks.
            statusLabel = MakeLabel(L"", 62, 260, 620, 20, 9.5f, muted, true);
            statusLabel->BackColor = panel;
            statusLabel->TextAlign = ContentAlignment::MiddleCenter;

            playerCardDisplay = MakeLabel(L"", 334, 284, 75, 105, 12, Color::White, true);
            playerCardDisplay->BackColor = panel;
            playerCardDisplay->BorderStyle = BorderStyle::None;
            playerCardDisplay->TextAlign = ContentAlignment::MiddleCenter;
            playerCardDisplay->Visible = false;

            playerHpLabel = MakeLabel(L"", 42, 436, 280, 26, 14, Color::FromArgb(128, 218, 160), true);
            playerHpLabel->BackColor = panel;

            this->Controls->Add(roundLabel);
            this->Controls->Add(cpuHpLabel);
            this->Controls->Add(cpuCardDisplay);
            this->Controls->Add(resultLabel);
            this->Controls->Add(statusLabel);
            this->Controls->Add(playerCardDisplay);
            this->Controls->Add(playerHpLabel);

            // ===== LEFT: hand (y 498-636) =====
            Label^ handTitle = MakeLabel(L"", 28, 498, 450, 22, 10, muted, true);
            RegisterLocalizedKey(handTitle, L"ui.hand.select");
            this->Controls->Add(handTitle);
            handButtons = gcnew array<Button^>(5);
            for (int i = 0; i < 5; ++i) {
                handButtons[i] = MakeButton(L"", 28 + i * 135, 524, 122, 112, panel2, Color::White);
                handButtons[i]->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
                handButtons[i]->TextAlign = ContentAlignment::MiddleCenter;
                handButtons[i]->Tag = i;
                handButtons[i]->Click += gcnew EventHandler(this, &Form1::OnHandCardClick);
                this->Controls->Add(handButtons[i]);
            }

            playCardButton = MakeButton(L"", 28, 652, 507, 54, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(playCardButton, L"ui.playcard");
            playCardButton->Font = gcnew Drawing::Font(L"Segoe UI", 13, FontStyle::Bold);
            playCardButton->Enabled = false;
            playCardButton->Click += gcnew EventHandler(this, &Form1::OnPlayCardClick);
            this->Controls->Add(playCardButton);

            // ===== RIGHT: opponent hand (744,62)-(1098,232) =====
            Panel^ portraitPanel = MakePanel(744, 62, 354, 170);
            portraitPanel->BackColor = portraitColor;
            this->Controls->Add(portraitPanel);

            Label^ portraitCaption = MakeLabel(L"", 758, 70, 326, 18, 9, gold, true);
            RegisterLocalizedKey(portraitCaption, L"ui.opponent.hand");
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
            Label^ logTitle = MakeLabel(L"", 752, 252, 338, 22, 10, gold, true);
            RegisterLocalizedKey(logTitle, L"ui.used.cards");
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
            itemBoxButton = MakeButton(L"", 744, 652, 354, 54, gold, Color::FromArgb(28, 28, 32));
            itemBoxButton->Font = gcnew Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            itemBoxButton->Click += gcnew EventHandler(this, &Form1::OnItemBoxClick);
            this->Controls->Add(itemBoxButton);

            // Item box popup covers only the used-cards area, never the button.
            itemBoxPanel = MakePanel(744, 244, 354, 332);
            itemBoxPanel->Visible = false;
            Label^ itemTitle = MakeLabel(L"", 12, 8, 330, 28, 11, gold, true);
            RegisterLocalizedKey(itemTitle, L"ui.item.title");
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
                itemButtons[i] = MakeButton(ItemName(i),
                    12 + col * 166, 44 + row * 60, 158, 52, panel2, Color::White);
                itemButtons[i]->Font = gcnew Drawing::Font(L"Segoe UI", 8.0f, FontStyle::Bold);
                itemButtons[i]->TextAlign = ContentAlignment::MiddleLeft;
                itemButtons[i]->Image = LoadScaledAsset(L"Assets\\Items\\" + itemAssets[i], 40, 40);
                itemButtons[i]->ImageAlign = ContentAlignment::MiddleLeft;
                itemButtons[i]->TextImageRelation = TextImageRelation::ImageBeforeText;
                itemButtons[i]->Tag = i;
                itemButtons[i]->Click += gcnew EventHandler(this, &Form1::OnItemClick);
                itemButtons[i]->FlatAppearance->BorderColor = Color::FromArgb(132, 78, 65);
                itemToolTip->SetToolTip(itemButtons[i], ItemName(i) + L"\r\n" + ItemDesc(i));
                itemBoxPanel->Controls->Add(itemButtons[i]);
            }

            itemBoxCloseButton = MakeButton(L"", 102, 284, 150, 36, panel2, Color::White);
            RegisterLocalizedKey(itemBoxCloseButton, L"ui.close");
            itemBoxCloseButton->Click += gcnew EventHandler(this, &Form1::OnItemBoxCloseClick);
            itemBoxPanel->Controls->Add(itemBoxCloseButton);
            this->Controls->Add(itemBoxPanel);

            this->KeyPreview = true;
            this->KeyDown += gcnew KeyEventHandler(this, &Form1::OnFormKeyDown);
            BuildSettingsScreen();
            BuildResultScreen();
            BuildInitialCompositionScreen();
            BuildDifficultyScreen();
            BuildMapScreen();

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

            Label^ title = MakeLabel(L"", 20, 20, 660, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"ui.initial.title");
            title->TextAlign = ContentAlignment::MiddleCenter;
            initialCompositionPanel->Controls->Add(title);

            initialCpuCardDisplays = gcnew array<Label^>(3);
            initialCpuCountLabels = gcnew array<Label^>(3);

            Label^ subtitle = MakeLabel(L"", 20, 78, 660, 24, 11, muted, true);
            RegisterLocalizedKey(subtitle, L"ui.initial.combined");
            subtitle->TextAlign = ContentAlignment::MiddleCenter;
            initialCompositionPanel->Controls->Add(subtitle);

            for (int i = 0; i < 3; ++i) {
                int x = 85 + i * 190;

                initialCpuCardDisplays[i] = MakeLabel(L"", x, 108, 150, 105, 10, Color::White, true);
                initialCpuCardDisplays[i]->BackColor = Color::Transparent;
                initialCpuCardDisplays[i]->BorderStyle = BorderStyle::None;
                initialCpuCardDisplays[i]->TextAlign = ContentAlignment::MiddleCenter;
                initialCompositionPanel->Controls->Add(initialCpuCardDisplays[i]);

                initialCpuCountLabels[i] = MakeLabel(L"", x, 218, 150, 24, 11, Color::White, true);
                initialCpuCountLabels[i]->TextAlign = ContentAlignment::MiddleCenter;
                initialCompositionPanel->Controls->Add(initialCpuCountLabels[i]);
            }

            initialCompositionConfirmButton = MakeButton(
                L"", 530, 250, 150, 42, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(initialCompositionConfirmButton, L"ui.confirm");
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

            // Title/detail text is set in ShowEndGameScreen (depends on win or loss).
            resultTitleLabel = MakeLabel(Tr(L"ui.victory"), 35, 42, 490, 70, 32, Color::FromArgb(128, 218, 160), true);
            resultTitleLabel->TextAlign = ContentAlignment::MiddleCenter;
            resultDetailLabel = MakeLabel(Tr(L"ui.victory.detail"), 45, 125, 470, 52, 13, Color::White, false);
            resultDetailLabel->TextAlign = ContentAlignment::MiddleCenter;

            resultAgainButton = MakeButton(L"", 70, 235, 190, 52, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(resultAgainButton, L"ui.play.again");
            resultAgainButton->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            resultAgainButton->Click += gcnew EventHandler(this, &Form1::OnNewGame);

            resultContinueButton = MakeButton(L"", 70, 235, 190, 52, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(resultContinueButton, L"ui.continue");
            resultContinueButton->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            resultContinueButton->Click += gcnew EventHandler(this, &Form1::OnResultContinue);
            resultContinueButton->Visible = false;

            Button^ homeButton = MakeButton(L"", 300, 235, 190, 52, panel2, Color::White);
            RegisterLocalizedKey(homeButton, L"ui.return.home");
            homeButton->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            homeButton->Click += gcnew EventHandler(this, &Form1::OnReturnHome);

            resultPanel->Controls->Add(resultTitleLabel);
            resultPanel->Controls->Add(resultDetailLabel);
            resultPanel->Controls->Add(resultAgainButton);
            resultPanel->Controls->Add(resultContinueButton);
            resultPanel->Controls->Add(homeButton);
            this->Controls->Add(resultPanel);
            resultPanel->BringToFront();
        }

        void ShowEndGameScreen()
        {
            if (resultPanel == nullptr) return;

            bool won = cpuHp <= 0;
            bool bossWin = won && currentNode != nullptr && currentNode->Type == CardDuel::MapNodeType::Boss;
            bool midWin = won && !bossWin;

            resultTitleLabel->Text = won ? Tr(L"ui.victory") : Tr(L"ui.defeat");
            resultTitleLabel->ForeColor = won ? Color::FromArgb(128, 218, 160) : Color::FromArgb(241, 115, 126);
            resultDetailLabel->Text = bossWin ? Tr(L"map.run.clear")
                : (won ? Tr(L"ui.victory.detail") : Tr(L"ui.defeat.detail"));
            resultAgainButton->Visible = !midWin;
            resultContinueButton->Visible = midWin;
            resultPanel->Visible = true;
            resultPanel->BringToFront();
        }

        void OnReturnHome(Object^ sender, EventArgs^ e)
        {
            if (resultPanel != nullptr) resultPanel->Visible = false;
            if (settingsPanel != nullptr) settingsPanel->Visible = false;
            if (difficultyPanel != nullptr) difficultyPanel->Visible = false;
            if (initialCompositionPanel != nullptr) initialCompositionPanel->Visible = false;
            if (mapPanel != nullptr) mapPanel->Visible = false;
            homePanel->Visible = true;
            homePanel->BringToFront();
        }

        void BuildSettingsScreen()
        {
            settingsPanel = gcnew Panel();
            settingsPanel->Size = Drawing::Size(520, 430);
            settingsPanel->Location = Point(
                (this->ClientSize.Width - settingsPanel->Width) / 2,
                (this->ClientSize.Height - settingsPanel->Height) / 2);
            settingsPanel->BackColor = panel;
            settingsPanel->BorderStyle = BorderStyle::FixedSingle;

            Label^ title = MakeLabel(L"", 30, 25, 460, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"ui.settings.title");
            title->TextAlign = ContentAlignment::MiddleCenter;

            Button^ homeButton = MakeButton(L"", 35, 90, 215, 48, panel2, Color::White);
            RegisterLocalizedKey(homeButton, L"ui.return.home");
            homeButton->Click += gcnew EventHandler(this, &Form1::OnReturnHome);

            Button^ restartButton = MakeButton(L"", 270, 90, 215, 48, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(restartButton, L"ui.start.new");
            restartButton->Click += gcnew EventHandler(this, &Form1::OnStartNewGameFromSettings);

            Label^ languageTitle = MakeLabel(L"", 35, 155, 450, 28, 11, muted, true);
            RegisterLocalizedKey(languageTitle, L"ui.language");
            languageTitle->TextAlign = ContentAlignment::MiddleCenter;

            settingsLanguageBox = gcnew ComboBox();
            settingsLanguageBox->DropDownStyle = ComboBoxStyle::DropDownList;
            settingsLanguageBox->Items->AddRange(gcnew array<Object^>{ L"English", L"繁體中文" });
            settingsLanguageBox->SelectedIndex =
                CardDuel::Strings::GetLanguage() == CardDuel::Language::ZhTW ? 1 : 0;
            settingsLanguageBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            settingsLanguageBox->Location = Point(140, 188);
            settingsLanguageBox->Size = Drawing::Size(240, 38);
            settingsLanguageBox->BackColor = panel2;
            settingsLanguageBox->ForeColor = Color::White;
            settingsLanguageBox->FlatStyle = FlatStyle::Flat;
            settingsLanguageBox->SelectedIndexChanged += gcnew EventHandler(this, &Form1::OnLanguageChanged);

            Label^ difficultyTitle = MakeLabel(L"", 35, 245, 450, 28, 11, muted, true);
            RegisterLocalizedKey(difficultyTitle, L"ui.settings.difficulty");
            difficultyTitle->TextAlign = ContentAlignment::MiddleCenter;

            settingsDifficultyBox = gcnew ComboBox();
            settingsDifficultyBox->DropDownStyle = ComboBoxStyle::DropDownList;
            settingsDifficultyBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            settingsDifficultyBox->Location = Point(140, 278);
            settingsDifficultyBox->Size = Drawing::Size(240, 38);
            settingsDifficultyBox->BackColor = panel2;
            settingsDifficultyBox->ForeColor = Color::White;
            settingsDifficultyBox->FlatStyle = FlatStyle::Flat;
            FillDifficultyItems(settingsDifficultyBox);

            Label^ hint = MakeLabel(L"", 25, 330, 470, 22, 9, muted, false);
            RegisterLocalizedKey(hint, L"ui.settings.hint");
            hint->TextAlign = ContentAlignment::MiddleCenter;

            Button^ backButton = MakeButton(L"", 160, 368, 200, 40, panel2, Color::White);
            RegisterLocalizedKey(backButton, L"ui.back");
            backButton->Click += gcnew EventHandler(this, &Form1::OnSettingsBackClick);

            settingsPanel->Controls->Add(title);
            settingsPanel->Controls->Add(homeButton);
            settingsPanel->Controls->Add(restartButton);
            settingsPanel->Controls->Add(languageTitle);
            settingsPanel->Controls->Add(settingsLanguageBox);
            settingsPanel->Controls->Add(difficultyTitle);
            settingsPanel->Controls->Add(settingsDifficultyBox);
            settingsPanel->Controls->Add(hint);
            settingsPanel->Controls->Add(backButton);
            settingsPanel->Visible = false;
            this->Controls->Add(settingsPanel);
            settingsPanel->BringToFront();
        }

        void OnSettingsClick(Object^ sender, EventArgs^ e)
        {
            settingsPanel->Visible = !settingsPanel->Visible;
            if (settingsPanel->Visible) settingsPanel->BringToFront();
        }

        void OnSettingsBackClick(Object^ sender, EventArgs^ e)
        {
            settingsPanel->Visible = false;
        }

        void OnFormKeyDown(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode == Keys::Escape) {
                if (!settingsPanel->Visible && homePanel != nullptr && homePanel->Visible) return;
                settingsPanel->Visible = !settingsPanel->Visible;
                if (settingsPanel->Visible) settingsPanel->BringToFront();
                e->Handled = true;
            }
        }

        void ResetBoardDisplay()
        {
            ClearCardImage(playerCardDisplay);
            ClearCardImage(cpuCardDisplay);
            resultLabel->Text = L"";
            resultLabel->ForeColor = gold;
            statusLabel->Text = L"";
            UpdateInterface();
        }


        void BuildHomeScreen()
        {
            homePanel = gcnew Panel();
            homePanel->Dock = DockStyle::Fill;
            homePanel->BackColor = bg;

            Label^ titleLabel = MakeLabel(L"", 120, 150, 880, 80, 32, gold, true);
            RegisterLocalizedKey(titleLabel, L"ui.title");
            titleLabel->TextAlign = ContentAlignment::MiddleCenter;

            Label^ description = MakeLabel(L"", 170, 270, 780, 30, 11, Color::FromArgb(205, 207, 216), false);
            RegisterLocalizedKey(description, L"ui.home.desc");
            description->TextAlign = ContentAlignment::MiddleCenter;

            Button^ startButton = MakeButton(L"", 390, 400, 340, 58, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(startButton, L"ui.start");
            startButton->Font = gcnew Drawing::Font(L"Segoe UI", 14, FontStyle::Bold);
            startButton->Click += gcnew EventHandler(this, &Form1::OnStartGame);

            Button^ settingsHomeButton = MakeButton(L"", 390, 475, 340, 48, panel2, Color::White);
            RegisterLocalizedKey(settingsHomeButton, L"ui.settings");
            settingsHomeButton->Click += gcnew EventHandler(this, &Form1::OnSettingsClick);

            Button^ exitButton = MakeButton(L"", 430, 540, 260, 44, panel2, Color::White);
            RegisterLocalizedKey(exitButton, L"ui.exit");
            exitButton->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            exitButton->Click += gcnew EventHandler(this, &Form1::OnExitGame);

            Label^ footer = MakeLabel(L"", 170, 650, 780, 24, 9, muted, false);
            RegisterLocalizedKey(footer, L"ui.home.footer");
            footer->TextAlign = ContentAlignment::MiddleCenter;

            homePanel->Controls->Add(titleLabel);
            homePanel->Controls->Add(description);
            homePanel->Controls->Add(startButton);
            homePanel->Controls->Add(settingsHomeButton);
            homePanel->Controls->Add(exitButton);
            homePanel->Controls->Add(footer);
            this->Controls->Add(homePanel);
            homePanel->BringToFront();
            // Settings panel must stay above the home panel.
            settingsPanel->BringToFront();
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

            Label^ title = MakeLabel(L"", 30, 30, 460, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"ui.select.difficulty");
            title->TextAlign = ContentAlignment::MiddleCenter;

            startDifficultyBox = gcnew ComboBox();
            startDifficultyBox->DropDownStyle = ComboBoxStyle::DropDownList;
            startDifficultyBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            startDifficultyBox->Location = Point(140, 105);
            startDifficultyBox->Size = Drawing::Size(240, 38);
            startDifficultyBox->BackColor = panel2;
            startDifficultyBox->ForeColor = Color::White;
            startDifficultyBox->FlatStyle = FlatStyle::Flat;
            FillDifficultyItems(startDifficultyBox);

            Button^ confirm = MakeButton(L"", 160, 190, 200, 48, gold, Color::FromArgb(28, 28, 32));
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
                runDifficulty = startDifficultyBox->SelectedIndex;
            if (settingsDifficultyBox != nullptr)
                settingsDifficultyBox->SelectedIndex = runDifficulty;
            difficultyPanel->Visible = false;
            StartRun();
        }

        void OnStartGame(Object^ sender, EventArgs^ e)
        {
            homePanel->Visible = false;
            difficultyPanel->Visible = true;
            difficultyPanel->BringToFront();
        }

        void OnStartNewGameFromSettings(Object^ sender, EventArgs^ e)
        {
            if (settingsDifficultyBox->SelectedIndex >= 0)
                runDifficulty = settingsDifficultyBox->SelectedIndex;
            if (startDifficultyBox != nullptr)
                startDifficultyBox->SelectedIndex = runDifficulty;
            settingsPanel->Visible = false;
            if (homePanel != nullptr) homePanel->Visible = false;
            if (difficultyPanel != nullptr) difficultyPanel->Visible = false;
            StartRun();
        }

        void OnNewGame(Object^ sender, EventArgs^ e)
        {
            StartRun();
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

        // ------------------------------------------------------------------
        // UI refresh
        // ------------------------------------------------------------------
        void UpdateDeckTracker()
        {
            if (battleLog == nullptr) return;

            if (usedCardHistory->Count == 0) {
                battleLog->Text = Tr(L"ui.cards.none");
                return;
            }

            String^ view = L"";
            for each (array<int>^ entry in usedCardHistory) {
                if (entry[1] < 0)
                    view += Tr(L"ui.round.marker") + L"\r\n";
                else
                    view += String::Format(L"R{0:00}  {1,-8}{2}",
                        entry[0],
                        Tr(entry[1] == 1 ? L"ui.player" : L"ui.cpu"),
                        CardName(static_cast<CardType>(entry[2]))) + L"\r\n";
            }
            battleLog->Text = view;
            battleLog->SelectionStart = battleLog->Text->Length;
            battleLog->ScrollToCaret();
        }

        void UpdateInterface()
        {
            if (playerHpLabel == nullptr) return;
            UpdateDeckTracker();
            playerHpLabel->Text = String::Format(Tr(L"ui.hp.player"), playerHp);
            cpuHpLabel->Text = String::Format(Tr(L"ui.hp.cpu"), cpuHp);
            roundLabel->Text = String::Format(Tr(L"ui.round"), roundNumber);
            if (cpuHandFanPanel != nullptr) cpuHandFanPanel->Invalidate();

            for (int i = 0; i < handButtons->Length; ++i) {
                if (i < playerHand->Count && !gameOver) {
                    CardType c = playerHand[i];
                    Bitmap^ img = cardImages[static_cast<int>(c)];
                    handButtons[i]->Text = img == nullptr ? CardName(c) : L"";
                    handButtons[i]->Image = img;
                    handButtons[i]->ImageAlign = ContentAlignment::MiddleCenter;
                    handButtons[i]->BackColor = img == nullptr ? panel2 : Color::Transparent;
                    handButtons[i]->FlatAppearance->BorderSize = img == nullptr ? 1 : 0;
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
                playCardButton->Text = roundAwaitingContinue ? Tr(L"ui.continue") : Tr(L"ui.playcard");
                playCardButton->Enabled = !gameOver &&
                    (roundAwaitingContinue || (selectedCardIndex >= 0 && selectedCardIndex < playerHand->Count));
            }

            bool canUseItem = !gameOver && !roundAwaitingContinue && !playerUsedItemThisRound;
            itemBoxButton->Enabled = canUseItem;
            itemBoxButton->Text = playerUsedItemThisRound ? Tr(L"ui.item.used") : Tr(L"ui.item.box");
            for (int i = 0; i < itemButtons->Length; ++i) {
                bool used = playerItems[i];
                itemButtons[i]->Enabled = canUseItem && !used;
                itemButtons[i]->BackColor = used ? Color::FromArgb(55, 56, 62) : panel2;
                itemButtons[i]->ForeColor = used ? Color::FromArgb(115, 117, 126) : Color::White;
                itemButtons[i]->Text = (used ? Tr(L"ui.used.tag") : L"") + ItemName(i);
            }
            if (!canUseItem) itemBoxPanel->Visible = false;
            if (gameOver) ShowEndGameScreen();
        }

        // ------------------------------------------------------------------
        // Player actions
        // ------------------------------------------------------------------
        void OnHandCardClick(Object^ sender, EventArgs^ e)
        {
            if (gameOver || roundAwaitingContinue) return;
            Button^ button = safe_cast<Button^>(sender);
            int index = safe_cast<int>(button->Tag);
            if (index < 0 || index >= playerHand->Count) return;
            selectedCardIndex = index;
            ShowCardBackImage(playerCardDisplay);
            ShowCardBackImage(cpuCardDisplay);
            resultLabel->Text = L"";
            resultLabel->ForeColor = gold;
            statusLabel->Text = L"";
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
                resultLabel->Text = L"";
                resultLabel->ForeColor = gold;
                statusLabel->Text = L"";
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

        // Pick a card type different from `old`.
        CardType DifferentCard(CardType old)
        {
            return static_cast<CardType>((static_cast<int>(old) + 1 + rng->Next(2)) % 3);
        }

        void OnItemClick(Object^ sender, EventArgs^ e)
        {
            if (gameOver || roundAwaitingContinue || playerUsedItemThisRound) return;
            Button^ button = safe_cast<Button^>(sender);
            int item = safe_cast<int>(button->Tag);
            if (playerItems[item]) return;
            if (item == 5 && playerHp >= 3) {
                statusLabel->Text = Tr(L"msg.hp.full");
                return;
            }
            if (item == 2 && cpuHand->Count == 0) return;
            if (item == 6 && playerHand->Count == 0) return;
            if (item == 7 && (playerHand->Count == 0 || cpuHand->Count == 0)) return;

            // Item effects can change the hand, so require a fresh card selection afterward.
            selectedCardIndex = -1;
            ClearCardImage(playerCardDisplay);
            ClearCardImage(cpuCardDisplay);
            resultLabel->Text = L"";
            resultLabel->ForeColor = gold;
            playerItems[item] = true;
            playerUsedItemThisRound = true;
            String^ message = L"";
            switch (item) {
            case 0:
                if (cpuHand->Count > 0) {
                    int i = rng->Next(cpuHand->Count);
                    message = String::Format(Tr(L"msg.magnifier"), CardName(cpuHand[i]));
                    resultLabel->Text = message;
                }
                break;
            case 1:
                crystalBallActive = true;
                message = Tr(L"msg.crystal");
                break;
            case 2: {
                int i = rng->Next(cpuHand->Count);
                CardType removed = cpuHand[i];
                cpuHand->RemoveAt(i);
                discardPile->Add(removed);
                message = Tr(L"msg.cutter");
                break;
            }
            case 3:
                playerBonusDamage = 1;
                message = Tr(L"msg.dagger");
                break;
            case 4:
                playerShield = 1;
                message = Tr(L"msg.shield");
                break;
            case 5:
                playerHp = Math::Min(3, playerHp + 1);
                message = Tr(L"msg.potion");
                break;
            case 6: {
                int i = rng->Next(playerHand->Count);
                CardType oldCard = playerHand[i];
                CardType newCard = DifferentCard(oldCard);
                playerHand[i] = newCard;
                message = String::Format(Tr(L"msg.transformer"), CardName(oldCard), CardName(newCard));
                break;
            }
            case 7: {
                int pi = rng->Next(playerHand->Count);
                int ci = rng->Next(cpuHand->Count);
                CardType temp = playerHand[pi];
                playerHand[pi] = cpuHand[ci];
                cpuHand[ci] = temp;
                message = Tr(L"msg.exchanger");
                break;
            }
            }
            itemBoxPanel->Visible = false;
            statusLabel->Text = message;
            UpdateInterface();
        }

        // ------------------------------------------------------------------
        // Round resolution
        // ------------------------------------------------------------------
        void PlayRound(int playerIndex)
        {
            roundNote = L"";

            // A hand ran out (e.g. via Card Cutter): redeal and ask for a fresh selection,
            // because the old hand index is no longer valid.
            if (playerHand->Count == 0 || cpuHand->Count == 0) {
                RedealIfNeeded();
                selectedCardIndex = -1;
                ClearCardImage(playerCardDisplay);
                ClearCardImage(cpuCardDisplay);
                resultLabel->Text = L"";
                resultLabel->ForeColor = gold;
                statusLabel->Text = roundNote;
                UpdateInterface();
                return;
            }
            if (playerIndex < 0 || playerIndex >= playerHand->Count) {
                selectedCardIndex = -1;
                UpdateInterface();
                return;
            }

            // CPU may use one item before choosing its card (may shift playerIndex).
            CpuUseItem(playerIndex);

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
                AddNote(Tr(L"msg.crystal.removed"));
            }

            playerHand->RemoveAt(playerIndex);
            selectedCardIndex = -1;
            cpuHand->RemoveAt(cpuIndex);
            discardPile->Add(playerCard);
            discardPile->Add(cpuCard);
            ++usedDeckCounts[static_cast<int>(playerCard)];
            ++usedDeckCounts[static_cast<int>(cpuCard)];
            usedCardHistory->Add(gcnew array<int>{ roundNumber, 1, static_cast<int>(playerCard) });
            usedCardHistory->Add(gcnew array<int>{ roundNumber, 0, static_cast<int>(cpuCard) });

            ShowCardImage(playerCardDisplay, playerCard);
            ShowCardImage(cpuCardDisplay, cpuCard);

            int outcome = CompareCards(playerCard, cpuCard);
            playerHistory[static_cast<int>(playerCard)]++;

            if (outcome == 0) {
                resultLabel->Text = Tr(L"ui.tie");
                resultLabel->ForeColor = gold;
            }
            else if (outcome > 0) {
                int dealt = ApplyDamage(false, 1 + playerBonusDamage);
                resultLabel->Text = String::Format(Tr(L"ui.round.win"), dealt);
                resultLabel->ForeColor = Color::FromArgb(128, 218, 160);
            }
            else {
                int dealt = ApplyDamage(true, 1 + cpuBonusDamage);
                resultLabel->Text = String::Format(Tr(L"ui.round.lose"), dealt);
                resultLabel->ForeColor = Color::FromArgb(241, 115, 126);
            }
            // Bonus damage only lasts for the round it was armed in.
            playerBonusDamage = cpuBonusDamage = 0;

            ++roundNumber;
            playerUsedItemThisRound = false;
            cpuUsedItemThisRound = false;
            crystalBallActive = false;

            if (playerHp <= 0 || cpuHp <= 0) {
                gameOver = true;
                resultLabel->Text = cpuHp <= 0 ? Tr(L"ui.victory.line") : Tr(L"ui.defeat.line");
                resultLabel->ForeColor = gold;
                statusLabel->Text = roundNote;
                ShowEndGameScreen();
            }
            else {
                if (playerHand->Count == 0 || cpuHand->Count == 0)
                    RedealIfNeeded();
                statusLabel->Text = roundNote;
            }
            roundAwaitingContinue = !gameOver;
            UpdateInterface();
        }

        // Returns the damage actually dealt (0 if a shield blocked it).
        int ApplyDamage(bool toPlayer, int damage)
        {
            if (toPlayer) {
                if (playerShield > 0) {
                    --playerShield;
                    AddNote(String::Format(Tr(L"log.shield"), Tr(L"ui.player")));
                    return 0;
                }
                playerHp = Math::Max(0, playerHp - damage);
            }
            else {
                if (cpuShield > 0) {
                    --cpuShield;
                    AddNote(String::Format(Tr(L"log.shield"), Tr(L"ui.cpu")));
                    return 0;
                }
                cpuHp = Math::Max(0, cpuHp - damage);
            }
            return damage;
        }

        // ------------------------------------------------------------------
        // CPU
        // ------------------------------------------------------------------
        void CpuUseItem(int% playerIndex)
        {
            if (cpuUsedItemThisRound) return;
            int chance = difficulty == 0 ? 10 : (difficulty == 1 ? 25 : 40);
            if (rng->Next(100) >= chance) return;

            // Only items that do not need hidden information and make sense right now.
            List<int>^ options = gcnew List<int>();
            if (!cpuItems[2] && playerHand->Count > 1) options->Add(2);
            if (!cpuItems[3]) options->Add(3);
            if (!cpuItems[4]) options->Add(4);
            if (!cpuItems[5] && cpuHp < 3) options->Add(5);
            if (!cpuItems[6] && cpuHand->Count > 0) options->Add(6);
            if (!cpuItems[7] && playerHand->Count > 1 && cpuHand->Count > 0) options->Add(7);
            if (options->Count == 0) return;

            int item = options[rng->Next(options->Count)];
            cpuItems[item] = true;
            cpuUsedItemThisRound = true;
            AddNote(String::Format(Tr(L"msg.cpu.used"), ItemName(item)));

            // Indices of player cards other than the one already selected.
            List<int>^ others = gcnew List<int>();
            for (int i = 0; i < playerHand->Count; ++i)
                if (i != playerIndex) others->Add(i);

            switch (item) {
            case 2: {
                int removeIndex = others[rng->Next(others->Count)];
                discardPile->Add(playerHand[removeIndex]);
                playerHand->RemoveAt(removeIndex);
                if (removeIndex < playerIndex) --playerIndex;
                break;
            }
            case 3:
                cpuBonusDamage = 1;
                break;
            case 4:
                cpuShield = 1;
                break;
            case 5:
                cpuHp = Math::Min(3, cpuHp + 1);
                break;
            case 6: {
                int i = rng->Next(cpuHand->Count);
                cpuHand[i] = DifferentCard(cpuHand[i]);
                break;
            }
            case 7: {
                int pi = others[rng->Next(others->Count)];
                int ci = rng->Next(cpuHand->Count);
                CardType temp = playerHand[pi];
                playerHand[pi] = cpuHand[ci];
                cpuHand[ci] = temp;
                break;
            }
            }
        }

        // Choose the CPU card that does best against the weighted guess of the player's card.
        int BestCounter(array<double>^ weights)
        {
            double bestScore = -1e9;
            List<int>^ best = gcnew List<int>();
            for (int i = 0; i < cpuHand->Count; ++i) {
                double score = 0;
                for (int t = 0; t < 3; ++t)
                    score += weights[t] * CompareCards(cpuHand[i], static_cast<CardType>(t));
                if (score > bestScore + 1e-9) {
                    bestScore = score;
                    best->Clear();
                    best->Add(i);
                }
                else if (Math::Abs(score - bestScore) <= 1e-9) {
                    best->Add(i);
                }
            }
            return best[rng->Next(best->Count)];
        }

        int ChooseCpuCard()
        {
            int n = cpuHand->Count;
            if (n == 1) return 0;
            if (difficulty == 0) return rng->Next(n);

            array<double>^ weights = gcnew array<double>(3);
            if (difficulty == 1) {
                // Normal: half random, otherwise lean on the player's past choices.
                if (rng->Next(100) < 55) return rng->Next(n);
                for (int t = 0; t < 3; ++t) weights[t] = 1.0 + playerHistory[t];
                return BestCounter(weights);
            }

            // Hard: estimate what could still be in the player's hand using only public
            // information (deck composition, the CPU's own hand and the discard pile),
            // then weight it by the player's past tendencies.
            array<int>^ cpuCount = gcnew array<int>(3);
            array<int>^ discardCount = gcnew array<int>(3);
            for each (CardType c in cpuHand) ++cpuCount[static_cast<int>(c)];
            for each (CardType c in discardPile) ++discardCount[static_cast<int>(c)];
            double sum = 0;
            for (int t = 0; t < 3; ++t) {
                int remaining = Math::Max(0, deckTotals[t] - cpuCount[t] - discardCount[t]);
                weights[t] = remaining * (1.0 + 0.5 * playerHistory[t]);
                sum += weights[t];
            }
            if (sum <= 0)
                for (int t = 0; t < 3; ++t) weights[t] = 1.0;
            return BestCounter(weights);
        }

        void RedealIfNeeded()
        {
            if (playerHand->Count != 0 && cpuHand->Count != 0) return;
            for each (CardType card in playerHand) discardPile->Add(card);
            for each (CardType card in cpuHand) discardPile->Add(card);
            playerHand->Clear(); cpuHand->Clear();
            if (discardPile->Count == 0) return;
            Shuffle(discardPile);
            // With an odd number of cards, randomly decide who gets the extra one.
            int half = discardPile->Count / 2;
            int playerCount = half + ((discardPile->Count % 2 == 1 && rng->Next(2) == 0) ? 1 : 0);
            for (int i = 0; i < discardPile->Count; ++i)
                (i < playerCount ? playerHand : cpuHand)->Add(discardPile[i]);
            discardPile->Clear();
            Array::Clear(usedDeckCounts, 0, usedDeckCounts->Length);
            // Keep the history so the last round stays visible; just mark the redeal.
            usedCardHistory->Add(gcnew array<int>{ 0, -1, -1 });
            AddNote(Tr(L"log.redeal"));
        }

    };
}
