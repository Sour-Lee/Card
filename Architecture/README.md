# Project Architecture

This document defines the planned boundaries for the growing game project.

## Current state

The current WinForms implementation is still centered in the root-level `Form1.h`.
The folders below are preparation for gradual extraction. Existing gameplay behavior
should remain unchanged while code is moved in small, testable steps.

## Feature classification

| Area | Responsibility | Planned contents |
|---|---|---|
| Core | Shared game types and constants | Card types, game configuration, shared enums |
| GameLogic | Rules and round resolution | Deck, hand, discard pile, damage, item effects, round flow |
| AI | CPU decision making | Difficulty strategies, card selection, item decisions |
| UI | Windows Forms presentation | Home, battle, settings, result and item-box screens |
| Data | Tunable game data | Item definitions, card definitions, difficulty settings |
| Assets | Art and presentation resources | Card art, item cards, enemy portraits, backgrounds, UI art |

## Suggested extraction order

1. Move shared enums and simple data definitions into Core.
2. Move deck and round rules into GameLogic.
3. Move CPU card selection and difficulty logic into AI.
4. Move item definitions and other tunable values into Data.
5. Split the large Form1 UI construction into focused UI components.
6. Keep Form1 as the application entry screen/controller that connects these parts.

## Dependency direction

- Core should not depend on UI.
- GameLogic may depend on Core, but not on Windows Forms controls.
- AI may read game-state data and return decisions; it should not manipulate UI controls.
- UI displays state and forwards player actions to game logic.
- Data supplies definitions/configuration to game logic and UI.
- Assets are loaded by UI/presentation code, not by game rules.

## Naming and maintenance

- Use one primary class or closely related type group per header/source pair.
- Keep visual layout code out of game-rule classes.
- Keep image file paths in one asset-path/configuration location rather than scattering strings.
- Avoid adding new functionality directly to Form1.h unless it is UI wiring.
- After each extraction, build the Visual Studio project before continuing.

## Current Form1.h responsibility map

The following is a classification of the existing methods, not a claim that they have
already been moved into separate files.

| Existing methods | Future destination |
|---|---|
| `InitializeGame`, `StartNewGame`, `Shuffle`, `RedealIfNeeded`, `ApplyDamage`, `CompareCards`, `PlayRound` | GameLogic |
| `ChooseCpuCard` | AI |
| `CardName`, `CardSymbol`, `ItemIcon`, item name/description definitions | Core or Data |
| `BuildInterface`, `BuildHomeScreen`, `BuildSettingsScreen`, `BuildResultScreen`, `BuildInitialCompositionScreen`, `ShowEndGameScreen`, `ShowInitialCompositionScreen`, `UpdateInterface`, `UpdateDeckTracker`, `Log`, `MakePanel`, `MakeLabel`, `MakeButton`, `ShowCardImage`, `ClearCardImage` | UI |
| `OnStartGame`, `OnNewGame`, `OnItemClick`, `OnHandCardClick`, `OnPlayCardClick`, settings and screen event handlers | UI/controller; forward rule-changing actions to GameLogic |

## Important migration rule

Do not move all methods in one large change. Extract one responsibility at a time,
update the Visual Studio project file when new headers/sources are introduced, then
build and verify before moving to the next area. Keep the current root-level project
files in place until the reorganized project is confirmed to build.
