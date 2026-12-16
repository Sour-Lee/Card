#include "Strings.h"

using namespace System;
using namespace System::Collections::Generic;

namespace CardDuel
{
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
        Add(L"item.potion.desc",       L"恢復 1 點 HP", L"Restores 1 HP.");
        Add(L"item.transformer.name",  L"變形器", L"Transformer");
        Add(L"item.transformer.desc",  L"改變手牌中一張牌的種類", L"Changes the type of one card in your hand.");
        Add(L"item.exchanger.name",    L"交換器", L"Exchanger");
        Add(L"item.exchanger.desc",    L"隨機與對手交換一張牌", L"Randomly exchanges one card between both players.");

        // ---- Enemies (key: enemy.<EnemyData::Id>.name) ----
        Add(L"enemy.green_slime.name",     L"綠史萊姆", L"Green Slime");
        Add(L"enemy.blue_slime.name",      L"藍史萊姆", L"Blue Slime");
        Add(L"enemy.purple_imp.name",      L"紫色小惡魔", L"Purple Imp");
        Add(L"enemy.red_imp.name",         L"紅色小惡魔", L"Red Imp");
        Add(L"enemy.bandit_crossbow.name", L"弩手強盜", L"Crossbow Bandit");
        Add(L"enemy.bandit_dagger.name",   L"匕首強盜", L"Dagger Bandit");
        Add(L"enemy.large_slime.name",     L"大史萊姆", L"Large Slime");
        Add(L"enemy.skeleton_soldier.name", L"骷髏士兵", L"Skeleton Soldier");
        Add(L"enemy.colossal_slime.name",  L"巨型史萊姆", L"Colossal Slime");

        // ---- UI (key: ui.<id>) ----
        Add(L"ui.title",        L"猜拳卡牌對決", L"Rock-Paper-Scissors: Card Duel");
        Add(L"ui.start",        L"開始遊戲", L"Start Game");
        Add(L"ui.settings",     L"設定", L"Settings");
        Add(L"ui.deck",         L"卡組", L"Deck");
        Add(L"ui.back",         L"返回", L"Back");
        Add(L"ui.playcard",     L"出牌", L"Play Card");
        Add(L"ui.reveal.cards", L"翻開卡牌", L"Reveal Cards");
        Add(L"ui.skip",         L"跳過", L"SKIP");
        Add(L"map.victory.forward", L"\u524d\u9032", L"Move Forward");
        Add(L"map.victory.restart.prompt", L"\u8981\u4e0d\u8981\u91cd\u65b0\u958b\u59cb\u65b0\u7684\u4e00\u5c40\uff1f", L"Would you like to start a new run?");
        Add(L"map.victory.panel1", L"\u6700\u5f8c\u4e00\u64ca\u7d42\u65bc\u64ca\u5012\u4e86\u9b54\u738b\u3002", L"The final blow brings the boss down.");
        Add(L"map.victory.panel2", L"\u7a7f\u8d8a\u8ff7\u5bae\u76e1\u982d\u7684\u9580\u3002", L"You step through the maze's final door.");
        Add(L"map.victory.panel3", L"\u8ff7\u5bae\u4e4b\u5916\uff0c\u9084\u6709\u65b0\u7684\u65c5\u7a0b\u3002", L"A new journey awaits beyond the maze.");
        Add(L"map.victory.reveal", L"\u9ede\u64ca\u4ee5\u63ed\u9732", L"CLICK TO REVEAL");
        Add(L"map.victory.continue", L"\u9ede\u64ca\u7e7c\u7e8c", L"CLICK TO CONTINUE");
        Add(L"intro.panel1",    L"……頭好痛。這裡是什麼地方？", L"...My head hurts. Where am I?");
        Add(L"intro.panel2",    L"道具袋和卡組都還在。", L"My pouch and deck are still here.");
        Add(L"intro.panel3",    L"看來得想辦法穿越迷宮了", L"Looks like I'll have to find a way through the maze...");
        Add(L"intro.begin",     L"點擊任意處進入遊戲", L"CLICK ANYWHERE TO BEGIN");
        Add(L"ui.language",     L"語言", L"Language");
        Add(L"ui.easy",         L"簡單", L"Easy");
        Add(L"ui.normal",       L"普通", L"Normal");
        Add(L"ui.hard",         L"困難", L"Hard");
        Add(L"ui.player",       L"玩家", L"Player");
        Add(L"ui.cpu",          L"電腦", L"CPU");
        Add(L"ui.settings.title", L"遊戲設定", L"Game Settings");
        Add(L"ui.start.new",    L"開始新遊戲", L"Start New Game");
        Add(L"ui.return.home",  L"返回首頁", L"Return to Home");
        Add(L"ui.exit",         L"離開遊戲", L"Exit Game");
        Add(L"ui.confirm",      L"確認", L"Confirm");
        Add(L"ui.continue",     L"繼續", L"Continue");
        Add(L"ui.item.box",     L"開啟道具箱", L"Open Item Box");
        Add(L"ui.select.difficulty", L"選擇電腦難度", L"Select CPU Difficulty");
        Add(L"ui.hand.select",  L"你的手牌／選擇一張牌", L"Your Hand / Select One Card");

        Add(L"ui.round",        L"第 {0:00} 回合", L"ROUND {0:00}");
        Add(L"ui.tie",          L"平手", L"IT'S A TIE");
        Add(L"ui.round.win",    L"你贏了這回合 ／ 對方 -{0} HP", L"YOU WIN  /  enemy -{0} HP");
        Add(L"ui.round.lose",   L"對方 贏了這回合 ／ 你 -{0} HP", L"enemy WINS  /  YOU -{0} HP");
        Add(L"ui.victory",      L"勝利", L"VICTORY");
        Add(L"ui.defeat",       L"失敗", L"DEFEAT");
        Add(L"ui.victory.detail", L"你擊敗了 CPU 對手。", L"You defeated the CPU opponent.");
        Add(L"ui.defeat.detail",  L"你的生命值已歸零，CPU 贏得了這場對決。", L"Your HP has reached zero. The CPU wins this duel.");
        Add(L"ui.victory.line", L"勝利：你擊敗了 CPU", L"VICTORY - YOU DEFEATED THE CPU");
        Add(L"ui.defeat.line",  L"失敗：CPU 獲勝", L"DEFEAT - THE CPU WINS");
        Add(L"ui.play.again",   L"再玩一次", L"Play Again");
        Add(L"ui.used.cards",   L"已使用卡牌", L"USED CARDS");
        Add(L"ui.item.title",   L"道具箱：請選擇一個道具", L"ITEM BOX / SELECT AN ITEM");
        Add(L"ui.close",        L"關閉", L"Close");
        Add(L"ui.initial.title", L"初始卡牌組成", L"INITIAL CARD COMPOSITION");
        Add(L"ui.initial.combined", L"合計初始卡牌", L"COMBINED INITIAL DECK");
        Add(L"ui.settings.difficulty", L"新遊戲難度", L"NEW GAME DIFFICULTY");
        Add(L"ui.settings.hint", L"難度會在開始新遊戲時生效。", L"Difficulty takes effect when starting a new game.");
        Add(L"ui.home.desc",    L"以經典猜拳為基礎的策略卡牌對戰。", L"A strategic card battle based on the classic game.");
        Add(L"ui.home.footer",  L"按下「開始遊戲」選擇難度並展開對決。", L"Press START GAME to choose difficulty and begin your duel.");

        // ---- Messages (msg.*) ----
        Add(L"msg.hp.full",        L"你的生命值已滿。", L"Your HP is already full.");
        Add(L"msg.magnifier",      L"放大鏡：對手持有 {0}", L"Magnifying Glass: the CPU holds {0}");
        Add(L"msg.crystal",        L"水晶球已啟動：出牌後會移除對手一張未選擇的牌", L"Crystal Ball armed: an unselected CPU card will be removed");
        Add(L"msg.crystal.removed", L"水晶球移除了 CPU 一張未選擇的牌", L"Crystal Ball removed one unselected CPU card");
        Add(L"msg.cutter",         L"裁牌刀移除了 CPU 的一張手牌", L"Card Cutter removed one card from the CPU's hand");
        Add(L"msg.dagger",         L"詛咒匕首已裝備：本回合獲勝時額外 +1 傷害", L"Cursed Dagger armed: +1 damage if you win this round");
        Add(L"msg.shield",         L"護盾已啟動：抵擋下一次受到的傷害", L"Shield active: the next damage you take is blocked");
        Add(L"msg.potion",         L"生命藥水恢復了 1 點 HP", L"Health Potion restored 1 HP");
        Add(L"msg.transformer",    L"變形器：{0} 變成了 {1}", L"Transformer changed {0} into {1}");
        Add(L"msg.exchanger",      L"交換器：隨機與對手交換了一張牌", L"Exchanger swapped one random card with the CPU");

        // ---- Battle log (BattleNote keys). {0} = subject (player / enemy name), {1} = number ----
        Add(L"log.shield",      L"{0} 的護盾擋下了傷害", L"{0}'s shield blocked the damage");
        Add(L"log.redeal",      L"棄牌堆重新洗牌並發牌", L"Discard pile reshuffled and redealt");
        Add(L"battle.enemy.heal",   L"{0} 恢復了 {1} 點 HP。", L"{0} recovered {1} HP.");
        Add(L"battle.dagger.tie",   L"{0} 在平手時造成了 {1} 點傷害。", L"{0} dealt {1} damage on the tie.");
        Add(L"battle.redimp.rage",  L"{0} 的怒火額外造成了 {1} 點傷害。", L"{0}'s rage dealt {1} extra damage.");
        Add(L"battle.blue.block",   L"{0} 擋下了受到的第一次傷害！", L"{0} blocked the first damage it received!");
        Add(L"battle.purple.chant", L"惡魔正在詠唱咒語……", L"The demon is chanting a spell...");
        Add(L"battle.purple.swap",  L"咒語完成！你的牌已與怪物原本準備出的牌交換！", L"The spell is complete! Your card has been exchanged with the monster's chosen card!");

        // ---- Map ----
        Add(L"map.battle", L"戰鬥", L"Battle");
        Add(L"map.rest", L"休息", L"Rest");
        Add(L"map.elite", L"精英", L"Elite");
        Add(L"map.boss", L"Boss", L"BOSS");
        Add(L"map.hp", L"生命：{0} / {1}", L"HP: {0} / {1}");
        Add(L"map.rest.healed", L"在休息區恢復了 {0} 點 HP", L"Rested and restored {0} HP");
        Add(L"reward.title", L"戰利品", L"Reward");
        Add(L"reward.found", L"你發現了一個道具，要拿走嗎？", L"You found an item. Take it?");
        Add(L"reward.take", L"拿取", L"Take");
        Add(L"reward.skip", L"放棄", L"Skip");
        Add(L"map.floor", L"第 {0} / {1} 層", L"Floor {0} / {1}");
        Add(L"rest.title", L"營火", L"Campfire");
        Add(L"rest.hint", L"選擇一項：", L"Choose one:");
        Add(L"rest.heal", L"休息", L"Rest");
        Add(L"rest.heal.desc", L"恢復最大生命的 {0}%（+{1} HP）", L"Restore {0}% max HP (+{1} HP)");
        Add(L"rest.remove", L"整理卡組", L"Purge a Card");
        Add(L"rest.remove.desc", L"永久移除卡組中的一張牌（目前 {0} 張）", L"Permanently remove one card from the deck ({0} now)");
        Add(L"rest.remove.min", L"卡組至少需保留 {0} 張", L"The deck must keep at least {0} cards");
        Add(L"rest.remove.title", L"選擇要移除的卡牌", L"Choose a card to remove");
        Add(L"rest.deck.size", L"目前卡組：{0} 張", L"Deck: {0} cards");
        Add(L"rest.removed", L"已從卡組移除 {0}（剩 {1} 張）", L"Removed {0} from the deck ({1} cards left)");
        Add(L"map.event", L"事件", L"Event");
        Add(L"map.remains", L"遺骸", L"Remains");
        Add(L"event.leave", L"離開", L"Leave");
        Add(L"event.left", L"你轉身離開了。", L"You walked away.");

        Add(L"event.altar.title", L"血之祭壇", L"Blood Altar");
        Add(L"event.altar.desc", L"一座祭壇散發著詭異的紅光，願意以鮮血交換一件道具。",
            L"A strange altar glows red. It will trade an item for your blood.");
        Add(L"event.altar.weak", L"生命值不足，無法獻祭。", L"Not enough HP to make the offering.");
        Add(L"event.altar.take", L"獻出鮮血（-{0} HP，獲得隨機道具）", L"Offer blood (-{0} HP, get a random item)");
        Add(L"event.altar.result", L"你失去了 {0} 點 HP，獲得了 {1}。", L"You lost {0} HP and obtained {1}.");

        Add(L"event.spring.title", L"寧靜之泉", L"Quiet Spring");
        Add(L"event.spring.desc", L"你發現一處寧靜的泉水，可以休息療傷，或是燒掉一張不需要的牌。",
            L"You find a quiet spring. Rest and heal, or burn away a card you don't need.");
        Add(L"event.spring.small", L"卡組張數過少，無法再刪除。", L"Your deck is too small to remove more cards.");
        Add(L"event.spring.heal", L"飲用泉水（恢復 {0} HP）", L"Drink the water (restore {0} HP)");
        Add(L"event.spring.remove", L"從卡組刪除一張牌", L"Remove a card from your deck");
        Add(L"event.spring.pick", L"選擇要從卡組刪除的牌種：", L"Choose a card type to remove from your deck:");
        Add(L"event.spring.healed", L"你恢復了 {0} 點 HP。", L"You restored {0} HP.");
        Add(L"event.spring.removed", L"卡組中的一張「{0}」被刪除了。", L"One {0} was removed from your deck.");
        Add(L"event.casino.title", L"賭場", L"Casino");
        Add(L"event.casino.desc", L"荷官對你微笑：「押上一個道具，一半機率翻成兩個，輸了就什麼都沒有。」",
            L"The dealer grins: \"Stake one item. Half the time you win two new ones. Otherwise, nothing.\"");
        Add(L"event.casino.noitem", L"你沒有任何道具可以下注。", L"You have no items to bet.");
        Add(L"event.casino.bet", L"賭一把（花費 1 個隨機道具，50% 獲得 2 個）", L"Gamble (spend 1 random item, 50% to win 2)");
        Add(L"event.casino.win", L"你押上了 {0}，贏得了 {1} 和 {2}！", L"You staked {0} and won {1} and {2}!");
        Add(L"event.casino.lose", L"你押上了 {0}，卻什麼也沒得到……", L"You staked {0} and got nothing...");

        Add(L"event.scientist.title", L"瘋狂科學家", L"Mad Scientist");
        Add(L"event.scientist.desc", L"一位科學家對著燒杯狂笑：「讓我改造你的卡牌，或是你的身體！」",
            L"A scientist cackles over his beakers: \"Let me rework your cards... or your body!\"");
        Add(L"event.scientist.weak", L"生命值不足，無法進行抽血實驗。", L"Not enough HP for the blood experiment.");
        Add(L"event.scientist.morph", L"改造一張牌（隨機變成另外兩種之一）", L"Transmute a card (becomes one of the other two at random)");
        Add(L"event.scientist.vital", L"抽血實驗（-{0} HP，最大生命 +{1}）", L"Blood experiment (-{0} HP, +{1} max HP)");
        Add(L"event.scientist.pick", L"選擇要改造的牌種：", L"Choose a card type to transmute:");
        Add(L"event.scientist.morphed", L"卡組中的一張「{0}」變成了「{1}」。", L"One {0} in your deck became {1}.");
        Add(L"event.scientist.vitalized", L"你失去了 {0} 點 HP，最大生命上限增加了 {1}。", L"You lost {0} HP and your max HP increased by {1}.");

        Add(L"remains.title", L"冒險者遺骸", L"Adventurer's Remains");
        Add(L"remains.desc", L"你在遺骸旁找到了兩個道具。", L"You found two items beside the remains.");
    }
}
