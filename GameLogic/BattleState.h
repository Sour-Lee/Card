#pragma once
// GameLogic/BattleState.h
// Plain data for ONE battle (one encounter). No WinForms, no display text.
// Run-level state (map position, inventory, run HP, deck composition) stays in Form1.
#include "../Core/GameTypes.h"

namespace CardDuel
{
    using namespace System;
    using namespace System::Collections::Generic;

    public ref class BattleState sealed
    {
    public:
        List<CardType>^ PlayerHand;
        List<CardType>^ CpuHand;
        List<CardType>^ DiscardPile;
        array<int>^ PlayerHistory;   // how often the player chose each card type (CPU "tendency" info)
        array<int>^ DeckTotals;      // composition of the whole shared deck (public information)

        int PlayerHp;
        int PlayerMaxHp;
        int CpuHp;
        int CpuMaxHp;
        int RoundNumber;

        int PlayerShield;            // number of damage instances the player will block
        int PlayerBonusDamage;       // Cursed Dagger: lasts only for the round it was armed in
        bool CrystalBallActive;
        bool PlayerUsedItem;         // at most one item per round

        BattleState()
        {
            PlayerHand = gcnew List<CardType>();
            CpuHand = gcnew List<CardType>();
            DiscardPile = gcnew List<CardType>();
            PlayerHistory = gcnew array<int>(GameConfig::CardTypeCount);
            DeckTotals = gcnew array<int>(GameConfig::CardTypeCount);
            PlayerHp = PlayerMaxHp = CpuHp = CpuMaxHp = 0;
            RoundNumber = 1;
            PlayerShield = 0;
            PlayerBonusDamage = 0;
            CrystalBallActive = false;
            PlayerUsedItem = false;
        }

        bool IsOver() { return PlayerHp <= 0 || CpuHp <= 0; }
    };
}
