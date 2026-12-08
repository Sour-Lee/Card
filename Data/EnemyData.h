#pragma once

using namespace System;
using namespace System::Collections::Generic;

namespace CardDuel
{
    // Enemy appearance/category data only.
    // Battle rules and HP are still controlled by the game system.
    public enum class EnemyRole
    {
        Normal,
        Elite,
        Boss
    };

    public ref class EnemyData sealed
    {
    public:
        EnemyData(String^ id, String^ displayName, EnemyRole role, int spriteIndex)
        {
            Id = id;
            DisplayName = displayName;
            Role = role;
            SpriteIndex = spriteIndex;
        }

        property String^ Id;
        property String^ DisplayName;
        property EnemyRole Role;
        property int SpriteIndex;
    };

    // Central registry for all enemy definitions.
    // SpriteIndex maps to the 2x2 enemy sprite sheet:
    // 0 = green slime, 1 = blue slime, 2 = red imp, 3 = purple imp.
    public ref class EnemyDatabase abstract sealed
    {
    private:
        static EnemyData^ greenSlime = gcnew EnemyData(
            L"green_slime", L"Green Slime", EnemyRole::Normal, 0);
        static EnemyData^ blueSlime = gcnew EnemyData(
            L"blue_slime", L"Blue Slime", EnemyRole::Normal, 1);
        static EnemyData^ redImp = gcnew EnemyData(
            L"red_imp", L"Red Imp", EnemyRole::Elite, 2);
        static EnemyData^ purpleImp = gcnew EnemyData(
            L"purple_imp", L"Purple Imp", EnemyRole::Boss, 3);

    public:
        static List<EnemyData^>^ GetAll()
        {
            return gcnew List<EnemyData^>{
                greenSlime, blueSlime, redImp, purpleImp
            };
        }

        static List<EnemyData^>^ GetByRole(EnemyRole role)
        {
            List<EnemyData^>^ result = gcnew List<EnemyData^>();
            for each (EnemyData ^ enemy in GetAll())
                if (enemy->Role == role)
                    result->Add(enemy);
            return result;
        }

        static EnemyData^ GetById(String^ id)
        {
            for each (EnemyData ^ enemy in GetAll())
                if (String::Equals(enemy->Id, id, StringComparison::OrdinalIgnoreCase))
                    return enemy;
            return nullptr;
        }

        static EnemyData^ GetRandomNormal(Random^ rng)
        {
            if (rng == nullptr)
                throw gcnew ArgumentNullException(L"rng");

            List<EnemyData^>^ normal = GetByRole(EnemyRole::Normal);
            return normal[rng->Next(normal->Count)];
        }

        static EnemyData^ GetElite()
        {
            return redImp;
        }

        static EnemyData^ GetBoss()
        {
            return purpleImp;
        }
    };
}
