#pragma once

using namespace System;
using namespace System::Collections::Generic;

namespace CardDuel
{
    public enum class EnemyRole
    {
        Normal,
        Elite,
        Boss
    };

    public enum class EnemyAbility
    {
        None,
        GreenSlimeHeal,
        BlueSlimeShield,
        PurpleImpSwap,
        RedImpRage,
        CrossbowScissorsBonus,
        DaggerTieDamage,
        LargeSlimeSpawn,
        SkeletonRockWeakness,
        ColossalSlimeSpawn
    };

    public ref class EnemyData sealed
    {
    public:
        // Single-image enemy (file under Assets\\Enemies\\).
        EnemyData(String^ id, String^ displayName, EnemyRole role, String^ imageFile,
            int maxHp, EnemyAbility ability)
        {
            Id = id;
            DisplayName = displayName;
            Role = role;
            SpriteIndex = -1;
            MaxHp = maxHp;
            ImageFile = imageFile;
            Ability = ability;
        }

        property String^ Id;
        property String^ DisplayName;
        property EnemyRole Role;
        property int SpriteIndex;   // -1 when ImageFile is used
        property String^ ImageFile; // nullptr when the sprite sheet is used
        property int MaxHp;
        property EnemyAbility Ability;
    };

    // SpriteIndex maps to the 2x2 enemy sprite sheet:
    // 0 = green slime, 1 = blue slime, 2 = red imp (unused now), 3 = purple imp.
    public ref class EnemyDatabase abstract sealed
    {
    private:
        static List<EnemyData^>^ CreateAll()
        {
            List<EnemyData^>^ list = gcnew List<EnemyData^>();
            // ---- Normal Enemies ----
            list->Add(gcnew EnemyData(L"green_slime", L"Green Slime", EnemyRole::Normal, L"green_slime.png", 3, EnemyAbility::GreenSlimeHeal));
            list->Add(gcnew EnemyData(L"blue_slime", L"Blue Slime", EnemyRole::Normal, L"blue_slime.png", 4, EnemyAbility::BlueSlimeShield));
            list->Add(gcnew EnemyData(L"purple_imp", L"Purple Imp", EnemyRole::Normal, L"purple_imp.png", 5, EnemyAbility::PurpleImpSwap));
            list->Add(gcnew EnemyData(L"red_imp", L"Red Imp", EnemyRole::Normal, L"red_imp.png", 4, EnemyAbility::RedImpRage));
            // ---- Elite Enemies ----
            list->Add(gcnew EnemyData(L"bandit_crossbow", L"Crossbow Bandit", EnemyRole::Elite, L"bandit_crossbow.png", 7, EnemyAbility::CrossbowScissorsBonus));
            list->Add(gcnew EnemyData(L"bandit_dagger", L"Dagger Bandit", EnemyRole::Elite, L"bandit_dagger.png", 5, EnemyAbility::DaggerTieDamage));
            list->Add(gcnew EnemyData(L"large_slime", L"Large Slime", EnemyRole::Elite, L"large_slime.png", 5, EnemyAbility::LargeSlimeSpawn));
            list->Add(gcnew EnemyData(L"Skeleton_Soldier", L"Skeleton Soldier", EnemyRole::Elite, L"skeleton_soldier.png", 7, EnemyAbility::SkeletonRockWeakness));
            // ---- Boss Enemies ----
            list->Add(gcnew EnemyData(L"Colossal_Slime", L"Colossal Slime", EnemyRole::Boss, L"colossal_slime.png", 10, EnemyAbility::ColossalSlimeSpawn));
            return list;
        }

    public:
        static List<EnemyData^>^ GetAll() { return CreateAll(); }

        static List<EnemyData^>^ GetByRole(EnemyRole role)
        {
            List<EnemyData^>^ result = gcnew List<EnemyData^>();
            for each (EnemyData ^ enemy in CreateAll())
                if (enemy->Role == role)
                    result->Add(enemy);
            return result;
        }

        static EnemyData^ GetById(String^ id)
        {
            for each (EnemyData ^ enemy in CreateAll())
                if (String::Equals(enemy->Id, id, StringComparison::OrdinalIgnoreCase))
                    return enemy;
            return nullptr;
        }

        static EnemyData^ GetRandomNormal(Random^ rng)
        {
            if (rng == nullptr) throw gcnew ArgumentNullException(L"rng");
            List<EnemyData^>^ normal = GetByRole(EnemyRole::Normal);
            return normal[rng->Next(normal->Count)];
        }

        static EnemyData^ GetRandomElite(Random^ rng)
        {
            if (rng == nullptr) throw gcnew ArgumentNullException(L"rng");
            List<EnemyData^>^ elite = GetByRole(EnemyRole::Elite);
            return elite[rng->Next(elite->Count)];
        }

        static EnemyData^ GetBoss() { return GetById(L"Colossal_Slime"); }
    };
}
