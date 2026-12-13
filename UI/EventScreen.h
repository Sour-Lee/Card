#pragma once
// UI/EventScreen.h
// Modal panel for Event nodes. Presentation only: all rule changes go through EventRules.
// Form1 owns the run state; this panel works on an EventContext and raises events.
#include "StsControls.h"
#include "../Data/Strings.h"
#include "../Data/ItemData.h"
#include "../Data/EventData.h"
#include "../GameLogic/EventRules.h"

namespace CardDuel
{
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class EventScreen : public StsPanel
    {
    public:
        event EventHandler^ StateChanged;   // HP / max HP / items / deck may have changed
        event EventHandler^ Finished;       // player pressed Continue on the result stage

        EventScreen(int hostW, int hostH, Random^ random, EventContext^ context)
        {
            rng = random;
            ctx = context;
            lastEventId = -1;
            eventId = 0;
            eventStage = 0;
            result = nullptr;
            gold = Color::FromArgb(226, 177, 112);
            panel2 = Color::FromArgb(67, 39, 39);

            this->Size = System::Drawing::Size(560, 400);
            this->Location = Point((hostW - 560) / 2, (hostH - 400) / 2);
            this->Fill = Color::FromArgb(250, 33, 22, 28);
            this->Radius = 12.0f;

            titleLabel = MakeText(30, 20, 500, 40, 20.0f, gold, true);
            descLabel = MakeText(40, 70, 480, 72, 11.0f, Color::White, false);
            this->Controls->Add(titleLabel);
            this->Controls->Add(descLabel);

            buttons = gcnew array<StsButton^>(4);
            for (int i = 0; i < 4; ++i) {
                StsButton^ b = gcnew StsButton();
                b->Location = Point(70, 150 + i * 56);
                b->Size = System::Drawing::Size(420, 46);
                b->Font = gcnew System::Drawing::Font(L"Segoe UI", 10.5f, FontStyle::Bold);
                b->Cursor = Cursors::Hand;
                b->Tag = i;
                b->Click += gcnew EventHandler(this, &EventScreen::OnOption);
                buttons[i] = b;
                this->Controls->Add(b);
            }
            this->Visible = false;
        }

        // Call when a new run starts so the "no repeat" memory is cleared.
        void ResetHistory() { lastEventId = -1; }

        // Pick a random event (never the same as the previous one) and show it.
        void Begin()
        {
            int next;
            do { next = rng->Next(EventData::Count); } while (EventData::Count > 1 && next == lastEventId);
            eventId = lastEventId = next;
            eventStage = 0;
            result = nullptr;
            RefreshText();
            this->Visible = true;
            this->BringToFront();
        }

        // Everything is derived from (eventId, eventStage, result), so a language switch can call this again.
        void RefreshText()
        {
            for (int i = 0; i < 4; ++i) buttons[i]->Visible = false;
            EventKind kind = EventData::FromIndex(eventId);
            titleLabel->Text = Tr(EventData::TitleKey(kind));

            if (eventStage == 2) {
                descLabel->Text = BuildResultText();
                SetButton(0, Tr(L"ui.continue"), true, true);
                return;
            }

            if (kind == EventKind::BloodAltar) {
                int cost = EventRules::BloodCost(ctx->MaxHp);
                bool canPay = EventRules::CanAltar(ctx->Hp, ctx->MaxHp);
                String^ desc = Tr(L"event.altar.desc");
                if (!canPay) desc += L"\r\n" + Tr(L"event.altar.weak");
                descLabel->Text = desc;
                SetButton(0, String::Format(Tr(L"event.altar.take"), cost), canPay, true);
                SetButton(1, Tr(L"event.leave"), true, false);
                return;
            }

            if (kind == EventKind::Casino) {
                bool canBet = EventRules::ItemTotal(ctx->Items) > 0;
                String^ desc = Tr(L"event.casino.desc");
                if (!canBet) desc += L"\r\n" + Tr(L"event.casino.noitem");
                descLabel->Text = desc;
                SetButton(0, Tr(L"event.casino.bet"), canBet, true);
                SetButton(1, Tr(L"event.leave"), true, false);
                return;
            }

            if (kind == EventKind::MadScientist) {
                if (eventStage == 1) {
                    descLabel->Text = Tr(L"event.scientist.pick");
                    ShowCardPicker();
                    return;
                }
                int cost = EventRules::VitalityCost(ctx->Hp);
                int gain = EventRules::VitalityGain(ctx->MaxHp);
                bool canPay = ctx->Hp > cost;
                String^ desc = Tr(L"event.scientist.desc");
                if (!canPay) desc += L"\r\n" + Tr(L"event.scientist.weak");
                descLabel->Text = desc;
                SetButton(0, Tr(L"event.scientist.morph"), true, true);
                SetButton(1, String::Format(Tr(L"event.scientist.vital"), cost, gain), canPay, false);
                SetButton(2, Tr(L"event.leave"), true, false);
                return;
            }

            // Quiet Spring
            if (eventStage == 1) {
                descLabel->Text = Tr(L"event.spring.pick");
                ShowCardPicker();
                return;
            }
            bool canRemove = EventRules::CanRemoveCard(ctx->Deck);
            String^ desc = Tr(L"event.spring.desc");
            if (!canRemove) desc += L"\r\n" + Tr(L"event.spring.small");
            descLabel->Text = desc;
            SetButton(0, String::Format(Tr(L"event.spring.heal"), EventData::SpringHealAmount), true, true);
            SetButton(1, Tr(L"event.spring.remove"), canRemove, false);
            SetButton(2, Tr(L"event.leave"), true, false);
        }

    private:
        Random^ rng;
        EventContext^ ctx;
        Label^ titleLabel;
        Label^ descLabel;
        array<StsButton^>^ buttons;
        int eventId;      // index into EventKind
        int eventStage;   // 0 = choose, 1 = pick a card type, 2 = result
        int lastEventId;
        EventResult^ result;
        Color gold;
        Color panel2;

        static String^ Tr(String^ key) { return Strings::Get(key); }

        static String^ ItemName(int i) { return Tr(ItemDatabase::NameKey(ItemDatabase::FromIndex(i))); }

        static String^ CardName(int t)
        {
            if (t == 0) return Tr(L"card.rock");
            if (t == 1) return Tr(L"card.paper");
            return Tr(L"card.scissors");
        }

        Label^ MakeText(int x, int y, int w, int h, float size, Color color, bool bold)
        {
            Label^ l = gcnew Label();
            l->Location = Point(x, y);
            l->Size = System::Drawing::Size(w, h);
            l->ForeColor = color;
            l->BackColor = Color::Transparent;
            l->Font = gcnew System::Drawing::Font(L"Segoe UI", size, bold ? FontStyle::Bold : FontStyle::Regular);
            l->TextAlign = ContentAlignment::MiddleCenter;
            return l;
        }

        void SetButton(int i, String^ text, bool enabled, bool primary)
        {
            StsButton^ b = buttons[i];
            b->Text = text;
            b->Enabled = enabled;
            b->Visible = true;
            b->Fill = primary ? gold : panel2;
            b->ForeColor = primary ? Color::FromArgb(28, 28, 32) : Color::White;
            b->Accent = primary ? Color::FromArgb(255, 236, 190) : gold;
            b->Invalidate();
        }

        // Three card-type buttons (with deck counts) plus Back on button 3.
        void ShowCardPicker()
        {
            for (int t = 0; t < 3; ++t)
                SetButton(t, String::Format(L"{0}  x{1}", CardName(t), ctx->Deck[t]), ctx->Deck[t] > 0, false);
            SetButton(3, Tr(L"ui.back"), true, false);
        }

        String^ BuildResultText()
        {
            if (result == nullptr) return L"";
            String^ k = result->Key;
            int v = result->Value, r = result->Ref, r2 = result->Ref2;
            if (k == L"event.altar.result")
                return String::Format(Tr(k), v, ItemName(r));
            if (k == L"event.spring.healed")
                return String::Format(Tr(k), v);
            if (k == L"event.spring.removed")
                return String::Format(Tr(k), CardName(r));
            if (k == L"event.casino.win")
                return String::Format(Tr(k), ItemName(r), ItemName(v), ItemName(r2));
            if (k == L"event.casino.lose")
                return String::Format(Tr(k), ItemName(r));
            if (k == L"event.scientist.morphed")
                return String::Format(Tr(k), CardName(r), CardName(v));
            if (k == L"event.scientist.vitalized")
                return String::Format(Tr(k), v, r);
            return Tr(k);
        }

        void OnOption(Object^ sender, EventArgs^ e)
        {
            int opt = safe_cast<int>(safe_cast<Button^>(sender)->Tag);

            if (eventStage == 2) {
                Finished(this, EventArgs::Empty);
                return;
            }

            EventKind kind = EventData::FromIndex(eventId);
            EventResult^ r = nullptr;

            if (kind == EventKind::BloodAltar) {
                if (opt == 0) {
                    r = EventRules::Altar(ctx->Hp, ctx->MaxHp, ctx->Items, rng);
                    if (r == nullptr) return;
                }
                else r = EventRules::Leave();
                eventStage = 2;
            }
            else if (kind == EventKind::QuietSpring) {
                if (eventStage == 1) {
                    if (opt == 3) eventStage = 0;
                    else {
                        r = EventRules::SpringRemove(ctx->Deck, opt);
                        if (r != nullptr) eventStage = 2;
                    }
                }
                else if (opt == 0) {
                    r = EventRules::SpringHeal(ctx->Hp, ctx->MaxHp);
                    eventStage = 2;
                }
                else if (opt == 1) {
                    if (!EventRules::CanRemoveCard(ctx->Deck)) return;
                    eventStage = 1;
                }
                else {
                    r = EventRules::Leave();
                    eventStage = 2;
                }
            }
            else if (kind == EventKind::Casino) {
                if (opt == 0) {
                    r = EventRules::Gamble(ctx->Items, rng);
                    if (r == nullptr) return;
                }
                else r = EventRules::Leave();
                eventStage = 2;
            }
            else {   // Mad Scientist
                if (eventStage == 1) {
                    if (opt == 3) eventStage = 0;
                    else {
                        r = EventRules::Transmute(ctx->Deck, opt, rng);
                        if (r != nullptr) eventStage = 2;
                    }
                }
                else if (opt == 0) {
                    eventStage = 1;
                }
                else if (opt == 1) {
                    r = EventRules::Vitality(ctx->Hp, ctx->MaxHp);
                    if (r == nullptr) return;
                    eventStage = 2;
                }
                else {
                    r = EventRules::Leave();
                    eventStage = 2;
                }
            }

            if (r != nullptr) result = r;
            StateChanged(this, EventArgs::Empty);
            RefreshText();
        }
    };
}