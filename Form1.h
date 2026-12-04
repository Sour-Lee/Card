#pragma once

#include <algorithm>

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
            rng = gcnew Random();
            bg = Color::FromArgb(24, 25, 32); panel = Color::FromArgb(36, 38, 48);
            panel2 = Color::FromArgb(48, 50, 62); gold = Color::FromArgb(218, 174, 96);
            muted = Color::FromArgb(174, 178, 192);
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
        ComboBox^ settingsDifficultyBox;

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


        Bitmap^ CreateCardImage(CardType card)
        {
            Bitmap^ image = gcnew Bitmap(150, 105);
            Graphics^ g = Graphics::FromImage(image);
            g->ScaleTransform(0.75f, 0.7777778f);
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            g->Clear(CardColor(card));

            Pen^ darkPen = gcnew Pen(Color::FromArgb(35, 37, 44), 5.0f);
            SolidBrush^ darkBrush = gcnew SolidBrush(Color::FromArgb(35, 37, 44));
            SolidBrush^ lightBrush = gcnew SolidBrush(Color::FromArgb(245, 240, 226));

            if (card == CardType::Rock) {
                array<Point>^ rock = gcnew array<Point>{
                    Point(61, 73), Point(72, 43), Point(103, 29),
                    Point(133, 48), Point(145, 80), Point(122, 99),
                    Point(79, 96)
                };
                g->FillPolygon(darkBrush, rock);
                g->DrawPolygon(gcnew Pen(Color::FromArgb(225, 225, 220), 3.0f), rock);
                g->DrawLine(gcnew Pen(Color::FromArgb(135, 145, 157), 3.0f), 85, 58, 111, 44);
                g->DrawLine(gcnew Pen(Color::FromArgb(135, 145, 157), 3.0f), 111, 44, 130, 63);
            }
            else if (card == CardType::Paper) {
                array<Point>^ sheet = gcnew array<Point>{
                    Point(73, 25), Point(119, 25), Point(139, 45),
                    Point(139, 105), Point(73, 105)
                };
                g->FillPolygon(lightBrush, sheet);
                g->DrawPolygon(darkPen, sheet);
                g->DrawLine(darkPen, 119, 25, 119, 45);
                g->DrawLine(darkPen, 119, 45, 139, 45);
                for (int y = 57; y <= 87; y += 15)
                    g->DrawLine(gcnew Pen(Color::FromArgb(150, 150, 145), 2.0f), 86, y, 124, y);
            }
            else {
                g->DrawLine(darkPen, 84, 43, 128, 91);
                g->DrawLine(darkPen, 128, 43, 84, 91);
                g->DrawEllipse(darkPen, 62, 27, 35, 35);
                g->DrawEllipse(darkPen, 62, 73, 35, 35);
                g->FillEllipse(lightBrush, 72, 37, 15, 15);
                g->FillEllipse(lightBrush, 72, 83, 15, 15);
            }

            Drawing::Font^ captionFont = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            String^ caption = CardName(card);
            SizeF captionSize = g->MeasureString(caption, captionFont);
            g->DrawString(caption, captionFont, darkBrush,
                (200.0f - captionSize.Width) / 2.0f, 108.0f);

            delete captionFont;
            delete darkPen;
            delete darkBrush;
            delete lightBrush;
            delete g;
            return image;
        }

        Bitmap^ CreateCardBackImage()
        {
            Bitmap^ image = gcnew Bitmap(150, 105);
            Graphics^ g = Graphics::FromImage(image);
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            g->Clear(Color::FromArgb(35, 25, 52));
            Rectangle frame(5, 5, 140, 95);
            g->FillRectangle(gcnew SolidBrush(Color::FromArgb(35, 25, 52)), frame);
            g->DrawRectangle(gcnew Pen(Color::FromArgb(224, 181, 99), 4.0f), frame);
            g->DrawRectangle(gcnew Pen(Color::FromArgb(120, 85, 164), 2.0f), 12, 12, 126, 81);
            g->DrawEllipse(gcnew Pen(Color::FromArgb(235, 202, 125), 3.0f), 55, 28, 40, 40);
            g->DrawEllipse(gcnew Pen(Color::FromArgb(135, 105, 190), 2.0f), 63, 36, 24, 24);
            array<Point>^ star = gcnew array<Point>{ Point(75, 18), Point(81, 39), Point(102, 48), Point(81, 57), Point(75, 78), Point(69, 57), Point(48, 48), Point(69, 39) };
            g->DrawPolygon(gcnew Pen(Color::FromArgb(224, 181, 99), 2.0f), star);
            g->DrawLine(gcnew Pen(Color::FromArgb(224, 181, 99), 2.0f), 25, 22, 40, 37);
            g->DrawLine(gcnew Pen(Color::FromArgb(224, 181, 99), 2.0f), 125, 22, 110, 37);
            g->DrawLine(gcnew Pen(Color::FromArgb(224, 181, 99), 2.0f), 25, 82, 40, 67);
            g->DrawLine(gcnew Pen(Color::FromArgb(224, 181, 99), 2.0f), 125, 82, 110, 67);
            delete g;
            return image;
        }

        void ShowCardBackImage(Label^ display)
        {
            if (display->Image != nullptr) { delete display->Image; display->Image = nullptr; }
            display->Text = L"";
            display->Image = CreateCardBackImage();
            display->ImageAlign = ContentAlignment::MiddleCenter;
            display->BackColor = Color::FromArgb(35, 25, 52);
        }

        void DrawCpuHandFan(Object^ sender, PaintEventArgs^ e)
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            int count = cpuHand == nullptr ? 0 : cpuHand->Count;
            if (count == 0) return;
            int cardW = 42, cardH = 62;
            float spread = Math::Min(54.0f, 300.0f / Math::Max(1, count - 1));
            float start = -spread * (count - 1) / 2.0f;
            SolidBrush^ cardBrush = gcnew SolidBrush(Color::FromArgb(35, 25, 52));
            Pen^ borderPen = gcnew Pen(Color::FromArgb(224, 181, 99), 2.0f);
            Pen^ innerPen = gcnew Pen(Color::FromArgb(135, 105, 190), 1.0f);
            Pen^ centerPen = gcnew Pen(Color::FromArgb(235, 202, 125), 1.5f);
            for (int i = 0; i < count; ++i) {
                float angle = start + spread * i;
                Drawing2D::GraphicsState^ state = g->Save();
                float x = cpuHandFanPanel->Width / 2.0f + (i - (count - 1) / 2.0f) * 31.0f;
                float y = 75.0f - Math::Abs(angle) * 0.42f;
                g->TranslateTransform(x, y);
                g->RotateTransform(angle);
                Rectangle card(-cardW / 2, -cardH / 2, cardW, cardH);
                g->FillRectangle(cardBrush, card);
                g->DrawRectangle(borderPen, card);
                g->DrawRectangle(innerPen, -cardW / 2 + 4, -cardH / 2 + 4, cardW - 8, cardH - 8);
                g->DrawEllipse(centerPen, -7, -7, 14, 14);
                g->Restore(state);
                delete state;
            }
            delete cardBrush;
            delete borderPen;
            delete innerPen;
            delete centerPen;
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
            display->BackColor = CardColor(card);
        }

        void ClearCardImage(Label^ display)
        {
            if (display->Image != nullptr) {
                delete display->Image;
                display->Image = nullptr;
            }
            display->Text = L"?";
            display->BackColor = panel2;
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
            this->ClientSize = Drawing::Size(1120, 820);
            this->MinimumSize = Drawing::Size(1080, 850);
            this->BackColor = bg;
            this->ForeColor = Color::White;
            this->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Regular);

            settingsButton = MakeButton(L"SETTINGS", 22, 18, 112, 34, panel2, Color::White);
            settingsButton->Click += gcnew EventHandler(this, &Form1::OnSettingsClick);
            this->Controls->Add(settingsButton);

            // LEFT: duel arena. CPU card is above the player card.
            Panel^ arena = MakePanel(22, 82, 700, 400);
            this->Controls->Add(arena);

            cpuHpLabel = MakeLabel(L"CPU HP: 3 / 3", 42, 96, 220, 28, 14, Color::FromArgb(241, 115, 126), true);
            roundLabel = MakeLabel(L"ROUND 01", 285, 96, 170, 28, 13, gold, true);
            cpuHandCountLabel = MakeLabel(L"5 cards in hand", 500, 99, 190, 22, 9, muted, false);
            roundLabel->TextAlign = ContentAlignment::MiddleCenter;
            cpuHandCountLabel->TextAlign = ContentAlignment::MiddleRight;

            Label^ cpuTitle = MakeLabel(L"OPPONENT CARD", 250, 132, 240, 20, 9, muted, true);
            cpuTitle->TextAlign = ContentAlignment::MiddleCenter;
            cpuCardDisplay = MakeLabel(L"?", 295, 155, 150, 105, 38, Color::White, true);
            cpuCardDisplay->BackColor = panel2;
            cpuCardDisplay->BorderStyle = BorderStyle::FixedSingle;
            cpuCardDisplay->TextAlign = ContentAlignment::MiddleCenter;

            Label^ versus = MakeLabel(L"VS", 300, 267, 140, 42, 25, gold, true);
            versus->TextAlign = ContentAlignment::MiddleCenter;

            Label^ playerTitle = MakeLabel(L"YOUR CARD", 250, 310, 240, 20, 9, muted, true);
            playerTitle->TextAlign = ContentAlignment::MiddleCenter;
            playerCardDisplay = MakeLabel(L"?", 295, 333, 150, 105, 38, Color::White, true);
            playerCardDisplay->BackColor = panel2;
            playerCardDisplay->BorderStyle = BorderStyle::FixedSingle;
            playerCardDisplay->TextAlign = ContentAlignment::MiddleCenter;

            playerHpLabel = MakeLabel(L"PLAYER HP: 3 / 3", 42, 444, 230, 26, 14, Color::FromArgb(128, 218, 160), true);
            playerHandCountLabel = MakeLabel(L"5 cards in hand", 500, 446, 190, 22, 9, muted, false);
            playerHandCountLabel->TextAlign = ContentAlignment::MiddleRight;

            resultLabel = MakeLabel(L"Choose a card from your hand", 160, 487, 420, 26, 12, gold, true);
            resultLabel->TextAlign = ContentAlignment::MiddleCenter;

            this->Controls->Add(cpuHpLabel);
            this->Controls->Add(roundLabel);
            this->Controls->Add(cpuHandCountLabel);
            this->Controls->Add(cpuTitle);
            this->Controls->Add(cpuCardDisplay);
            this->Controls->Add(versus);
            this->Controls->Add(playerTitle);
            this->Controls->Add(playerCardDisplay);
            this->Controls->Add(playerHpLabel);
            this->Controls->Add(playerHandCountLabel);
            this->Controls->Add(resultLabel);

            Label^ handTitle = MakeLabel(L"YOUR HAND  /  SELECT ONE CARD", 28, 523, 450, 22, 10, muted, true);
            this->Controls->Add(handTitle);
            handButtons = gcnew array<Button^>(5);
            for (int i = 0; i < 5; ++i) {
                handButtons[i] = MakeButton(L"", 28 + i * 135, 551, 122, 112, panel2, Color::White);
                handButtons[i]->Font = gcnew Drawing::Font(L"Segoe UI Symbol", 14, FontStyle::Bold);
                handButtons[i]->TextAlign = ContentAlignment::MiddleCenter;
                handButtons[i]->Tag = i;
                handButtons[i]->Click += gcnew EventHandler(this, &Form1::OnHandCardClick);
                this->Controls->Add(handButtons[i]);
            }

            playCardButton = MakeButton(L"PLAY CARD", 205, 681, 330, 54, gold, Color::FromArgb(28, 28, 32));
            playCardButton->Font = gcnew Drawing::Font(L"Segoe UI", 13, FontStyle::Bold);
            playCardButton->Enabled = false;
            playCardButton->Click += gcnew EventHandler(this, &Form1::OnPlayCardClick);
            this->Controls->Add(playCardButton);

            statusLabel = MakeLabel(L"Tip: use one item each round. Hover over an item to read its effect.", 28, 755, 680, 24, 8.5f, muted, false);
            this->Controls->Add(statusLabel);

            // RIGHT: reserved opponent portrait, battle log, and item cards.
            Panel^ portraitPanel = MakePanel(744, 18, 354, 164);
            portraitPanel->BackColor = Color::FromArgb(44, 31, 37);
            this->Controls->Add(portraitPanel);
            Label^ portraitCaption = MakeLabel(L"OPPONENT HAND", 758, 28, 326, 18, 9, gold, true);
            portraitCaption->TextAlign = ContentAlignment::MiddleCenter;
            cpuHandFanPanel = gcnew Panel();
            cpuHandFanPanel->Location = Point(758, 52);
            cpuHandFanPanel->Size = Drawing::Size(326, 118);
            cpuHandFanPanel->BackColor = Color::FromArgb(44, 31, 37);
            cpuHandFanPanel->Paint += gcnew PaintEventHandler(this, &Form1::DrawCpuHandFan);
            this->Controls->Add(portraitCaption);
            this->Controls->Add(cpuHandFanPanel);

            Panel^ logPanel = MakePanel(744, 194, 354, 205);
            this->Controls->Add(logPanel);
            Label^ logTitle = MakeLabel(L"USED CARDS", 752, 203, 338, 22, 10, gold, true);
            logTitle->TextAlign = ContentAlignment::MiddleCenter;
            this->Controls->Add(logTitle);
            battleLog = gcnew TextBox();
            battleLog->Multiline = true;
            battleLog->ReadOnly = true;
            battleLog->ScrollBars = ScrollBars::None;
            battleLog->BorderStyle = BorderStyle::None;
            battleLog->BackColor = panel;
            battleLog->ForeColor = Color::FromArgb(220, 222, 230);
            battleLog->Font = gcnew Drawing::Font(L"Consolas", 10, FontStyle::Bold);
            battleLog->Location = Point(758, 231);
            battleLog->Size = Drawing::Size(326, 155);
            battleLog->TabStop = false;
            this->Controls->Add(battleLog);

            itemBoxButton = MakeButton(L"OPEN ITEM BOX", 752, 445, 338, 58, gold, Color::FromArgb(28, 28, 32));
            itemBoxButton->Font = gcnew Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            itemBoxButton->Click += gcnew EventHandler(this, &Form1::OnItemBoxClick);
            this->Controls->Add(itemBoxButton);

            itemBoxPanel = MakePanel(744, 413, 354, 360);
            itemBoxPanel->Visible = false;
            Label^ itemTitle = MakeLabel(L"ITEM BOX / SELECT AN ITEM", 12, 10, 330, 28, 11, gold, true);
            itemTitle->TextAlign = ContentAlignment::MiddleCenter;
            itemBoxPanel->Controls->Add(itemTitle);

            itemButtons = gcnew array<Button^>(8);
            itemToolTip = gcnew ToolTip();
            itemToolTip->InitialDelay = 350;
            itemToolTip->ReshowDelay = 100;
            itemToolTip->AutoPopDelay = 12000;
            array<String^>^ itemIcons = gcnew array<String^>{
                L"O", L"D", L"X", L"T", L"#", L"+", L"R", L"E"
            };
            for (int i = 0; i < 8; ++i) {
                int col = i % 2;
                int row = i / 2;
                itemButtons[i] = MakeButton(itemIcons[i] + L"  " + itemNames[i],
                    12 + col * 166, 48 + row * 62, 158, 54, panel2, Color::White);
                itemButtons[i]->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
                itemButtons[i]->TextAlign = ContentAlignment::MiddleCenter;
                itemButtons[i]->Tag = i;
                itemButtons[i]->Click += gcnew EventHandler(this, &Form1::OnItemClick);
                itemButtons[i]->FlatAppearance->BorderColor = Color::FromArgb(116, 91, 65);
                itemToolTip->SetToolTip(itemButtons[i], itemNames[i] + L"\r\n" + itemDescriptions[i]);
                itemBoxPanel->Controls->Add(itemButtons[i]);
            }

            itemBoxCloseButton = MakeButton(L"CLOSE", 102, 302, 150, 42, panel2, Color::White);
            itemBoxCloseButton->Click += gcnew EventHandler(this, &Form1::OnItemBoxCloseClick);
            itemBoxPanel->Controls->Add(itemBoxCloseButton);
            this->Controls->Add(itemBoxPanel);

            playAgainButton = MakeButton(L"PLAY AGAIN", 28, 681, 165, 54, gold, Color::FromArgb(28, 28, 32));
            playAgainButton->Visible = false;
            playAgainButton->Click += gcnew EventHandler(this, &Form1::OnNewGame);
            this->Controls->Add(playAgainButton);

            this->KeyPreview = true;
            this->KeyDown += gcnew KeyEventHandler(this, &Form1::OnFormKeyDown);
            BuildSettingsScreen();
            BuildResultScreen();
            BuildInitialCompositionScreen();

            // Explicitly place decorative background panels behind all sibling controls.
            // This prevents panels from covering card displays, labels, buttons, and the log.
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
            initialCompositionPanel->Size = Drawing::Size(760, 500);
            initialCompositionPanel->Location = Point(
                (this->ClientSize.Width - initialCompositionPanel->Width) / 2,
                (this->ClientSize.Height - initialCompositionPanel->Height) / 2);
            initialCompositionPanel->BackColor = Color::FromArgb(30, 32, 42);
            initialCompositionPanel->BorderStyle = BorderStyle::FixedSingle;

            Label^ title = MakeLabel(L"INITIAL CARD COMPOSITION", 30, 20, 700, 42, 22, gold, true);
            title->TextAlign = ContentAlignment::MiddleCenter;
            initialCompositionPanel->Controls->Add(title);

            array<CardType>^ order = gcnew array<CardType>{
                CardType::Rock, CardType::Paper, CardType::Scissors
            };
            initialPlayerCardDisplays = gcnew array<Label^>(3);
            initialCpuCardDisplays = gcnew array<Label^>(3);
            initialPlayerCountLabels = gcnew array<Label^>(3);
            initialCpuCountLabels = gcnew array<Label^>(3);

            Label^ cpuTitle = MakeLabel(L"COMBINED INITIAL DECK", 45, 78, 670, 24, 11, muted, true);
            cpuTitle->TextAlign = ContentAlignment::MiddleCenter;
            initialCompositionPanel->Controls->Add(cpuTitle);

            for (int i = 0; i < 3; ++i) {
                int x = 115 + i * 190;

                initialCpuCardDisplays[i] = MakeLabel(L"", x, 108, 150, 105, 10, Color::White, true);
                initialCpuCardDisplays[i]->BorderStyle = BorderStyle::FixedSingle;
                initialCompositionPanel->Controls->Add(initialCpuCardDisplays[i]);

                initialCpuCountLabels[i] = MakeLabel(L"", x, 225, 130, 24, 11, Color::White, true);
                initialCpuCountLabels[i]->Visible = false;

                initialPlayerCardDisplays[i] = MakeLabel(L"", x, 298, 150, 105, 10, Color::White, true);
                initialPlayerCardDisplays[i]->BorderStyle = BorderStyle::FixedSingle;
                initialPlayerCardDisplays[i]->Visible = false;

                initialPlayerCountLabels[i] = MakeLabel(L"", x, 392, 130, 24, 11, Color::White, true);
                initialPlayerCountLabels[i]->TextAlign = ContentAlignment::MiddleCenter;
                initialPlayerCountLabels[i]->Visible = false;
            }

            initialCompositionConfirmButton = MakeButton(
                L"CONFIRM", 570, 438, 150, 42, gold, Color::FromArgb(28, 28, 32));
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
                initialCpuCountLabels[i]->Text = L"";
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
            resultTitleLabel->TextAlign = ContentAlignment::MiddleCenter;
            resultDetailLabel = MakeLabel(L"You defeated the opponent.", 45, 125, 470, 52, 13, Color::White, false);
            resultDetailLabel->TextAlign = ContentAlignment::MiddleCenter;

            Button^ againButton = MakeButton(L"PLAY AGAIN", 70, 235, 190, 52, gold, Color::FromArgb(28, 28, 32));
            againButton->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            againButton->Click += gcnew EventHandler(this, &Form1::OnNewGame);

            Button^ homeButton = MakeButton(L"RETURN TO HOME", 300, 235, 190, 52, panel2, Color::White);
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
            resultTitleLabel->Text = won ? L"VICTORY" : L"DEFEAT";
            resultTitleLabel->ForeColor = won
                ? Color::FromArgb(128, 218, 160)
                : Color::FromArgb(241, 115, 126);
            resultDetailLabel->Text = won
                ? L"You defeated the CPU opponent."
                : L"Your HP has reached zero. The CPU wins this duel.";
            resultPanel->Visible = true;
            resultPanel->BringToFront();
        }

        void OnReturnHome(Object^ sender, EventArgs^ e)
        {
            if (resultPanel != nullptr) resultPanel->Visible = false;
            if (settingsPanel != nullptr) settingsPanel->Visible = false;
            homePanel->Visible = true;
            homePanel->BringToFront();
        }

        void BuildSettingsScreen()
        {
            settingsPanel = gcnew Panel();
            settingsPanel->Size = Drawing::Size(520, 330);
            settingsPanel->Location = Point(
                (this->ClientSize.Width - settingsPanel->Width) / 2,
                (this->ClientSize.Height - settingsPanel->Height) / 2);
            settingsPanel->BackColor = panel;
            settingsPanel->BorderStyle = BorderStyle::FixedSingle;

            Label^ title = MakeLabel(L"GAME SETTINGS", 30, 25, 460, 42, 22, gold, true);
            title->TextAlign = ContentAlignment::MiddleCenter;

            Button^ homeButton = MakeButton(L"RETURN TO HOME", 35, 95, 215, 48, panel2, Color::White);
            homeButton->Click += gcnew EventHandler(this, &Form1::OnReturnHome);

            Button^ restartButton = MakeButton(L"START NEW GAME", 270, 95, 215, 48, gold, Color::FromArgb(28, 28, 32));
            restartButton->Click += gcnew EventHandler(this, &Form1::OnStartNewGameFromSettings);

            Label^ difficultyTitle = MakeLabel(L"NEW GAME DIFFICULTY", 35, 180, 450, 28, 11, muted, true);
            difficultyTitle->TextAlign = ContentAlignment::MiddleCenter;

            settingsDifficultyBox = gcnew ComboBox();
            settingsDifficultyBox->DropDownStyle = ComboBoxStyle::DropDownList;
            settingsDifficultyBox->Items->AddRange(gcnew array<Object^>{ L"Easy", L"Normal", L"Hard" });
            settingsDifficultyBox->SelectedIndex = difficulty;
            settingsDifficultyBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            settingsDifficultyBox->Location = Point(140, 220);
            settingsDifficultyBox->Size = Drawing::Size(240, 38);
            settingsDifficultyBox->BackColor = panel2;
            settingsDifficultyBox->ForeColor = Color::White;
            settingsDifficultyBox->FlatStyle = FlatStyle::Flat;

            Label^ hint = MakeLabel(L"Difficulty takes effect when starting a new game.", 25, 280, 470, 22, 9, muted, false);
            hint->TextAlign = ContentAlignment::MiddleCenter;

            settingsPanel->Controls->Add(title);
            settingsPanel->Controls->Add(homeButton);
            settingsPanel->Controls->Add(restartButton);
            settingsPanel->Controls->Add(difficultyTitle);
            settingsPanel->Controls->Add(settingsDifficultyBox);
            settingsPanel->Controls->Add(hint);
            settingsPanel->Visible = false;
            this->Controls->Add(settingsPanel);
            settingsPanel->BringToFront();
        }

        void OnSettingsClick(Object^ sender, EventArgs^ e)
        {
            if (homePanel != nullptr && homePanel->Visible) return;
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
            resultLabel->Text = L"Choose a card from your hand";
            resultLabel->ForeColor = gold;
            statusLabel->Text = L"Tip: items are consumable. Used cards return to the discard pile.";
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
            description->TextAlign = ContentAlignment::MiddleCenter;

            Label^ difficultyTitle = MakeLabel(L"CPU DIFFICULTY", 405, 365, 310, 26, 11, gold, true);
            difficultyTitle->TextAlign = ContentAlignment::MiddleCenter;

            homeDifficultyBox = gcnew ComboBox();
            homeDifficultyBox->DropDownStyle = ComboBoxStyle::DropDownList;
            homeDifficultyBox->Items->AddRange(gcnew array<Object^>{ L"Easy", L"Normal", L"Hard" });
            homeDifficultyBox->SelectedIndex = difficulty;
            homeDifficultyBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            homeDifficultyBox->Location = Point(440, 398);
            homeDifficultyBox->Size = Drawing::Size(240, 38);
            homeDifficultyBox->BackColor = panel2;
            homeDifficultyBox->ForeColor = Color::White;
            homeDifficultyBox->FlatStyle = FlatStyle::Flat;
            homeDifficultyBox->SelectedIndexChanged += gcnew EventHandler(this, &Form1::OnHomeDifficultyChanged);

            Button^ startButton = MakeButton(L"START GAME", 390, 475, 340, 58, gold, Color::FromArgb(28, 28, 32));
            startButton->Font = gcnew Drawing::Font(L"Segoe UI", 14, FontStyle::Bold);
            startButton->Click += gcnew EventHandler(this, &Form1::OnStartGame);

            Button^ exitButton = MakeButton(L"EXIT GAME", 430, 550, 260, 44, panel2, Color::White);
            exitButton->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            exitButton->Click += gcnew EventHandler(this, &Form1::OnExitGame);

            Label^ footer = MakeLabel(L"Choose a difficulty, then begin your duel.", 170, 650, 780, 24, 9, muted, false);
            footer->TextAlign = ContentAlignment::MiddleCenter;

            homePanel->Controls->Add(description);
            homePanel->Controls->Add(difficultyTitle);
            homePanel->Controls->Add(homeDifficultyBox);
            homePanel->Controls->Add(startButton);
            homePanel->Controls->Add(exitButton);
            homePanel->Controls->Add(footer);
            this->Controls->Add(homePanel);
            homePanel->BringToFront();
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
            if (homeDifficultyBox->SelectedIndex >= 0)
                difficulty = homeDifficultyBox->SelectedIndex;
            if (settingsDifficultyBox != nullptr)
                settingsDifficultyBox->SelectedIndex = difficulty;

            StartNewGame();
            if (resultPanel != nullptr) resultPanel->Visible = false;
            if (playerCardDisplay != nullptr) {
                ClearCardImage(playerCardDisplay);
                ClearCardImage(cpuCardDisplay);
                resultLabel->Text = L"Choose a card from your hand";
                resultLabel->ForeColor = gold;
                statusLabel->Text = L"Tip: items are consumable. Used cards return to the discard pile.";
                UpdateInterface();
            }
            homePanel->Visible = false;
            ShowInitialCompositionScreen();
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
                battleLog->Text = L"No cards have been used yet.";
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
            array<String^>^ icons = gcnew array<String^>{
                L"O", L"D", L"X", L"T", L"#", L"+", L"R", L"E"
            };
            return icons[index];
        }

        void UpdateInterface()
        {
            if (playerHpLabel == nullptr) return;
            UpdateDeckTracker();
            playerHpLabel->Text = String::Format(L"PLAYER HP: {0} / 3", playerHp);
            cpuHpLabel->Text = String::Format(L"CPU HP: {0} / 3", cpuHp);
            roundLabel->Text = String::Format(L"ROUND {0:00}", roundNumber);
            playerHandCountLabel->Text = String::Format(L"{0} cards in hand", playerHand->Count);
            cpuHandCountLabel->Text = String::Format(L"{0} cards in hand", cpuHand->Count);
            if (cpuHandFanPanel != nullptr) cpuHandFanPanel->Invalidate();

            for (int i = 0; i < handButtons->Length; ++i) {
                if (i < playerHand->Count && !gameOver) {
                    CardType c = playerHand[i];
                    handButtons[i]->Text = L"";
                    handButtons[i]->Image = CreateCardImage(c);
                    handButtons[i]->ImageAlign = ContentAlignment::MiddleCenter;
                    handButtons[i]->BackColor = CardColor(c);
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
                playCardButton->Text = roundAwaitingContinue ? L"CONTINUE" : L"PLAY CARD";
                playCardButton->Enabled = !gameOver &&
                    (roundAwaitingContinue || (selectedCardIndex >= 0 && selectedCardIndex < playerHand->Count));
            }

            bool canUseItem = !gameOver && !roundAwaitingContinue && !playerUsedItemThisRound;
            itemBoxButton->Enabled = canUseItem;
            itemBoxButton->Text = playerUsedItemThisRound ? L"ITEM BOX  /  USED THIS ROUND" : L"OPEN ITEM BOX";
            for (int i = 0; i < itemButtons->Length; ++i) {
                bool used = playerItems[i];
                itemButtons[i]->Enabled = canUseItem && !used;
                itemButtons[i]->BackColor = used ? Color::FromArgb(55, 56, 62) : panel2;
                itemButtons[i]->ForeColor = used ? Color::FromArgb(115, 117, 126) : Color::White;
                String^ icon = ItemIcon(i);
                itemButtons[i]->Text = (used ? L"[USED] " : icon + L"  ") + itemNames[i];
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
            resultLabel->Text = L"Card selected. Press PLAY CARD to reveal both cards.";
            resultLabel->ForeColor = gold;
            statusLabel->Text = L"Card selected. You can choose another card or press PLAY CARD.";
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
                resultLabel->Text = L"Choose a card from your hand";
                resultLabel->ForeColor = gold;
                statusLabel->Text = L"Previous round cleared. Select an item (optional), then choose a card.";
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
