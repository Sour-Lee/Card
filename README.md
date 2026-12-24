# Project Architecture

How the game is split up, and which dependencies are allowed. This document describes the
**current** state of the code, not a plan.

## Layers

| Area | Responsibility | Files |
|---|---|---|
| Core | Shared game types and constants | `GameTypes.h` (`CardType`, `GameConfig`) |
| Data | Tunable definitions and all display text | `ItemData.h`, `EnemyData.h`, `EventData.h`, `Strings.h/.cpp` |
| GameLogic | Rules; no WinForms, no display text | `CardRules.h`, `BattleState.h`, `BattleRules.h`, `ItemRules.h`, `EnemyAbilityLogic.h`, `EventRules.h`, `MapGenerator.h` |
| AI | CPU decisions (returns a choice, never touches the UI) | `CpuAi.h` |
| UI | Reusable WinForms controls | `StsControls.h`, `EventScreen.h`, `ComicPanel.h` |
| Form1 | Screen flow / controller: builds the screens, forwards player actions to GameLogic, turns results into text and images | `Form1.h`, `Form1.cpp` |
| Assets | Art (loaded by Form1 / UI only) | `Assets\...` |

## Dependency direction

- Core depends on nothing.
- GameLogic and AI may use Core and Data, but never Windows Forms controls.
- GameLogic does not produce display text. It returns numbers, cards and `Strings` **keys**
  (`BattleNote`, `ItemResult`, `EventResult`); Form1 formats them with `Strings::Get`.
- UI controls display state and raise events; they do not contain game rules.
- Assets are loaded by Form1 / UI code, never by rules.

## Where a battle lives

```
Form1 (controller)
 ├─ BattleState        data of one battle: hands, discard pile, HP, shield, round number
 ├─ BattleRules        StartBattle / RedealIfNeeded / ResolveRound / ApplyDamage  -> RoundResult + BattleNotes
 ├─ ItemRules          Check / Use (item effects on the BattleState)              -> ItemResult
 ├─ EnemyAbilityLogic  per-enemy abilities, called by BattleRules
 └─ CpuAi              ChooseCard(...) -> index into the CPU hand
```

Run-level state (map position, run HP / max HP, inventory counts, deck composition) is still owned
by Form1 and passed into the rules.

## What is still in Form1

Form1.cpp is mostly screen construction (`Build*Screen`), screen switching and event handlers.
Remaining candidates for extraction, in a sensible order:

1. Rest / reward / remains modals -> `UI/` panels (like `EventScreen`).
2. Map drawing (`DrawMap`, `DrawNodeIcon`, `DrawLegend`) -> `UI/MapView`.
3. Item-box modal and battle HUD -> `UI/`.

## Maintenance rules

- One primary class (or a closely related group) per header.
- New rules go to GameLogic, new numbers/text to Data; avoid adding game rules to `Form1.cpp`.
- Add new enum values at the END only (button tags and arrays are indexed by them).
- Keep asset file names in the Data classes rather than scattering path strings.
- Every user-visible string goes through `Strings` (both languages). Do not write
  `GetLanguage() == ZhTW ? ... : ...` in code.
- After each change, build the Visual Studio project (Debug and Release) before moving on.
