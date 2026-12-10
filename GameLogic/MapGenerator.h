#pragma once
// GameLogic/MapGenerator.h  —— 只有資料與規則，不依賴 WinForms
namespace CardDuel
{
    using namespace System;
    using namespace System::Collections::Generic;

    // 新增的型別一律加在最後，避免改變既有數值
    public enum class MapNodeType { Battle, Rest, Boss, Elite, Event, Remains };

    public ref class MapNode
    {
    public:
        int Floor;              // 0-based，0 = 第1層
        int Col;
        MapNodeType Type;
        bool Visited;
        List<MapNode^>^ Next;

        MapNode(int floor, int col, MapNodeType type)
        {
            Floor = floor; Col = col; Type = type; Visited = false;
            Next = gcnew List<MapNode^>();
        }
    };

    public ref class GameMap
    {
    public:
        literal int Floors = 10;               // 0..7 戰鬥/精英/休息, 8 休息(固定), 9 Boss
        literal int Cols = 5;
        literal int StartCount = 3;            // 第 0 層固定只有 3 個起點
        literal int PathCount = 5;             // 路徑數 > 起點數：多出的路徑從同一起點分岔
        literal int RestFloor = Floors - 2;    // Boss 前一層固定為休息區
        literal int MinSpecialFloor = 3;       // 精英與中途休息點最早出現的樓層

        List<MapNode^>^ Nodes;
        array<MapNode^, 2>^ Grid;

        static GameMap^ Generate(Random^ rng)
        {
            GameMap^ m = gcnew GameMap();
            m->Nodes = gcnew List<MapNode^>();
            m->Grid = gcnew array<MapNode^, 2>(Floors, Cols);

            // 挑 StartCount 個不同的起點欄位（cols 前 StartCount 個）
            List<int>^ cols = gcnew List<int>();
            for (int c = 0; c < Cols; ++c) cols->Add(c);
            for (int i = cols->Count - 1; i > 0; --i) {
                int j = rng->Next(i + 1);
                int t = cols[i]; cols[i] = cols[j]; cols[j] = t;
            }

            // 每條路徑從第 0 層走到休息層；路徑會共用節點而形成分岔/合流
            // 路徑 p 使用第 (p % StartCount) 個起點，所以起點一定剛好 3 個
            for (int p = 0; p < PathCount; ++p) {
                int cur = cols[p % StartCount];
                for (int f = 0; f < RestFloor; ++f) {
                    MapNode^ from = m->Get(f, cur);
                    int next = m->PickNextCol(rng, f, cur);
                    MapNode^ to = m->Get(f + 1, next);
                    if (!from->Next->Contains(to)) from->Next->Add(to);
                    cur = next;
                }
            }

            // 所有休息點都連到唯一的 Boss（置中）
            MapNode^ boss = m->Get(Floors - 1, Cols / 2);
            boss->Type = MapNodeType::Boss;
            for (int c = 0; c < Cols; ++c)
                if (m->Grid[RestFloor, c] != nullptr)
                    m->Grid[RestFloor, c]->Next->Add(boss);

            m->AssignTypes(rng);
            return m;
        }

    private:
        MapNode^ Get(int f, int c)
        {
            if (Grid[f, c] == nullptr) {
                Grid[f, c] = gcnew MapNode(f, c, MapNodeType::Battle);
                Nodes->Add(Grid[f, c]);
            }
            return Grid[f, c];
        }

        // 由低樓層往高樓層決定節點類型（父節點一定先決定好）
        void AssignTypes(Random^ rng)
        {
            for (int f = 0; f < Floors; ++f)
                for (int c = 0; c < Cols; ++c) {
                    MapNode^ n = Grid[f, c];
                    if (n == nullptr) continue;
                    if (f == 0) n->Type = MapNodeType::Battle;
                    else if (f == RestFloor) n->Type = MapNodeType::Rest;
                    else if (f == Floors - 1) n->Type = MapNodeType::Boss;
                    else n->Type = RollType(rng, n);
                }
        }

        MapNodeType RollType(Random^ rng, MapNode^ n)
        {
            bool allowElite = n->Floor >= MinSpecialFloor;
            bool allowRest = n->Floor >= MinSpecialFloor && n->Floor < RestFloor - 1;
            bool allowEvent = n->Floor >= 1;
            bool allowRemains = n->Floor >= MinSpecialFloor;

            // 與父節點同類型時不再重複出現
            for each(MapNode ^ p in Nodes) {
                if (!p->Next->Contains(n)) continue;
                if (p->Type == MapNodeType::Elite) allowElite = false;
                if (p->Type == MapNodeType::Rest) allowRest = false;
                if (p->Type == MapNodeType::Event) allowEvent = false;
                if (p->Type == MapNodeType::Remains) allowRemains = false;
            }

            int roll = rng->Next(100);
            if (allowElite && roll < 18) return MapNodeType::Elite;
            if (allowRest && roll >= 18 && roll < 36) return MapNodeType::Rest;
            if (allowEvent && roll >= 36 && roll < 52) return MapNodeType::Event;
            if (allowRemains && roll >= 52 && roll < 60) return MapNodeType::Remains;
            return MapNodeType::Battle;
        }

        // 往上一層走的欄位：隨機 -1/0/+1，並排除會與既有連線交叉的走法
        int PickNextCol(Random^ rng, int f, int from)
        {
            array<int>^ d = gcnew array<int>{ -1, 0, 1 };
            for (int i = 2; i > 0; --i) {
                int j = rng->Next(i + 1);
                int t = d[i]; d[i] = d[j]; d[j] = t;
            }
            for (int i = 0; i < 3; ++i) {
                int to = from + d[i];
                if (to < 0 || to >= Cols) continue;
                if (!WouldCross(f, from, to)) return to;
            }
            return from; // 直走永遠安全
        }

        bool WouldCross(int f, int from, int to)
        {
            if (to == from) return false;
            MapNode^ other = Grid[f, to];
            MapNode^ target = Grid[f + 1, from];
            return other != nullptr && target != nullptr && other->Next->Contains(target);
        }
    };
}