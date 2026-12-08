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

    public ref class EnemyData sealed
    {
    public:
        EnemyData(String^ id, String^ displayName, EnemyRole role, int spriteIndex, int maxHp)
        {
            Id = id;
            DisplayName = displayName;
            Role = role;
            SpriteIndex = spriteIndex;
            MaxHp = maxHp;
        }

        property String^ Id;
        property String^ DisplayName;
        property EnemyRole Role;
        property int SpriteIndex;
        property int MaxHp;
    };

    // SpriteIndex maps to the 2x2 enemy sprite sheet:
    // 0 = green slime, 1 = blue slime, 2 = red imp, 3 = purple imp.
    public ref class EnemyDatabase abstract sealed
    {
    private:
        static List<EnemyData^>^ CreateAll()
        {
            List<EnemyData^>^ list = gcnew List<EnemyData^>();
            list->Add(gcnew EnemyData(L"green_slime", L"Green Slime", EnemyRole::Normal, 0, 3));
            list->Add(gcnew EnemyData(L"blue_slime", L"Blue Slime", EnemyRole::Normal, 1, 5));
            list->Add(gcnew EnemyData(L"red_imp", L"Red Imp", EnemyRole::Elite, 2, 14));
            list->Add(gcnew EnemyData(L"purple_imp", L"Purple Imp", EnemyRole::Boss, 3, 20));
            return list;
        }

    public:
        static List<EnemyData^>^ GetAll()
        {
            return CreateAll();
        }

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
            if (rng == nullptr)
                throw gcnew ArgumentNullException(L"rng");

            List<EnemyData^>^ normal = GetByRole(EnemyRole::Normal);
            return normal[rng->Next(normal->Count)];
        }

        static EnemyData^ GetElite()
        {
            return GetById(L"red_imp");
        }

        static EnemyData^ GetBoss()
        {
            return GetById(L"purple_imp");
        }
    };
}
