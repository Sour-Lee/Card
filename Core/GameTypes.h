#pragma once
// Core/GameTypes.h
// Shared, UI-independent game types and constants. No WinForms in here.

namespace CardDuel
{
    public enum class CardType { Rock, Paper, Scissors };

    public ref class GameConfig abstract sealed
    {
    public:
        literal int MaxHp = 10;
        literal int MinDeckSize = 6;
        literal int CardTypeCount = 3;
    };
}