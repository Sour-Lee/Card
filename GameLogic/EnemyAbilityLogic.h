#pragma once

// Enemy-specific battle abilities. This class contains no UI code;
// Form1 only asks it for effects at the relevant points in a round.
#include "../Data/EnemyData.h"
#include "../Core/GameTypes.h"

namespace CardDuel
{
    using namespace System;

    public ref class EnemyAbilityLogic sealed
    {
    private:
        EnemyData^ enemy;
        int purpleNextAvailableRound;
        int redWinStreak;
        bool redImpBonusArmed;
        bool blueBlockUsed;

    public:
        EnemyAbilityLogic()
        {
            enemy = nullptr;
            Reset();
        }

        void Reset()
        {
            purpleNextAvailableRound = 1;
            redWinStreak = 0;
            redImpBonusArmed = false;
            blueBlockUsed = false;
        }

        void BeginBattle(EnemyData^ currentEnemy)
        {
            enemy = currentEnemy;
            Reset();
        }

        property EnemyData^ CurrentEnemy
        {
            EnemyData^ get() { return enemy; }
        }

        // Green Slime: recover 1 HP after every three completed rounds.
        int GetRoundStartHeal(int roundNumber)
        {
            if (enemy == nullptr || enemy->Ability != EnemyAbility::GreenSlimeHeal)
                return 0;
            return (roundNumber > 1 && (roundNumber - 1) % 3 == 0) ? 1 : 0;
        }

        // Blue Slime: block the first damage instance dealt to it this battle.
        bool TryBlockEnemyDamage()
        {
            if (enemy == nullptr || enemy->Ability != EnemyAbility::BlueSlimeShield || blueBlockUsed)
                return false;
            blueBlockUsed = true;
            return true;
        }

        // Purple Imp: swap the two selected card values once, then wait three full rounds.
        bool ShouldSwapCards(int roundNumber)
        {
            if (enemy == nullptr || enemy->Ability != EnemyAbility::PurpleImpSwap)
                return false;
            if (roundNumber < purpleNextAvailableRound)
                return false;
            purpleNextAvailableRound = roundNumber + 4;
            return true;
        }

        // Returns bonus damage to the player for this round.
        // Red Imp arms after two consecutive wins; its next loss deals +1 damage.
        int OnRoundResolved(int outcome)
        {
            if (enemy == nullptr || enemy->Ability != EnemyAbility::RedImpRage)
                return 0;

            if (outcome < 0) { // enemy wins
                ++redWinStreak;
                if (redWinStreak >= 2)
                    redImpBonusArmed = true;
                return 0;
            }

            if (outcome > 0) { // enemy loses
                int bonus = redImpBonusArmed ? 1 : 0;
                redWinStreak = 0;
                redImpBonusArmed = false;
                return bonus;
            }

            // A tie breaks the consecutive-win count. If already armed, keep the
            // pending retaliation until the enemy actually loses.
            redWinStreak = 0;
            return 0;
        }

        // Crossbow Bandit: scissors victory deals +1. Dagger Bandit: a tie
        // deals 1 damage to the player.
        int GetEnemyWinBonusDamage(CardType enemyCard, int outcome)
        {
            if (enemy == nullptr || outcome >= 0)
                return 0;
            return enemy->Ability == EnemyAbility::CrossbowScissorsBonus &&
                enemyCard == CardType::Scissors ? 1 : 0;
        }

        bool DealsDamageOnTie()
        {
            return enemy != nullptr && enemy->Ability == EnemyAbility::DaggerTieDamage;
        }

        // Skeleton Soldier takes double damage when the effective player card is Rock.
        int GetPlayerDamageMultiplier(CardType playerCard)
        {
            return enemy != nullptr && enemy->Ability == EnemyAbility::SkeletonRockWeakness &&
                playerCard == CardType::Rock ? 2 : 1;
        }

        // Large Slime / Colossal Slime summon a weaker enemy on defeat.
        EnemyData^ GetDeathSpawn()
        {
            if (enemy == nullptr)
                return nullptr;
            if (enemy->Ability == EnemyAbility::LargeSlimeSpawn)
                return EnemyDatabase::GetById(L"green_slime");
            if (enemy->Ability == EnemyAbility::ColossalSlimeSpawn)
                return EnemyDatabase::GetById(L"large_slime");
            return nullptr;
        }
    };
}
