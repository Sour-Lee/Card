#include "pch.h"
#include "Form1.h"

namespace CppCLRWinFormsProject
{
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;
    using CardDuel::CardType;
    using CardDuel::ItemType;

void Form1::OnHandCardClick(Object^ sender, EventArgs^ e) {
            if (gameOver || roundAwaitingContinue) return;
            Button^ button = safe_cast<Button^>(sender);
            int index = safe_cast<int>(button->Tag);
            if (index < 0 || index >= playerHand->Count) return;
            selectedCardIndex = index;
            ShowCardBackImage(playerCardDisplay);
            ShowCardBackImage(cpuCardDisplay);
            resultLabel->Text = L"";
            resultLabel->ForeColor = gold;
            if (!purpleImpPreparationPending) statusLabel->Text = L"";
            UpdateInterface();
        }

void Form1::OnPlayCardClick(Object^ sender, EventArgs^ e) {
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

            // Purple Imp announces its spell before either card is revealed.
            // The player gets another action to prepare or change the selected card.
            if (!purpleImpPreparationPending && enemyAbilityLogic->ShouldSwapCards(roundNumber)) {
                purpleImpPreparationPending = true;
                statusLabel->Text = CardDuel::Strings::GetLanguage() == CardDuel::Language::ZhTW
                    ? L"惡魔正在詠唱咒語……"
                    : L"The demon is chanting a spell...";
                UpdateInterface();
                return;
            }
            PlayRound(selectedCardIndex);
        }

void Form1::OnItemBoxClick(Object^ sender, EventArgs^ e) {
            bool onMap = mapPanel != nullptr && mapPanel->Visible;
            if (gameOver && !onMap) return;
            itemBoxPanel->Visible = !itemBoxPanel->Visible;
            if (itemBoxPanel->Visible) {
                RefreshItemButtons();
                itemBoxPanel->BringToFront();
            }
        }

void Form1::OnItemBoxCloseClick(Object^ sender, EventArgs^ e) {
            itemBoxPanel->Visible = false;
        }

CardType Form1::DifferentCard(CardType old) {
            return static_cast<CardType>((static_cast<int>(old) + 1 + rng->Next(2)) % 3);
        }

void Form1::OnItemClick(Object^ sender, EventArgs^ e) {
            if (gameOver || roundAwaitingContinue || playerUsedItemThisRound ||
                (mapPanel != nullptr && mapPanel->Visible)) return;
            Button^ button = safe_cast<Button^>(sender);
            int itemIndex = safe_cast<int>(button->Tag);
            ItemType item = CardDuel::ItemDatabase::FromIndex(itemIndex);
            if (playerItemCounts[itemIndex] <= 0) return;
            if (item == ItemType::Potion && playerHp >= MaxHp) {
                statusLabel->Text = Tr(L"msg.hp.full");
                return;
            }
            if (item == ItemType::CrystalBall && cpuHand->Count <= 1) return;
            if (item == ItemType::CardCutter && cpuHand->Count == 0) return;
            if (item == ItemType::Transformer && playerHand->Count == 0) return;
            if (item == ItemType::Exchanger && (playerHand->Count == 0 || cpuHand->Count == 0)) return;

            // Item effects can change the hand, so require a fresh card selection afterward.
            selectedCardIndex = -1;
            ClearCardImage(playerCardDisplay);
            ClearCardImage(cpuCardDisplay);
            resultLabel->Text = L"";
            resultLabel->ForeColor = gold;
            --playerItemCounts[itemIndex];
            playerUsedItemThisRound = true;
            String^ message = L"";
            switch (item) {
            case ItemType::Magnifier: {
                if (cpuHand->Count > 0) {
                    int i = rng->Next(cpuHand->Count);
                    message = String::Format(Tr(L"msg.magnifier"), CardName(cpuHand[i]));
                    resultLabel->Text = message;
                }
                break;
            }
            case ItemType::CrystalBall:
                crystalBallActive = true;
                message = Tr(L"msg.crystal");
                break;
            case ItemType::CardCutter: {
                int i = rng->Next(cpuHand->Count);
                CardType removed = cpuHand[i];
                cpuHand->RemoveAt(i);
                discardPile->Add(removed);
                message = Tr(L"msg.cutter");
                break;
            }
            case ItemType::Dagger:
                playerBonusDamage = 1;
                message = Tr(L"msg.dagger");
                break;
            case ItemType::Shield:
                playerShield = 1;
                message = Tr(L"msg.shield");
                break;
            case ItemType::Potion:
                playerHp = Math::Min(MaxHp, playerHp + 1);
                message = Tr(L"msg.potion");
                break;
            case ItemType::Transformer: {
                int i = rng->Next(playerHand->Count);
                CardType oldCard = playerHand[i];
                CardType newCard = DifferentCard(oldCard);
                playerHand[i] = newCard;
                message = String::Format(Tr(L"msg.transformer"), CardName(oldCard), CardName(newCard));
                break;
            }
            case ItemType::Exchanger: {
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

void Form1::PlayRound(int playerIndex) {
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

            int roundHeal = enemyAbilityLogic->GetRoundStartHeal(roundNumber);
            if (roundHeal > 0 && cpuHp < cpuMaxHp) {
                int actualHeal = Math::Min(roundHeal, cpuMaxHp - cpuHp);
                cpuHp += actualHeal;
                AddNote(String::Format(L"{0} recovered {1} HP.", currentEnemy->DisplayName, actualHeal));
            }

            CardType playerCard = playerHand[playerIndex];
            int cpuIndex = ChooseCpuCard();
            CardType cpuCard = cpuHand[cpuIndex];

            if (purpleImpPreparationPending) {
                CardType exchanged = playerCard;
                playerCard = cpuCard;
                cpuCard = exchanged;
                bool useChinese = CardDuel::Strings::GetLanguage() == CardDuel::Language::ZhTW;
                AddNote(useChinese
                    ? L"咒語完成！你的牌已與怪物原本準備出的牌交換！"
                    : L"The spell is complete! Your card has been exchanged with the monster's chosen card!");
                purpleImpPreparationPending = false;
            }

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
            int redImpExtraDamage = enemyAbilityLogic->OnRoundResolved(outcome);
            int crossbowExtraDamage = enemyAbilityLogic->GetEnemyWinBonusDamage(cpuCard, outcome);

            if (outcome == 0) {
                resultLabel->Text = Tr(L"ui.tie");
                resultLabel->ForeColor = gold;
                if (enemyAbilityLogic->DealsDamageOnTie()) {
                    int dealt = ApplyDamage(true, 1);
                    AddNote(String::Format(L"{0} dealt {1} damage on the tie.", currentEnemy->DisplayName, dealt));
                }
            }
            else if (outcome > 0) {
                int damage = (1 + playerBonusDamage) *
                    enemyAbilityLogic->GetPlayerDamageMultiplier(playerCard);
                int dealt = ApplyDamage(false, damage);
                resultLabel->Text = String::Format(Tr(L"ui.round.win"), dealt);
                resultLabel->ForeColor = Color::FromArgb(128, 218, 160);
                if (redImpExtraDamage > 0) {
                    int retaliation = ApplyDamage(true, redImpExtraDamage);
                    AddNote(String::Format(L"Red Imp's rage dealt {0} extra damage.", retaliation));
                }
            }
            else {
                int damage = 1 + cpuBonusDamage + crossbowExtraDamage;
                int dealt = ApplyDamage(true, damage);
                resultLabel->Text = String::Format(Tr(L"ui.round.lose"), dealt);
                resultLabel->ForeColor = Color::FromArgb(241, 115, 126);
            }
            // Bonus damage only lasts for the round it was armed in.
            playerBonusDamage = cpuBonusDamage = 0;

            ++roundNumber;
            playerUsedItemThisRound = false;
            crystalBallActive = false;

            if (playerHp <= 0 || cpuHp <= 0) {
                gameOver = true;
                resultLabel->Text = cpuHp <= 0 ? Tr(L"ui.victory.line") : Tr(L"ui.defeat.line");
                resultLabel->ForeColor = gold;
                statusLabel->Text = roundNote;

                // Summoned enemies continue the same encounter. Preserve the player's
                // remaining run HP, but reset the board and battle-local state.
                if (cpuHp <= 0 && playerHp > 0) {
                    CardDuel::EnemyData^ summoned = enemyAbilityLogic->GetDeathSpawn();
                    if (summoned != nullptr) {
                        runHp = playerHp;
                        currentEnemy = summoned;
                        enemyAbilityLogic->BeginBattle(currentEnemy);
                        enemySpriteIndex = currentEnemy->SpriteIndex;
                        Bitmap^ summonedImage = GetEnemyImage(currentEnemy);
                        if (summonedImage != nullptr) cpuEnemyDisplay->Image = summonedImage;
                        StartNewGame();
                        ResetBoardDisplay();
                        return;
                    }
                }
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

int Form1::ApplyDamage(bool toPlayer, int damage) {
            if (toPlayer) {
                if (playerShield > 0) {
                    --playerShield;
                    AddNote(String::Format(Tr(L"log.shield"), Tr(L"ui.player")));
                    return 0;
                }
                playerHp = Math::Max(0, playerHp - damage);
            }
            else {
                if (enemyAbilityLogic->TryBlockEnemyDamage()) {
                    AddNote(L"Blue Slime blocked the first damage it received!");
                    return 0;
                }
                if (cpuShield > 0) {
                    --cpuShield;
                    AddNote(String::Format(Tr(L"log.shield"), Tr(L"ui.cpu")));
                    return 0;
                }
                cpuHp = Math::Max(0, cpuHp - damage);
            }
            return damage;
        }

int Form1::ChooseCpuCard() {
            return CardDuel::CpuAi::ChooseCard(difficulty, cpuHand, discardPile, playerHistory, deckTotals, rng);
        }

void Form1::RedealIfNeeded() {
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

// UI, rendering, map, event and run-screen implementations extracted from Form1.h.
String^ Form1::Tr(String^ key) {

String^ Form1::CardName(CardType card) {

String^ Form1::ItemName(int index) {

String^ Form1::ItemDesc(int index) {

String^ Form1::ItemIconPath(int index) {

int Form1::ItemIdx(ItemType t) {

void Form1::RegisterLocalizedKey(Control^ control, String^ key) {

void Form1::AddNote(String^ note) {

void Form1::DrawTopBar(Object^ sender, PaintEventArgs^ e) {

void Form1::DrawArena(Object^ sender, PaintEventArgs^ e) {

void Form1::DrawHpBar(Object^ sender, PaintEventArgs^ e) {

int Form1::FloorY(int floor) {

int Form1::NodeSpacing() {

Point Form1::NodeCenter(CardDuel::MapNode^ n) {

int Form1::NodeRadius(CardDuel::MapNode^ n) {

String^ Form1::NodeKey(CardDuel::MapNodeType t) {

void Form1::BuildMapScreen() {

bool Form1::IsSelectable(CardDuel::MapNode^ n) {

CardDuel::MapNode^ Form1::NodeAt(Point p) {

Color Form1::NodeInk(CardDuel::MapNodeType t) {

void Form1::DrawNodeIcon(Graphics^ g, CardDuel::MapNodeType t, float cx, float cy, float s, Color ink, Color hole) {

void Form1::RefreshMap() {

void Form1::ScrollMapToCurrent() {

bool Form1::MapModalOpen() {

void Form1::OnMapMouseMove(Object^ sender, MouseEventArgs^ e) {

void Form1::OnMapMouseClick(Object^ sender, MouseEventArgs^ e) {

void Form1::EnterNode(CardDuel::MapNode^ node) {

void Form1::DrawMap(Object^ sender, PaintEventArgs^ e) {

int Form1::RestHealAmount() {

int Form1::DeckSize() {

void Form1::ResetRunDeck() {

void Form1::ResetInventory() {

void Form1::StartRun() {

void Form1::ShowMapScreen() {

void Form1::StartBattle(CardDuel::MapNode^ node) {

void Form1::InitializeGame() {

void Form1::StartNewGame() {

void Form1::Shuffle(List<CardType>^ cards) {

int Form1::CompareCards(CardType a, CardType b) {

void Form1::BuildEventScreen() {

void Form1::SyncFromEvent() {

void Form1::ShowEventScreen() {

void Form1::OnEventStateChanged(Object^ sender, EventArgs^ e) {

void Form1::OnEventFinished(Object^ sender, EventArgs^ e) {

void Form1::BuildRemainsScreen() {

void Form1::RefreshRemainsText() {

void Form1::ShowRemainsScreen() {

void Form1::OnRemainsContinue(Object^ sender, EventArgs^ e) {

String^ Form1::AssetPath(String^ relativePath) {

Bitmap^ Form1::LoadAsset(String^ relativePath) {

Bitmap^ Form1::LoadScaledAsset(String^ relativePath, int width, int height) {

void Form1::LoadCardImages() {

void Form1::LoadEnemyImages() {

Bitmap^ Form1::LoadEnemyFileImage(String^ fileName) {

Bitmap^ Form1::GetEnemyImage(CardDuel::EnemyData^ enemy) {

void Form1::ShowCardBackImage(Label^ display) {

void Form1::ShowCardImage(Label^ display, CardType card) {

void Form1::ClearCardImage(Label^ display) {

int Form1::CpuFanCount() {

void Form1::DrawCpuHandFan(Object^ sender, PaintEventArgs^ e) {

void Form1::FillDifficultyItems(ComboBox^ box) {

void Form1::ApplyLanguage() {

void Form1::OnLanguageChanged(Object^ sender, EventArgs^ e) {

CardDuel::StsPanel^ Form1::MakeModal(int w, int h) {

void Form1::BuildRewardScreen() {

void Form1::BuildRestScreen() {

void Form1::RefreshRestPanel() {

String^ Form1::CardCountName(int type) {

void Form1::ShowRestChoice() {

void Form1::OnRestHeal(Object^ sender, EventArgs^ e) {

void Form1::OnRestRemoveOpen(Object^ sender, EventArgs^ e) {

void Form1::OnRestRemoveBack(Object^ sender, EventArgs^ e) {

void Form1::OnRestCardPick(Object^ sender, EventArgs^ e) {

void Form1::RefreshRewardText() {

void Form1::ShowRewardScreen() {

void Form1::OnRewardTake(Object^ sender, EventArgs^ e) {

void Form1::OnRewardSkip(Object^ sender, EventArgs^ e) {

void Form1::BuildInterface() {

void Form1::BuildInitialCompositionScreen() {

void Form1::ShowInitialCompositionScreen() {

void Form1::OnInitialCompositionConfirm(Object^ sender, EventArgs^ e) {

void Form1::BuildResultScreen() {

void Form1::ShowEndGameScreen() {

void Form1::OnReturnHome(Object^ sender, EventArgs^ e) {

void Form1::BuildSettingsScreen() {

void Form1::OnSettingsClick(Object^ sender, EventArgs^ e) {

void Form1::OnDeckClick(Object^ sender, EventArgs^ e) {

void Form1::OnSettingsBackClick(Object^ sender, EventArgs^ e) {

void Form1::OnFormKeyDown(Object^ sender, KeyEventArgs^ e) {

void Form1::ResetBoardDisplay() {

void Form1::BuildHomeScreen() {

void Form1::BuildDifficultyScreen() {

void Form1::OnDifficultyConfirmed(Object^ sender, EventArgs^ e) {

void Form1::OnStartGame(Object^ sender, EventArgs^ e) {

void Form1::OnStartNewGameFromSettings(Object^ sender, EventArgs^ e) {

void Form1::OnNewGame(Object^ sender, EventArgs^ e) {

void Form1::OnExitGame(Object^ sender, EventArgs^ e) {

Label^ Form1::MakeLabel(String^ text, int x, int y, int w, int h, float size, Color color, bool bold) {

CardDuel::StsButton^ Form1::MakeButton(String^ text, int x, int y, int w, int h, Color back, Color fore) {

void Form1::UpdateDeckTracker() {

void Form1::RefreshItemButtons() {

void Form1::UpdateInterface() {
}
