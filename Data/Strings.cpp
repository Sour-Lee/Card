#include "Strings.h"

using namespace System;
using namespace System::Collections::Generic;

namespace CardDuel
{
    Language Strings::current = Language::ZhTW;
    Dictionary<String^, String^>^ Strings::tableZhTW = nullptr;
    Dictionary<String^, String^>^ Strings::tableEn = nullptr;

    void Strings::SetLanguage(Language lang) { current = lang; }
    Language Strings::GetLanguage() { return current; }

    void Strings::Add(String^ key, String^ zhTW, String^ en)
    {
        tableZhTW[key] = zhTW;
        tableEn[key] = en;
    }

    String^ Strings::Get(String^ key)
    {
        EnsureInit();
        Dictionary<String^, String^>^ primary = (current == Language::ZhTW) ? tableZhTW : tableEn;
        String^ text;
        if (primary->TryGetValue(key, text)) return text;
        if (tableEn->TryGetValue(key, text)) return text;
        return key;
    }

    String^ Strings::Format(String^ key, ... array<Object^>^ args)
    {
        return String::Format(Get(key), args);
    }

    void Strings::EnsureInit()
    {
        if (tableZhTW != nullptr) return;
        tableZhTW = gcnew Dictionary<String^, String^>();
        tableEn = gcnew Dictionary<String^, String^>();

        // ---- Cards (key: card.<id>) ----
        Add(L"card.rock",     L"石頭", L"Rock");
        Add(L"card.paper",    L"布",   L"Paper");
        Add(L"card.scissors", L"剪刀", L"Scissors");

        // ---- Items (key: item.<id>.name / item.<id>.desc) ----
        Add(L"item.magnifier.name",    L"放大鏡", L"Magnifying Glass");
        Add(L"item.magnifier.desc",    L"查看對手手牌中的一張牌", L"Reveals one card in the opponent's hand.");
        Add(L"item.crystalball.name",  L"水晶球", L"Crystal Ball");
        Add(L"item.crystalball.desc",  L"排除對手本回合沒有選擇的一張牌", L"Eliminates one card the opponent did not select this round.");
        Add(L"item.cardcutter.name",   L"裁牌刀", L"Card Cutter");
        Add(L"item.cardcutter.desc",   L"移除對手手牌中的一張牌", L"Removes one card from the opponent's hand.");
        Add(L"item.dagger.name",       L"詛咒匕首", L"Cursed Dagger");
        Add(L"item.dagger.desc",       L"本回合獲勝時，額外造成 1 點傷害", L"Deals 1 extra damage if you win this round.");
        Add(L"item.shield.name",       L"護盾", L"Shield");
        Add(L"item.shield.desc",       L"抵擋下一次受到的傷害", L"Blocks the next damage received.");
        Add(L"item.potion.name",       L"生命藥水", L"Health Potion");
        Add(L"item.potion.desc",       L"恢復 1 點 HP（最多 3 點）", L"Restores 1 HP (max 3).");
        Add(L"item.transformer.name",  L"變形器", L"Transformer");
        Add(L"item.transformer.desc",  L"改變手牌中一張牌的種類", L"Changes the type of one card in your hand.");
        Add(L"item.exchanger.name",    L"交換器", L"Exchanger");
        Add(L"item.exchanger.desc",    L"隨機與對手交換一張牌", L"Randomly exchanges one card between both players.");

        // ---- UI (key: ui.<id>) ----
        Add(L"ui.title",        L"猜拳卡牌對決", L"Rock-Paper-Scissors: Card Duel");
        Add(L"ui.start",        L"開始遊戲", L"Start Game");
        Add(L"ui.newgame",      L"重新開始", L"New Game");
        Add(L"ui.settings",     L"設定", L"Settings");
        Add(L"ui.back",         L"返回", L"Back");
        Add(L"ui.playcard",     L"出牌", L"Play Card");
        Add(L"ui.difficulty",   L"難度", L"Difficulty");
        Add(L"ui.language",     L"語言", L"Language");
        Add(L"ui.easy",         L"簡單", L"Easy");
        Add(L"ui.normal",       L"普通", L"Normal");
        Add(L"ui.hard",         L"困難", L"Hard");
        Add(L"ui.player",       L"玩家", L"Player");
        Add(L"ui.cpu",          L"電腦", L"CPU");
        Add(L"ui.hp",           L"生命", L"HP");
        Add(L"ui.settings.title", L"遊戲設定", L"Game Settings");
        Add(L"ui.start.new",    L"開始新遊戲", L"Start New Game");
        Add(L"ui.return.home",  L"返回首頁", L"Return to Home");
        Add(L"ui.exit",         L"離開遊戲", L"Exit Game");
        Add(L"ui.confirm",      L"確認", L"Confirm");
        Add(L"ui.continue",     L"繼續", L"Continue");
        Add(L"ui.item.box",     L"開啟道具箱", L"Open Item Box");
        Add(L"ui.item.used",    L"道具箱／本回合已使用", L"Item Box / Used This Round");
        Add(L"ui.select.difficulty", L"選擇電腦難度", L"Select CPU Difficulty");
        Add(L"ui.hand.select",  L"你的手牌／選擇一張牌", L"Your Hand / Select One Card");

        // ---- Battle log / results (use Strings::Format) ----
        Add(L"log.damage",      L"{0} 損失 {1} 點 HP", L"{0} loses {1} HP");
        Add(L"log.tie",         L"平手，無人受傷", L"Tie - no damage");
        Add(L"log.shield",      L"{0} 的護盾擋下了傷害", L"{0}'s shield blocked the damage");
        Add(L"log.heal",        L"{0} 恢復了 {1} 點 HP", L"{0} restored {1} HP");
        Add(L"log.redeal",      L"棄牌堆重新洗牌並發牌", L"Discard pile reshuffled and redealt");
        Add(L"result.win",      L"你贏了！", L"You win!");
        Add(L"result.lose",     L"你輸了…", L"You lose...");
    }
}
