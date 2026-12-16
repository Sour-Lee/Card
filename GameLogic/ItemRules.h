#pragma once
// GameLogic/ItemRules.h
// Pure item rules for battle. No WinForms, no display text: Use() returns a Strings key plus the
// cards involved and Form1 formats the message. The inventory (item counts) is run state and is
// handled by the caller; this class only changes the BattleState.
#include "BattleState.h"
#include "../Data/ItemData.h"

namespace CardDuel
{
    using namespace System;

    public enum class ItemCheck
    {
        Ok,           // can be used now
        Unavailable,  // nothing to act on (e.g. the CPU has no cards); silently refuse
        HpFull        // Health Potion at full HP; the UI shows a message
    };

    public ref class ItemResult sealed
    {
    public:
        String^ Key;     // Strings key of the message
        CardType CardA;  // Magnifier: the revealed card. Transformer: old card.
        CardType CardB;  // Transformer: new card.

        ItemResult(String^ key, CardType a, CardType b)
        {
            Key = key;
            CardA = a;
            CardB = b;
        }
    };

    public ref class ItemRules abstract sealed
    {
    private:
        // Pick a card type different from `old`.
        static CardType DifferentCard(CardType old, Random^ rng)
        {
            return static_cast<CardType>((static_cast<int>(old) + 1 + rng->Next(2)) % 3);
        }

    public:
        static ItemCheck Check(ItemType item, BattleState^ s)
        {
            switch (item) {
            case ItemType::Magnifier:
            case ItemType::CardCutter:
                return s->CpuHand->Count > 0 ? ItemCheck::Ok : ItemCheck::Unavailable;
            case ItemType::CrystalBall:
                return s->CpuHand->Count > 1 ? ItemCheck::Ok : ItemCheck::Unavailable;
            case ItemType::Potion:
                return s->PlayerHp >= s->PlayerMaxHp ? ItemCheck::HpFull : ItemCheck::Ok;
            case ItemType::Transformer:
                return s->PlayerHand->Count > 0 ? ItemCheck::Ok : ItemCheck::Unavailable;
            case ItemType::Exchanger:
                return (s->PlayerHand->Count > 0 && s->CpuHand->Count > 0) ? ItemCheck::Ok : ItemCheck::Unavailable;
            default:
                return ItemCheck::Ok;   // Dagger, Shield
            }
        }

        // Call only when Check() returned Ok.
        static ItemResult^ Use(ItemType item, BattleState^ s, Random^ rng)
        {
            s->PlayerUsedItem = true;
            switch (item) {
            case ItemType::Magnifier: {
                CardType seen = s->CpuHand[rng->Next(s->CpuHand->Count)];
                return gcnew ItemResult(L"msg.magnifier", seen, seen);
            }
            case ItemType::CrystalBall:
                s->CrystalBallActive = true;
                return gcnew ItemResult(L"msg.crystal", CardType::Rock, CardType::Rock);
            case ItemType::CardCutter: {
                int i = rng->Next(s->CpuHand->Count);
                CardType removed = s->CpuHand[i];
                s->CpuHand->RemoveAt(i);
                s->DiscardPile->Add(removed);
                return gcnew ItemResult(L"msg.cutter", removed, removed);
            }
            case ItemType::Dagger:
                s->PlayerBonusDamage = 1;
                return gcnew ItemResult(L"msg.dagger", CardType::Rock, CardType::Rock);
            case ItemType::Shield:
                s->PlayerShield = 1;
                return gcnew ItemResult(L"msg.shield", CardType::Rock, CardType::Rock);
            case ItemType::Potion:
                s->PlayerHp = Math::Min(s->PlayerMaxHp, s->PlayerHp + 1);
                return gcnew ItemResult(L"msg.potion", CardType::Rock, CardType::Rock);
            case ItemType::Transformer: {
                int i = rng->Next(s->PlayerHand->Count);
                CardType oldCard = s->PlayerHand[i];
                CardType newCard = DifferentCard(oldCard, rng);
                s->PlayerHand[i] = newCard;
                return gcnew ItemResult(L"msg.transformer", oldCard, newCard);
            }
            case ItemType::Exchanger: {
                int pi = rng->Next(s->PlayerHand->Count);
                int ci = rng->Next(s->CpuHand->Count);
                CardType temp = s->PlayerHand[pi];
                s->PlayerHand[pi] = s->CpuHand[ci];
                s->CpuHand[ci] = temp;
                return gcnew ItemResult(L"msg.exchanger", CardType::Rock, CardType::Rock);
            }
            }
            return nullptr;
        }
    };
}
