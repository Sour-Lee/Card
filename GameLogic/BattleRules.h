#pragma once
// GameLogic/BattleRules.h
// Pure battle rules: dealing, redealing, damage and round resolution.
// No WinForms and no display text: results are numbers, cards and Strings *keys*
// (BattleNote) that Form1 turns into text.
#include "BattleState.h"
#include "CardRules.h"
#include "EnemyAbilityLogic.h"

namespace CardDuel
{
    using namespace System;
    using namespace System::Collections::Generic;

    // One log line produced by the rules. Key is a Strings key; the UI formats it with
    //   {0} = subject name (player or current enemy), {1} = Value.
    public ref class BattleNote sealed
    {
    public:
        String^ Key;
        int Value;
        bool SubjectIsPlayer;

        BattleNote(String^ key, int value, bool subjectIsPlayer)
        {
            Key = key;
            Value = value;
            SubjectIsPlayer = subjectIsPlayer;
        }
    };

    public ref class RoundResult sealed
    {
    public:
        CardType PlayerCard;     // effective cards after any Purple Imp swap
        CardType CpuCard;
        int Outcome;             // 1 = player wins, -1 = CPU wins, 0 = tie
        int Damage;              // damage actually dealt by the winning hit (0 on a tie or a block)
        List<BattleNote^>^ Notes;

        RoundResult()
        {
            Outcome = 0;
            Damage = 0;
            Notes = gcnew List<BattleNote^>();
        }
    };

    public ref class BattleRules abstract sealed
    {
    public:
        static void Shuffle(List<CardType>^ cards, Random^ rng)
        {
            for (int i = cards->Count - 1; i > 0; --i) {
                int j = rng->Next(i + 1);
                CardType temp = cards[i];
                cards[i] = cards[j];
                cards[j] = temp;
            }
        }

        // Shuffle `cards` and split them between two hands. With an odd number of cards,
        // who gets the extra one is random.
        static void DealSplit(List<CardType>^ cards, List<CardType>^ first, List<CardType>^ second, Random^ rng)
        {
            Shuffle(cards, rng);
            int half = cards->Count / 2;
            int firstCount = half + ((cards->Count % 2 == 1 && rng->Next(2) == 0) ? 1 : 0);
            for (int i = 0; i < cards->Count; ++i)
                (i < firstCount ? first : second)->Add(cards[i]);
        }

        // Reset `s` for a new encounter and deal the run deck (deckCounts is indexed by CardType).
        static void StartBattle(BattleState^ s, array<int>^ deckCounts,
            int playerHp, int playerMaxHp, int cpuMaxHp, Random^ rng)
        {
            s->PlayerMaxHp = playerMaxHp;
            s->PlayerHp = playerHp;
            s->CpuMaxHp = cpuMaxHp;
            s->CpuHp = cpuMaxHp;
            s->RoundNumber = 1;
            s->PlayerShield = 0;
            s->PlayerBonusDamage = 0;
            s->CrystalBallActive = false;
            s->PlayerUsedItem = false;
            Array::Clear(s->PlayerHistory, 0, s->PlayerHistory->Length);
            s->PlayerHand->Clear();
            s->CpuHand->Clear();
            s->DiscardPile->Clear();

            List<CardType>^ deck = gcnew List<CardType>();
            for (int t = 0; t < deckCounts->Length; ++t) {
                s->DeckTotals[t] = deckCounts[t];
                for (int i = 0; i < deckCounts[t]; ++i)
                    deck->Add(static_cast<CardType>(t));
            }
            DealSplit(deck, s->PlayerHand, s->CpuHand, rng);
        }

        // When either hand is empty, everything goes back to the discard pile and is dealt again.
        static void RedealIfNeeded(BattleState^ s, Random^ rng, List<BattleNote^>^ notes)
        {
            if (s->PlayerHand->Count != 0 && s->CpuHand->Count != 0) return;
            for each (CardType card in s->PlayerHand) s->DiscardPile->Add(card);
            for each (CardType card in s->CpuHand) s->DiscardPile->Add(card);
            s->PlayerHand->Clear();
            s->CpuHand->Clear();
            if (s->DiscardPile->Count == 0) return;
            DealSplit(s->DiscardPile, s->PlayerHand, s->CpuHand, rng);
            s->DiscardPile->Clear();
            notes->Add(gcnew BattleNote(L"log.redeal", 0, true));
        }

        // Returns the damage actually dealt (0 if a shield / Blue Slime block absorbed it).
        static int ApplyDamage(BattleState^ s, EnemyAbilityLogic^ ability, bool toPlayer,
            int damage, List<BattleNote^>^ notes)
        {
            if (toPlayer) {
                if (s->PlayerShield > 0) {
                    --s->PlayerShield;
                    notes->Add(gcnew BattleNote(L"log.shield", 0, true));
                    return 0;
                }
                s->PlayerHp = Math::Max(0, s->PlayerHp - damage);
            }
            else {
                if (ability->TryBlockEnemyDamage()) {
                    notes->Add(gcnew BattleNote(L"battle.blue.block", 0, false));
                    return 0;
                }
                s->CpuHp = Math::Max(0, s->CpuHp - damage);
            }
            return damage;
        }

        // Plays one round. The caller has already validated both indices and the CPU's choice.
        // swapCards = Purple Imp's spell was prepared this round.
        static RoundResult^ ResolveRound(BattleState^ s, EnemyAbilityLogic^ ability,
            int playerIndex, int cpuIndex, bool swapCards, Random^ rng)
        {
            RoundResult^ r = gcnew RoundResult();
            List<BattleNote^>^ notes = r->Notes;

            int roundHeal = ability->GetRoundStartHeal(s->RoundNumber);
            if (roundHeal > 0 && s->CpuHp < s->CpuMaxHp) {
                int actualHeal = Math::Min(roundHeal, s->CpuMaxHp - s->CpuHp);
                s->CpuHp += actualHeal;
                notes->Add(gcnew BattleNote(L"battle.enemy.heal", actualHeal, false));
            }

            CardType playerCard = s->PlayerHand[playerIndex];
            CardType cpuCard = s->CpuHand[cpuIndex];
            // The player's tendency is what they chose, even if the card gets swapped afterwards.
            ++s->PlayerHistory[static_cast<int>(playerCard)];

            if (swapCards) {
                CardType exchanged = playerCard;
                playerCard = cpuCard;
                cpuCard = exchanged;
                notes->Add(gcnew BattleNote(L"battle.purple.swap", 0, false));
            }

            // Crystal Ball removes a different, unselected CPU card.
            if (s->CrystalBallActive && s->CpuHand->Count > 1) {
                s->CrystalBallActive = false;
                List<int>^ candidates = gcnew List<int>();
                for (int i = 0; i < s->CpuHand->Count; ++i)
                    if (i != cpuIndex) candidates->Add(i);
                int removeIndex = candidates[rng->Next(candidates->Count)];
                CardType removedCard = s->CpuHand[removeIndex];
                s->CpuHand->RemoveAt(removeIndex);
                if (removeIndex < cpuIndex) --cpuIndex;
                s->DiscardPile->Add(removedCard);
                notes->Add(gcnew BattleNote(L"msg.crystal.removed", 0, false));
            }

            s->PlayerHand->RemoveAt(playerIndex);
            s->CpuHand->RemoveAt(cpuIndex);
            s->DiscardPile->Add(playerCard);
            s->DiscardPile->Add(cpuCard);

            r->PlayerCard = playerCard;
            r->CpuCard = cpuCard;

            int outcome = CardRules::Compare(playerCard, cpuCard);
            r->Outcome = outcome;
            int redImpExtraDamage = ability->OnRoundResolved(outcome);
            int crossbowExtraDamage = ability->GetEnemyWinBonusDamage(cpuCard, outcome);

            if (outcome == 0) {
                if (ability->DealsDamageOnTie()) {
                    int dealt = ApplyDamage(s, ability, true, 1, notes);
                    notes->Add(gcnew BattleNote(L"battle.dagger.tie", dealt, false));
                }
            }
            else if (outcome > 0) {
                int damage = (1 + s->PlayerBonusDamage) * ability->GetPlayerDamageMultiplier(playerCard);
                r->Damage = ApplyDamage(s, ability, false, damage, notes);
                if (redImpExtraDamage > 0) {
                    int retaliation = ApplyDamage(s, ability, true, redImpExtraDamage, notes);
                    notes->Add(gcnew BattleNote(L"battle.redimp.rage", retaliation, false));
                }
            }
            else {
                r->Damage = ApplyDamage(s, ability, true, 1 + crossbowExtraDamage, notes);
            }

            // Bonus damage only lasts for the round it was armed in.
            s->PlayerBonusDamage = 0;
            ++s->RoundNumber;
            s->PlayerUsedItem = false;
            s->CrystalBallActive = false;

            if (!s->IsOver() && (s->PlayerHand->Count == 0 || s->CpuHand->Count == 0))
                RedealIfNeeded(s, rng, notes);
            return r;
        }
    };
}
