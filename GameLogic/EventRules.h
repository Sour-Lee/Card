#pragma once
// GameLogic/EventRules.h
// Pure event rules. No WinForms, no display text: returns a Strings key plus numbers
// and Form1 turns that into text. Returns nullptr when the action is not allowed.
#include "../Core/GameTypes.h"
#include "../Data/ItemData.h"
#include "../Data/EventData.h"

namespace CardDuel
{
    using namespace System;

    // Value / Ref / Ref2 meaning depends on Key (see Form1::BuildEventResult).
    public ref class EventResult sealed
    {
    public:
        String^ Key;
        int Value;
        int Ref;
        int Ref2;

        EventResult(String^ key, int value, int ref, int ref2)
        {
            Key = key; Value = value; Ref = ref; Ref2 = ref2;
        }
    };

    // Exchange area between Form1 (owns the run state) and the event screen.
    // Items / Deck are shared arrays; Hp / MaxHp are copied in before and read back after.
    public ref class EventContext sealed
    {
    public:
        int Hp;
        int MaxHp;
        array<int>^ Items;
        array<int>^ Deck;
    };

    public ref class EventRules abstract sealed
    {
    public:
        // ---------- shared helpers ----------
        static EventResult^ Leave() { return gcnew EventResult(L"event.left", 0, 0, 0); }

        static int DeckSize(array<int>^ deck)
        {
            int total = 0;
            for (int t = 0; t < deck->Length; ++t) total += deck[t];
            return total;
        }

        static bool CanRemoveCard(array<int>^ deck) { return DeckSize(deck) > GameConfig::MinDeckSize; }

        static int ItemTotal(array<int>^ items)
        {
            int t = 0;
            for (int i = 0; i < items->Length; ++i) t += items[i];
            return t;
        }

        // Removes one random held item (more copies = more likely). Returns its index, or -1.
        static int TakeRandomItem(array<int>^ items, Random^ rng)
        {
            int total = ItemTotal(items);
            if (total <= 0) return -1;
            int r = rng->Next(total);
            for (int i = 0; i < items->Length; ++i) {
                if (r < items[i]) { --items[i]; return i; }
                r -= items[i];
            }
            return -1;
        }

        // ---------- Blood Altar ----------
        static int BloodCost(int maxHp)
        {
            return Math::Max(1, maxHp * EventData::BloodPercent / 100);
        }

        static bool CanAltar(int hp, int maxHp) { return hp > BloodCost(maxHp); }   // never kills the player

        static EventResult^ Altar(int% hp, int maxHp, array<int>^ items, Random^ rng)
        {
            int cost = BloodCost(maxHp);
            if (hp <= cost) return nullptr;
            hp -= cost;
            int item = rng->Next(ItemDatabase::Count);
            ++items[item];
            return gcnew EventResult(L"event.altar.result", cost, item, 0);   // Value = HP lost, Ref = item
        }

        // ---------- Quiet Spring ----------
        static EventResult^ SpringHeal(int% hp, int maxHp)
        {
            int before = hp;
            hp = Math::Min(maxHp, hp + EventData::SpringHealAmount);
            return gcnew EventResult(L"event.spring.healed", hp - before, 0, 0);   // Value = HP restored
        }

        static EventResult^ SpringRemove(array<int>^ deck, int type)
        {
            if (type < 0 || type >= deck->Length || deck[type] <= 0 || !CanRemoveCard(deck)) return nullptr;
            --deck[type];
            return gcnew EventResult(L"event.spring.removed", 0, type, 0);          // Ref = card type removed
        }

        // ---------- Casino ----------
        // Spend one random item; 50%: win two random items, otherwise nothing.
        static EventResult^ Gamble(array<int>^ items, Random^ rng)
        {
            int spent = TakeRandomItem(items, rng);
            if (spent < 0) return nullptr;
            if (rng->Next(2) == 0) {
                int a = rng->Next(ItemDatabase::Count);
                int b = rng->Next(ItemDatabase::Count);
                ++items[a];
                ++items[b];
                return gcnew EventResult(L"event.casino.win", a, spent, b);        // Value/Ref2 = won, Ref = staked
            }
            return gcnew EventResult(L"event.casino.lose", 0, spent, 0);           // Ref = staked
        }

        // ---------- Mad Scientist ----------
        // Turn one card into one of the other two types at random (deck size unchanged).
        static EventResult^ Transmute(array<int>^ deck, int type, Random^ rng)
        {
            if (type < 0 || type >= deck->Length || deck[type] <= 0) return nullptr;
            int to = (type + 1 + rng->Next(2)) % 3;
            --deck[type];
            ++deck[to];
            return gcnew EventResult(L"event.scientist.morphed", to, type, 0);     // Value = new type, Ref = old type
        }

        static int VitalityCost(int hp)
        {
            return Math::Max(1, (hp * EventData::ScientistPercent + 50) / 100);
        }

        static int VitalityGain(int maxHp)
        {
            return Math::Max(1, (maxHp * EventData::ScientistPercent + 50) / 100);
        }

        // Pay 30% of current HP for +30% max HP. Raises the cap only, does not heal.
        static EventResult^ Vitality(int% hp, int% maxHp)
        {
            int cost = VitalityCost(hp);
            int gain = VitalityGain(maxHp);
            if (hp <= cost) return nullptr;
            hp -= cost;
            maxHp += gain;
            return gcnew EventResult(L"event.scientist.vitalized", cost, gain, 0); // Value = HP lost, Ref = max HP gained
        }
    };
}