#pragma once
// GameLogic/CardRules.h
// Pure rules, no WinForms. (First piece of GameLogic; the AI needs it.)
#include "../Core/GameTypes.h"

namespace CardDuel
{
    public ref class CardRules abstract sealed
    {
    public:
        // 1 = a beats b, -1 = b beats a, 0 = tie
        static int Compare(CardType a, CardType b)
        {
            if (a == b) return 0;
            if ((a == CardType::Rock && b == CardType::Scissors) ||
                (a == CardType::Scissors && b == CardType::Paper) ||
                (a == CardType::Paper && b == CardType::Rock)) return 1;
            return -1;
        }
    };
}