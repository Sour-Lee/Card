#pragma once
// Data/EventData.h
// Event identifiers and tunable numbers. Add new events at the END only
// (the index is used for random picking and for the title lookup).

namespace CardDuel
{
    using namespace System;

    public enum class EventKind
    {
        BloodAltar,    // 0
        QuietSpring,   // 1
        Casino,        // 2
        MadScientist   // 3
    };

    public ref class EventData abstract sealed
    {
    public:
        literal int Count = 4;

        literal int BloodPercent = 20;       // Blood Altar: HP cost, % of max HP
        literal int SpringHealAmount = 3;    // Quiet Spring: fixed heal
        literal int ScientistPercent = 30;   // Mad Scientist: HP cost % of current, max HP gain % of max

        static EventKind FromIndex(int i) { return static_cast<EventKind>(i); }

        static String^ TitleKey(EventKind k)
        {
            switch (k) {
            case EventKind::BloodAltar:   return L"event.altar.title";
            case EventKind::QuietSpring:  return L"event.spring.title";
            case EventKind::Casino:       return L"event.casino.title";
            case EventKind::MadScientist: return L"event.scientist.title";
            }
            return L"";
        }
    };
}