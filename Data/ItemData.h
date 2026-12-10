#pragma once
// Data/ItemData.h
// Item identifiers and static definitions. The enum order MUST stay 0..7 because
// button Tags, inventory arrays and cpuItems are all indexed by it.
// Add new items at the END only.

namespace CardDuel
{
    using namespace System;

    public enum class ItemType
    {
        Magnifier,    // 0
        CrystalBall,  // 1
        CardCutter,   // 2
        Dagger,       // 3
        Shield,       // 4
        Potion,       // 5
        Transformer,  // 6
        Exchanger     // 7
    };

    public ref class ItemDatabase abstract sealed
    {
    public:
        literal int Count = 8;

        static int Index(ItemType t) { return static_cast<int>(t); }
        static ItemType FromIndex(int i) { return static_cast<ItemType>(i); }

        // Strings key stem, e.g. "magnifier" -> "item.magnifier.name"
        static String^ Key(ItemType t)
        {
            switch (t) {
            case ItemType::Magnifier:   return L"magnifier";
            case ItemType::CrystalBall: return L"crystalball";
            case ItemType::CardCutter:  return L"cardcutter";
            case ItemType::Dagger:      return L"dagger";
            case ItemType::Shield:      return L"shield";
            case ItemType::Potion:      return L"potion";
            case ItemType::Transformer: return L"transformer";
            case ItemType::Exchanger:   return L"exchanger";
            }
            return L"";
        }

        static String^ NameKey(ItemType t) { return L"item." + Key(t) + L".name"; }
        static String^ DescKey(ItemType t) { return L"item." + Key(t) + L".desc"; }

        // File name under Assets\Items\...
        static String^ IconFile(ItemType t)
        {
            switch (t) {
            case ItemType::Magnifier:   return L"item_magnifying_glass.png";
            case ItemType::CrystalBall: return L"item_crystal_ball.png";
            case ItemType::CardCutter:  return L"item_card_cutter.png";
            case ItemType::Dagger:      return L"item_cursed_dagger.png";
            case ItemType::Shield:      return L"item_shield.png";
            case ItemType::Potion:      return L"item_health_potion.png";
            case ItemType::Transformer: return L"item_transformer.png";
            case ItemType::Exchanger:   return L"item_exchanger.png";
            }
            return L"";
        }

        // The CPU never peeks at hidden cards, so it cannot use these.
        static bool CpuCanUse(ItemType t)
        {
            return t != ItemType::Magnifier && t != ItemType::CrystalBall;
        }
    };
}