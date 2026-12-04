#pragma once
// GameLogic/MapGenerator.h  —— 只有資料與規則，不依賴 WinForms
namespace CardDuel
{
    using namespace System;
    using namespace System::Collections::Generic;

    public enum class MapNodeType { Battle, Rest, Boss };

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
        literal int Floors = 5;      // 0..2 戰鬥, 3 休息, 4 Boss
        literal int Cols = 4;
        literal int PathCount = 3;

        List<MapNode^>^ Nodes;
        array<MapNode^, 2>^ Grid;

        static GameMap^ Generate(Random^ rng)
        {
            GameMap^ m = gcnew GameMap();
            m->Nodes = gcnew List<MapNode^>();
            m->Grid = gcnew array<MapNode^, 2>(Floors, Cols);

            // 挑 PathCount 個不同的起點欄位
            List<int>^ cols = gcnew List<int>();
            for (int c = 0; c < Cols; ++c) cols->Add(c);
            for (int i = cols->Count - 1; i > 0; --i) {
                int j = rng->Next(i + 1);
                int t = cols[i]; cols[i] = cols[j]; cols[j] = t;
            }

            const int restFloor = Floors - 2;
            for (int p = 0; p < PathCount; ++p) {
                int cur = cols[p];
                for (int f = 0; f < restFloor; ++f) {
                    MapNode^ from = m->Get(f, cur, MapNodeType::Battle);
                    int next = m->PickNextCol(rng, f, cur);
                    MapNodeType t = (f + 1 == restFloor) ? MapNodeType::Rest : MapNodeType::Battle;
                    MapNode^ to = m->Get(f + 1, next, t);
                    if (!from->Next->Contains(to)) from->Next->Add(to);
                    cur = next;
                }
            }

            // 所有休息點都連到唯一的 Boss（置中）
            MapNode^ boss = m->Get(Floors - 1, Cols / 2, MapNodeType::Boss);
            for (int c = 0; c < Cols; ++c)
                if (m->Grid[restFloor, c] != nullptr)
                    m->Grid[restFloor, c]->Next->Add(boss);
            return m;
        }

    private:
        MapNode^ Get(int f, int c, MapNodeType t)
        {
            if (Grid[f, c] == nullptr) {
                Grid[f, c] = gcnew MapNode(f, c, t);
                Nodes->Add(Grid[f, c]);
            }
            return Grid[f, c];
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