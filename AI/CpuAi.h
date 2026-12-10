#pragma once
// AI/CpuAi.h
// CPU decisions only. Reads game data and returns a decision; never touches UI controls
// and never mutates the hands (Form1 / future GameLogic applies the result).
#include "../Core/GameTypes.h"
#include "../Data/ItemData.h"
#include "../GameLogic/CardRules.h"

namespace CardDuel
{
    using namespace System;
    using namespace System::Collections::Generic;

    // difficulty: 0 = Easy, 1 = Normal, 2 = Hard
    public ref class CpuAi abstract sealed
    {
    private:
        // Pick the CPU card that does best against the weighted guess of the player's card.
        static int BestCounter(List<CardType>^ cpuHand, array<double>^ weights, Random^ rng)
        {
            double bestScore = -1e9;
            List<int>^ best = gcnew List<int>();
            for (int i = 0; i < cpuHand->Count; ++i) {
                double score = 0;
                for (int t = 0; t < 3; ++t)
                    score += weights[t] * CardRules::Compare(cpuHand[i], static_cast<CardType>(t));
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

    public:
        // Returns the index into cpuHand of the card to play.
        static int ChooseCard(int difficulty, List<CardType>^ cpuHand, List<CardType>^ discardPile,
            array<int>^ playerHistory, array<int>^ deckTotals, Random^ rng)
        {
            int n = cpuHand->Count;
            if (n == 1) return 0;
            if (difficulty == 0) return rng->Next(n);

            array<double>^ weights = gcnew array<double>(3);
            if (difficulty == 1) {
                // Normal: half random, otherwise lean on the player's past choices.
                if (rng->Next(100) < 55) return rng->Next(n);
                for (int t = 0; t < 3; ++t) weights[t] = 1.0 + playerHistory[t];
                return BestCounter(cpuHand, weights, rng);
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
            return BestCounter(cpuHand, weights, rng);
        }

        // Returns the ItemDatabase index of the item the CPU wants to use this round, or -1 for none.
        // cpuItems[i] == true means "already used / not usable" (same convention as Form1).
        static int ChooseItem(int difficulty, array<bool>^ cpuItems, int playerHandCount,
            int cpuHandCount, int cpuHp, int cpuMaxHp, Random^ rng)
        {
            int chance = difficulty == 0 ? 10 : (difficulty == 1 ? 25 : 40);
            if (rng->Next(100) >= chance) return -1;

            // Only items that do not need hidden information and make sense right now.
            List<int>^ options = gcnew List<int>();
            if (!cpuItems[ItemDatabase::Index(ItemType::CardCutter)] && playerHandCount > 1)
                options->Add(ItemDatabase::Index(ItemType::CardCutter));
            if (!cpuItems[ItemDatabase::Index(ItemType::Dagger)])
                options->Add(ItemDatabase::Index(ItemType::Dagger));
            if (!cpuItems[ItemDatabase::Index(ItemType::Shield)])
                options->Add(ItemDatabase::Index(ItemType::Shield));
            if (!cpuItems[ItemDatabase::Index(ItemType::Potion)] && cpuHp < cpuMaxHp)
                options->Add(ItemDatabase::Index(ItemType::Potion));
            if (!cpuItems[ItemDatabase::Index(ItemType::Transformer)] && cpuHandCount > 0)
                options->Add(ItemDatabase::Index(ItemType::Transformer));
            if (!cpuItems[ItemDatabase::Index(ItemType::Exchanger)] && playerHandCount > 1 && cpuHandCount > 0)
                options->Add(ItemDatabase::Index(ItemType::Exchanger));
            if (options->Count == 0) return -1;

            return options[rng->Next(options->Count)];
        }
    };
}