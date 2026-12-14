#include "pch.h"
#include "Form1.h"

namespace CppCLRWinFormsProject
{
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;
    using CardDuel::CardType;
    using CardDuel::ItemType;

String^ Form1::Tr(String^ key) {
            return CardDuel::Strings::Get(key);
        }

String^ Form1::CardName(CardType card) {
            if (card == CardType::Rock) return Tr(L"card.rock");
            if (card == CardType::Paper) return Tr(L"card.paper");
            return Tr(L"card.scissors");
        }

String^ Form1::ItemName(int index) { return Tr(CardDuel::ItemDatabase::NameKey(CardDuel::ItemDatabase::FromIndex(index))); }

String^ Form1::ItemDesc(int index) { return Tr(CardDuel::ItemDatabase::DescKey(CardDuel::ItemDatabase::FromIndex(index))); }

String^ Form1::ItemIconPath(int index) { return L"Assets\\Items\\" + CardDuel::ItemDatabase::IconFile(CardDuel::ItemDatabase::FromIndex(index)); }

int Form1::ItemIdx(ItemType t) { return CardDuel::ItemDatabase::Index(t); }

void Form1::RegisterLocalizedKey(Control^ control, String^ key) {
            localizedKeys[control] = key;
            control->Text = Tr(key);
        }

void Form1::AddNote(String^ note) {
            if (roundNote == nullptr || roundNote->Length == 0) roundNote = note;
            else roundNote = roundNote + L"  |  " + note;
        }

void Form1::DrawTopBar(Object^ sender, PaintEventArgs^ e) {
            Control^ c = safe_cast<Control^>(sender);
            Graphics^ g = e->Graphics;
            int w = c->Width, h = c->Height;
            if (w < 1 || h < 4) return;
            Drawing2D::LinearGradientBrush^ b = gcnew Drawing2D::LinearGradientBrush(
                Rectangle(0, 0, w, h), Color::FromArgb(74, 44, 46), Color::FromArgb(30, 20, 24),
                Drawing2D::LinearGradientMode::Vertical);
            g->FillRectangle(b, 0, 0, w, h);
            delete b;
            Pen^ dark = gcnew Pen(Color::FromArgb(10, 6, 8), 4.0f);
            g->DrawLine(dark, 0, h - 2, w, h - 2);
            delete dark;
            Pen^ trim = gcnew Pen(gold, 2.0f);
            g->DrawLine(trim, 0, h - 4, w, h - 4);
            delete trim;
        }

void Form1::DrawArena(Object^ sender, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            SolidBrush^ shadow = gcnew SolidBrush(Color::FromArgb(95, 0, 0, 0));
            g->FillEllipse(shadow, 90, 330, 180, 28);
            g->FillEllipse(shadow, 836, 330, 180, 28);
            delete shadow;
            Pen^ trim = gcnew Pen(Color::FromArgb(160, 226, 177, 112), 2.0f);
            g->DrawLine(trim, 0, arenaPanel->Height - 2, arenaPanel->Width, arenaPanel->Height - 2);
            delete trim;
        }

void Form1::DrawHpBar(Object^ sender, PaintEventArgs^ e) {
            Panel^ bar = safe_cast<Panel^>(sender);
            bool isPlayer = (bar == playerHpBar);
            int hp = isPlayer ? playerHp : cpuHp;
            int maxVal = isPlayer ? MaxHp : (cpuMaxHp > 0 ? cpuMaxHp : MaxHp);
            Color c = isPlayer ? Color::FromArgb(110, 200, 140) : Color::FromArgb(222, 84, 96);
            int w = bar->Width, h = bar->Height;
            Graphics^ g = e->Graphics;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;

            RectangleF full(0.5f, 0.5f, (float)w - 2.0f, (float)h - 2.0f);
            Drawing2D::GraphicsPath^ path = CardDuel::StsDraw::RoundRect(full, 7.0f);
            SolidBrush^ back = gcnew SolidBrush(Color::FromArgb(36, 20, 24));
            g->FillPath(back, path);
            delete back;

            int fillW = (int)((w - 3) * hp / (float)maxVal);
            if (fillW > 0) {
                Drawing2D::GraphicsState^ st = g->Save();
                g->SetClip(path);
                RectangleF fr(1.0f, 1.0f, (float)fillW, (float)h - 3.0f);
                Drawing2D::LinearGradientBrush^ gb = gcnew Drawing2D::LinearGradientBrush(fr,
                    CardDuel::StsDraw::Scale(c, 1.3f), CardDuel::StsDraw::Scale(c, 0.7f),
                    Drawing2D::LinearGradientMode::Vertical);
                g->FillRectangle(gb, fr);
                delete gb;
                g->Restore(st);
            }

            Pen^ edge = gcnew Pen(Color::FromArgb(14, 8, 10), 2.0f);
            g->DrawPath(edge, path);
            delete edge;
            Pen^ trim = gcnew Pen(Color::FromArgb(150, 226, 177, 112), 1.0f);
            g->DrawPath(trim, path);
            delete trim;
            delete path;

            Drawing::Font^ f = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            String^ text = String::Format(L"{0} / {1}", hp, maxVal);
            RectangleF tr(0.0f, 0.0f, (float)w, (float)h);
            SolidBrush^ sh = gcnew SolidBrush(Color::FromArgb(200, 0, 0, 0));
            g->DrawString(text, f, sh, RectangleF(1.0f, 1.0f, (float)w, (float)h), sf);
            SolidBrush^ wb = gcnew SolidBrush(Color::White);
            g->DrawString(text, f, wb, tr, sf);
            delete sh; delete wb; delete sf; delete f;
        }

int Form1::FloorY(int floor) { return 1160 - floor * 110; }

int Form1::NodeSpacing() { return 80; }

Point Form1::NodeCenter(CardDuel::MapNode^ n) {
            int mid = mapCanvas->ClientSize.Width / 2;
            int spacing = NodeSpacing();
            int cx = (n->Floor == CardDuel::GameMap::Floors - 1)
                ? mid
                : mid + (int)((n->Col - (CardDuel::GameMap::Cols - 1) / 2.0) * spacing);
            return Point(cx, FloorY(n->Floor));
        }

int Form1::NodeRadius(CardDuel::MapNode^ n) {
            return n->Type == CardDuel::MapNodeType::Boss ? 34 : 26;
        }

String^ Form1::NodeKey(CardDuel::MapNodeType t) {
            if (t == CardDuel::MapNodeType::Boss) return L"map.boss";
            if (t == CardDuel::MapNodeType::Rest) return L"map.rest";
            if (t == CardDuel::MapNodeType::Elite) return L"map.elite";
            if (t == CardDuel::MapNodeType::Event) return L"map.event";
            if (t == CardDuel::MapNodeType::Remains) return L"map.remains";
            return L"map.battle";
        }

void Form1::BuildMapScreen() {
            Color parchment = Color::FromArgb(208, 183, 141);
            int formW = this->ClientSize.Width;

            mapPanel = gcnew BufferedPanel();
            mapPanel->Dock = DockStyle::Fill;
            mapPanel->BackColor = parchment;

            mapHeaderPanel = gcnew BufferedPanel();
            mapHeaderPanel->Size = Drawing::Size(formW, 60);   // set before anchoring children
            mapHeaderPanel->Dock = DockStyle::Top;
            mapHeaderPanel->Height = 60;
            mapHeaderPanel->Paint += gcnew PaintEventHandler(this, &Form1::DrawTopBar);

            mapViewport = gcnew Panel();
            mapViewport->Dock = DockStyle::Fill;
            mapViewport->BackColor = parchment;
            mapViewport->AutoScroll = true;

            mapCanvas = gcnew BufferedPanel();
            mapCanvas->Dock = DockStyle::Top;
            mapCanvas->Height = MapCanvasHeight;
            mapCanvas->BackColor = parchment;
            mapCanvas->Paint += gcnew PaintEventHandler(this, &Form1::DrawMap);
            mapCanvas->MouseMove += gcnew MouseEventHandler(this, &Form1::OnMapMouseMove);
            mapCanvas->MouseClick += gcnew MouseEventHandler(this, &Form1::OnMapMouseClick);

            mapAvatarLabel = MakeLabel(L"", 12, 6, 48, 48, 12, gold, true);
            mapAvatarLabel->BackColor = Color::FromArgb(43, 32, 52);
            mapAvatarLabel->BorderStyle = BorderStyle::FixedSingle;
            mapAvatarLabel->Image = wizardAvatarImage;
            mapAvatarLabel->ImageAlign = ContentAlignment::MiddleCenter;

            mapHpLabel = MakeLabel(L"", 72, 14, 220, 32, 13, Color::FromArgb(241, 115, 126), true);
            mapHpLabel->TextAlign = ContentAlignment::MiddleLeft;

            mapStatusLabel = MakeLabel(L"", 300, 14, 520, 32, 11, muted, true);
            mapStatusLabel->TextAlign = ContentAlignment::MiddleCenter;

            CardDuel::StsButton^ mapDeck = MakeButton(L"", formW - 262, 8, 64, 44, gold, Color::FromArgb(28, 28, 32));
            mapDeck->Image = deckIconImage;
            mapDeck->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            mapDeck->Click += gcnew EventHandler(this, &Form1::OnDeckClick);
            mapDeckButton = mapDeck;
            if (itemToolTip != nullptr) itemToolTip->SetToolTip(mapDeckButton, Tr(L"ui.deck"));

            CardDuel::StsButton^ mapSettings = MakeButton(L"", formW - 110, 12, 100, 36, panel2, Color::White);
            RegisterLocalizedKey(mapSettings, L"ui.settings");
            mapSettings->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            mapSettings->Click += gcnew EventHandler(this, &Form1::OnSettingsClick);
            mapSettingsButton = mapSettings;

            CardDuel::StsButton^ bag = MakeButton(L"", formW - 190, 8, 64, 44, gold, Color::FromArgb(28, 28, 32));
            bag->Image = inventoryBagImage;
            bag->BagFallback = true;
            bag->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            bag->Click += gcnew EventHandler(this, &Form1::OnItemBoxClick);
            mapBagButton = bag;
            if (itemToolTip != nullptr) itemToolTip->SetToolTip(mapBagButton, Tr(L"ui.item.box"));

            mapHeaderPanel->Controls->Add(mapAvatarLabel);
            mapHeaderPanel->Controls->Add(mapHpLabel);
            mapHeaderPanel->Controls->Add(mapStatusLabel);
            mapHeaderPanel->Controls->Add(mapDeckButton);
            mapHeaderPanel->Controls->Add(mapBagButton);
            mapHeaderPanel->Controls->Add(mapSettingsButton);
            mapViewport->Controls->Add(mapCanvas);
            mapPanel->Controls->Add(mapViewport);
            mapPanel->Controls->Add(mapHeaderPanel);
            // 固定圖例：放在 mapPanel（不是 mapViewport）底下，所以不會跟著捲動
            legendPanel = gcnew BufferedPanel();
            legendPanel->Size = Drawing::Size(140, 12 + 6 * 36);
            legendPanel->Location = Point(12, 72);          // 標題列(60)下方
            legendPanel->Anchor = AnchorStyles::Top | AnchorStyles::Left;
            legendPanel->BackColor = Color::FromArgb(222, 198, 158);
            legendPanel->Paint += gcnew PaintEventHandler(this, &Form1::DrawLegend);
            mapPanel->Controls->Add(legendPanel);
            legendPanel->BringToFront();
            mapPanel->Visible = false;
            this->Controls->Add(mapPanel);
        }

bool Form1::IsSelectable(CardDuel::MapNode^ n) {
            if(introPendingMap) return false;
            if (currentNode == nullptr) return n->Floor == 0;
            return currentNode->Next->Contains(n);
        }

CardDuel::MapNode^ Form1::NodeAt(Point p) {
            if (gameMap == nullptr) return nullptr;
            for each (CardDuel::MapNode ^ n in gameMap->Nodes) {
                Point c = NodeCenter(n);
                int r = NodeRadius(n);
                int dx = p.X - c.X, dy = p.Y - c.Y;
                if (dx * dx + dy * dy <= r * r) return n;
            }
            return nullptr;
        }

Color Form1::NodeInk(CardDuel::MapNodeType t) {
            if (t == CardDuel::MapNodeType::Elite) return Color::FromArgb(172, 34, 34);
            if (t == CardDuel::MapNodeType::Rest)  return Color::FromArgb(214, 112, 30);
            if (t == CardDuel::MapNodeType::Boss)  return Color::FromArgb(120, 20, 24);
            if (t == CardDuel::MapNodeType::Event)   return Color::FromArgb(40, 84, 150);
            if (t == CardDuel::MapNodeType::Remains) return Color::FromArgb(96, 84, 70);
            return Color::FromArgb(62, 42, 30);
        }

void Form1::DrawNodeIcon(Graphics^ g, CardDuel::MapNodeType t, float cx, float cy, float s, Color ink, Color hole) {
            Pen^ pen = gcnew Pen(ink, Math::Max(2.0f, s * 0.14f));
            pen->StartCap = Drawing2D::LineCap::Round;
            pen->EndCap = Drawing2D::LineCap::Round;
            SolidBrush^ br = gcnew SolidBrush(ink);
            SolidBrush^ hb = gcnew SolidBrush(hole);

            if (t == CardDuel::MapNodeType::Battle) {
                g->DrawLine(pen, cx - 0.6f * s, cy - 0.6f * s, cx + 0.5f * s, cy + 0.5f * s);
                g->DrawLine(pen, cx + 0.6f * s, cy - 0.6f * s, cx - 0.5f * s, cy + 0.5f * s);
                g->DrawLine(pen, cx, cy + 0.5f * s, cx + 0.5f * s, cy);
                g->DrawLine(pen, cx, cy + 0.5f * s, cx - 0.5f * s, cy);
            }
            else if (t == CardDuel::MapNodeType::Rest) {
                array<PointF>^ flame = gcnew array<PointF>{
                    PointF(cx, cy - 0.7f * s), PointF(cx + 0.38f * s, cy - 0.1f * s),
                        PointF(cx + 0.32f * s, cy + 0.3f * s), PointF(cx, cy + 0.45f * s),
                        PointF(cx - 0.32f * s, cy + 0.3f * s), PointF(cx - 0.38f * s, cy - 0.1f * s) };
                g->FillClosedCurve(br, flame);
                SolidBrush^ core = gcnew SolidBrush(hole);
                array<PointF>^ inner = gcnew array<PointF>{
                    PointF(cx, cy - 0.2f * s), PointF(cx + 0.16f * s, cy + 0.1f * s),
                        PointF(cx, cy + 0.32f * s), PointF(cx - 0.16f * s, cy + 0.1f * s) };
                g->FillClosedCurve(core, inner);
                delete core;
                g->DrawLine(pen, cx - 0.55f * s, cy + 0.65f * s, cx + 0.5f * s, cy + 0.5f * s);
                g->DrawLine(pen, cx + 0.55f * s, cy + 0.65f * s, cx - 0.5f * s, cy + 0.5f * s);
            }
            else if (t == CardDuel::MapNodeType::Event) {
                // Question mark
                Drawing::Font^ qf = gcnew Drawing::Font(L"Segoe UI", Math::Max(10.0f, s * 2.0f),
                    FontStyle::Bold, GraphicsUnit::Pixel);
                StringFormat^ qsf = gcnew StringFormat();
                qsf->Alignment = StringAlignment::Center;
                qsf->LineAlignment = StringAlignment::Center;
                g->DrawString(L"?", qf, br, PointF(cx, cy), qsf);
                delete qsf; delete qf;
            }
            else if (t == CardDuel::MapNodeType::Remains) {
                // Tombstone with a cross
                g->FillEllipse(br, cx - 0.45f * s, cy - 0.6f * s, 0.9f * s, 0.9f * s);
                g->FillRectangle(br, cx - 0.45f * s, cy - 0.15f * s, 0.9f * s, 0.8f * s);
                Pen^ cross = gcnew Pen(hole, Math::Max(1.5f, s * 0.12f));
                g->DrawLine(cross, cx, cy - 0.38f * s, cx, cy + 0.3f * s);
                g->DrawLine(cross, cx - 0.22f * s, cy - 0.12f * s, cx + 0.22f * s, cy - 0.12f * s);
                delete cross;
                g->DrawLine(pen, cx - 0.7f * s, cy + 0.7f * s, cx + 0.7f * s, cy + 0.7f * s);
            }
            else {
                // Elite and Boss: skull (Boss also gets horns)
                if (t == CardDuel::MapNodeType::Boss) {
                    g->DrawLine(pen, cx - 0.5f * s, cy - 0.45f * s, cx - 0.88f * s, cy - 0.95f * s);
                    g->DrawLine(pen, cx + 0.5f * s, cy - 0.45f * s, cx + 0.88f * s, cy - 0.95f * s);
                }
                g->FillEllipse(br, cx - 0.55f * s, cy - 0.7f * s, 1.1f * s, 1.0f * s);
                g->FillRectangle(br, cx - 0.3f * s, cy + 0.1f * s, 0.6f * s, 0.5f * s);
                g->FillEllipse(hb, cx - 0.36f * s, cy - 0.32f * s, 0.28f * s, 0.32f * s);
                g->FillEllipse(hb, cx + 0.08f * s, cy - 0.32f * s, 0.28f * s, 0.32f * s);
                Pen^ teeth = gcnew Pen(hole, Math::Max(1.0f, s * 0.07f));
                g->DrawLine(teeth, cx - 0.1f * s, cy + 0.32f * s, cx - 0.1f * s, cy + 0.6f * s);
                g->DrawLine(teeth, cx + 0.1f * s, cy + 0.32f * s, cx + 0.1f * s, cy + 0.6f * s);
                delete teeth;
            }
            delete pen; delete br; delete hb;
        }

void Form1::RefreshMap() {
            mapHpLabel->Text = L"\u2665 " + String::Format(Tr(L"map.hp"), runHp, MaxHp);
            mapCanvas->Invalidate();
            if (legendPanel != nullptr) legendPanel->Invalidate();
        }

void Form1::ScrollMapToCurrent() {
            int focusFloor = currentNode == nullptr ? 0 : currentNode->Floor;
            int viewH = mapViewport->ClientSize.Height;
            int targetY = FloorY(focusFloor) - (int)(viewH * 0.65);
            mapViewport->AutoScrollPosition = Point(0, Math::Max(0, targetY));
            mapCanvas->Invalidate();
        }

bool Form1::MapModalOpen() {
            return (eventScreen != nullptr && eventScreen->Visible) ||
                (remainsPanel != nullptr && remainsPanel->Visible);
        }

void Form1::OnMapMouseMove(Object^ sender, MouseEventArgs^ e) {
            if (MapModalOpen()) return;
            if ((restPanel != nullptr && restPanel->Visible) ||
                (restRemovePanel != nullptr && restRemovePanel->Visible)) return;
            CardDuel::MapNode^ n = NodeAt(e->Location);
            if (n != nullptr && !IsSelectable(n)) n = nullptr;
            if (n != hoverNode) {
                hoverNode = n;
                mapCanvas->Cursor = (n != nullptr) ? Cursors::Hand : Cursors::Default;
                mapCanvas->Invalidate();
            }
        }

void Form1::OnMapMouseClick(Object^ sender, MouseEventArgs^ e) {
            if (MapModalOpen()) return;
            if ((restPanel != nullptr && restPanel->Visible) ||
                (restRemovePanel != nullptr && restRemovePanel->Visible)) return;
            if (e->Button != System::Windows::Forms::MouseButtons::Left) return;
            CardDuel::MapNode^ n = NodeAt(e->Location);
            if (n != nullptr && IsSelectable(n)) EnterNode(n);
        }

void Form1::EnterNode(CardDuel::MapNode^ node) {
            currentNode = node;
            node->Visited = true;
            hoverNode = nullptr;
            mapCanvas->Cursor = Cursors::Default;
            itemBoxPanel->Visible = false;

            if (node->Type == CardDuel::MapNodeType::Rest) {
                mapStatusLabel->Text = L"";
                RefreshMap();
                ShowRestChoice();
                return;
            }
            if (node->Type == CardDuel::MapNodeType::Event) {
                mapStatusLabel->Text = L"";
                RefreshMap();
                ShowEventScreen();
                return;
            }
            if (node->Type == CardDuel::MapNodeType::Remains) {
                mapStatusLabel->Text = L"";
                RefreshMap();
                ShowRemainsScreen();
                return;
            }
            mapStatusLabel->Text = L"";
            mapPanel->Visible = false;
            StartBattle(node);
        }

void Form1::DrawMap(Object^ sender, PaintEventArgs^ e) {
            if (gameMap == nullptr) return;
            Graphics^ g = e->Graphics;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            int W = mapCanvas->ClientSize.Width, H = mapCanvas->ClientSize.Height;
            if (W < 10 || H < 10) return;

            // Parchment scroll with darkened edges.
            SolidBrush^ paper = gcnew SolidBrush(Color::FromArgb(208, 183, 141));
            g->FillRectangle(paper, 0, 0, W, H);
            delete paper;
            int edge = 150;
            Color shade = Color::FromArgb(0, 64, 42, 26);
            Color shadeOn = Color::FromArgb(170, 64, 42, 26);
            Drawing2D::LinearGradientBrush^ lb = gcnew Drawing2D::LinearGradientBrush(
                Rectangle(0, 0, edge, H), shadeOn, shade, Drawing2D::LinearGradientMode::Horizontal);
            g->FillRectangle(lb, 0, 0, edge, H);
            delete lb;
            Drawing2D::LinearGradientBrush^ rb = gcnew Drawing2D::LinearGradientBrush(
                Rectangle(W - edge, 0, edge, H), shade, shadeOn, Drawing2D::LinearGradientMode::Horizontal);
            g->FillRectangle(rb, W - edge, 0, edge, H);
            delete rb;
            Drawing2D::LinearGradientBrush^ tb = gcnew Drawing2D::LinearGradientBrush(
                Rectangle(0, 0, W, 120), shadeOn, shade, Drawing2D::LinearGradientMode::Vertical);
            g->FillRectangle(tb, 0, 0, W, 120);
            delete tb;
            Drawing2D::LinearGradientBrush^ bb = gcnew Drawing2D::LinearGradientBrush(
                Rectangle(0, H - 120, W, 120), shade, shadeOn, Drawing2D::LinearGradientMode::Vertical);
            g->FillRectangle(bb, 0, H - 120, W, 120);
            delete bb;

            Pen^ dimPen = gcnew Pen(Color::FromArgb(170, 92, 66, 42), 4.0f);
            dimPen->DashPattern = gcnew array<float>{ 0.6f, 1.6f };
            dimPen->DashCap = Drawing2D::DashCap::Round;
            Pen^ trailPen = gcnew Pen(Color::FromArgb(235, 70, 45, 28), 5.0f);
            Pen^ nextPen = gcnew Pen(Color::FromArgb(255, 196, 92, 30), 5.0f);
            nextPen->DashStyle = Drawing2D::DashStyle::Dash;
            Drawing::Font^ smallFont = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
            SolidBrush^ inkBrush = gcnew SolidBrush(Color::FromArgb(62, 42, 30));
            Color ink = Color::FromArgb(62, 42, 30);

            // Paths: walked = solid ink, reachable = orange dashes, others = dotted.
            for each (CardDuel::MapNode ^ n in gameMap->Nodes)
                for each (CardDuel::MapNode ^ nx in n->Next) {
                    Pen^ pen = dimPen;
                    if (n->Visited && nx->Visited) pen = trailPen;
                    else if (n == currentNode) pen = nextPen;
                    g->DrawLine(pen, NodeCenter(n), NodeCenter(nx));
                }

            // Nodes
            for each (CardDuel::MapNode ^ n in gameMap->Nodes) {
                Point c = NodeCenter(n);
                int r = NodeRadius(n);
                bool sel = IsSelectable(n);
                bool cur = (n == currentNode);
                bool hov = (n == hoverNode);
                Rectangle rc = Rectangle(c.X - r, c.Y - r, 2 * r, 2 * r);

                if (sel && !cur) {
                    int pad = hov ? 10 : 7;
                    Pen^ glow = gcnew Pen(Color::FromArgb(hov ? 255 : 170, 214, 110, 30), 3.0f);
                    g->DrawEllipse(glow, c.X - r - pad, c.Y - r - pad, 2 * (r + pad), 2 * (r + pad));
                    delete glow;
                }

                Color fill, border;
                float bw = 3.0f;
                if (cur) { fill = Color::FromArgb(240, 192, 84); border = ink; bw = 4.0f; }
                else if (n->Visited) { fill = Color::FromArgb(176, 152, 116); border = Color::FromArgb(120, 98, 72); }
                else if (sel) { fill = Color::FromArgb(238, 214, 172); border = ink; bw = 4.0f; }
                else { fill = Color::FromArgb(222, 198, 158); border = Color::FromArgb(110, 84, 58); }

                SolidBrush^ fb = gcnew SolidBrush(fill);
                g->FillEllipse(fb, rc);
                delete fb;
                Pen^ bp = gcnew Pen(border, bw);
                g->DrawEllipse(bp, rc);
                delete bp;

                float s = r * 0.62f;
                if (n->Visited && !cur) {
                    Pen^ check = gcnew Pen(Color::FromArgb(110, 88, 62), 4.0f);
                    check->StartCap = Drawing2D::LineCap::Round;
                    check->EndCap = Drawing2D::LineCap::Round;
                    array<PointF>^ pts = gcnew array<PointF>{
                        PointF(c.X - 0.45f * s, c.Y), PointF(c.X - 0.1f * s, c.Y + 0.4f * s),
                            PointF(c.X + 0.55f * s, c.Y - 0.4f * s) };
                    g->DrawLines(check, pts);
                    delete check;
                }
                else {
                    Color iconInk = cur ? ink : NodeInk(n->Type);
                    DrawNodeIcon(g, n->Type, (float)c.X, (float)c.Y, s, iconInk, fill);
                }
            }


            delete dimPen; delete trailPen; delete nextPen;
            delete smallFont; delete inkBrush;
        }

void Form1::DrawLegend(Object^ sender, PaintEventArgs^ e) {
            Control^ c = safe_cast<Control^>(sender);
            Graphics^ g = e->Graphics;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            Color ink = Color::FromArgb(62, 42, 30);

            // 外框
            Pen^ frame = gcnew Pen(ink, 3.0f);
            g->DrawRectangle(frame, 1, 1, c->Width - 3, c->Height - 3);
            delete frame;
            Pen^ inner = gcnew Pen(Color::FromArgb(120, 92, 66, 42), 1.0f);
            g->DrawRectangle(inner, 5, 5, c->Width - 11, c->Height - 11);
            delete inner;

            array<CardDuel::MapNodeType>^ legend = gcnew array<CardDuel::MapNodeType>{
                CardDuel::MapNodeType::Battle, CardDuel::MapNodeType::Elite,
                    CardDuel::MapNodeType::Rest, CardDuel::MapNodeType::Event,
                    CardDuel::MapNodeType::Remains, CardDuel::MapNodeType::Boss };

            Drawing::Font^ f = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
            SolidBrush^ inkBrush = gcnew SolidBrush(ink);
            Color lf = Color::FromArgb(238, 214, 172);
            int lx = 28;
            for (int i = 0; i < legend->Length; ++i) {
                int cy = 28 + i * 36;
                SolidBrush^ fb = gcnew SolidBrush(lf);
                Pen^ bp = gcnew Pen(ink, 2.5f);
                g->FillEllipse(fb, lx - 15, cy - 15, 30, 30);
                g->DrawEllipse(bp, lx - 15, cy - 15, 30, 30);
                delete fb; delete bp;
                DrawNodeIcon(g, legend[i], (float)lx, (float)cy, 10.0f, NodeInk(legend[i]), lf);
                g->DrawString(Tr(NodeKey(legend[i])), f, inkBrush, (float)(lx + 24), (float)(cy - 9));
            }
            delete f; delete inkBrush;
        }

int Form1::RestHealAmount() { return (MaxHp * RestHealPercent + 50) / 100; }

int Form1::DeckSize() {
            int total = 0;
            for (int t = 0; t < 3; ++t) total += runDeckCounts[t];
            return total;
        }

void Form1::ResetRunDeck() {
            if (runDeckCounts == nullptr) runDeckCounts = gcnew array<int>(3);
            runDeckCounts[static_cast<int>(CardType::Rock)] = 3;
            runDeckCounts[static_cast<int>(CardType::Paper)] = 4;
            runDeckCounts[static_cast<int>(CardType::Scissors)] = 3;
        }

void Form1::ResetInventory() {
            Array::Clear(playerItemCounts, 0, playerItemCounts->Length);
            playerItemCounts[ItemIdx(ItemType::Dagger)] = 1;   // Cursed Dagger
            playerItemCounts[ItemIdx(ItemType::Shield)] = 1;   // Shield
            playerItemCounts[ItemIdx(ItemType::Potion)] = 1;   // Health Potion
        }

void Form1::StartRun() {
            MaxHp = CardDuel::GameConfig::MaxHp;
            if (eventScreen != nullptr) eventScreen->ResetHistory();
            runHp = MaxHp;
            ResetInventory();
            ResetRunDeck();
            currentNode = nullptr;
            hoverNode = nullptr;
            bossVictoryAwaitingAdvance = false;
            victoryAnimationActive = false;
            victoryRevealedPanels = 0;
            if (victoryPanel != nullptr) victoryPanel->Visible = false;
            gameMap = CardDuel::GameMap::Generate(rng);
            mapStatusLabel->Text = L"";
            currentEnemy = nullptr;
            introPendingMap = true;
            ShowMapScreen();
            ShowInitialCompositionScreen();   // 開局只顯示這一次
        }

void Form1::ShowMapScreen() {
            resultPanel->Visible = false;
            itemBoxPanel->Visible = false;
            initialCompositionPanel->Visible = false;
            rewardPanel->Visible = false;
            RefreshMap();
            restPanel->Visible = false;
            restRemovePanel->Visible = false;
            mapPanel->Visible = true;
            eventScreen->Visible = false;
            remainsPanel->Visible = false;
            mapPanel->BringToFront();
            settingsPanel->BringToFront();
            ScrollMapToCurrent();
        }

void Form1::StartBattle(CardDuel::MapNode^ node) {
            if (node->Type == CardDuel::MapNodeType::Boss)
                difficulty = 2;
            else if (node->Type == CardDuel::MapNodeType::Elite)
                difficulty = Math::Min(2, runDifficulty + 1);
            else
                difficulty = Math::Min(2, runDifficulty + (node->Floor >= 5 ? 1 : 0));
            if (node->Type == CardDuel::MapNodeType::Boss)
                currentEnemy = CardDuel::EnemyDatabase::GetBoss();
            else if (node->Type == CardDuel::MapNodeType::Elite)
                currentEnemy = CardDuel::EnemyDatabase::GetRandomElite(rng);
            else
                currentEnemy = CardDuel::EnemyDatabase::GetRandomNormal(rng);
            enemyAbilityLogic->BeginBattle(currentEnemy);
            enemySpriteIndex = currentEnemy->SpriteIndex;
            if (cpuEnemyDisplay != nullptr) {
                Bitmap^ img = GetEnemyImage(currentEnemy);
                if (img != nullptr) cpuEnemyDisplay->Image = img;
            }
            StartNewGame();
            ResetBoardDisplay();
        }

void Form1::InitializeGame() {
            MaxHp = CardDuel::GameConfig::MaxHp;
            runHp = MaxHp;
            runDifficulty = 0;
            playerHand = gcnew List<CardType>();
            cpuHand = gcnew List<CardType>();
            discardPile = gcnew List<CardType>();
            playerItemCounts = gcnew array<int>(CardDuel::ItemDatabase::Count);
            playerHistory = gcnew array<int>(3);
            usedDeckCounts = gcnew array<int>(3);
            playerInitialCounts = gcnew array<int>(3);
            cpuInitialCounts = gcnew array<int>(3);
            deckTotals = gcnew array<int>(3);
            usedCardHistory = gcnew List<array<int>^>();
            roundNote = L"";
            enemyAbilityLogic = gcnew CardDuel::EnemyAbilityLogic();
            runDeckCounts = gcnew array<int>(3);
            ResetRunDeck();
            ResetInventory();
            StartNewGame();
        }

void Form1::StartNewGame() {
            playerHp = runHp;
            cpuMaxHp = (currentEnemy != nullptr) ? currentEnemy->MaxHp : MaxHp;
            cpuHp = cpuMaxHp;
            roundNumber = 1;
            selectedCardIndex = -1;
            playerShield = cpuShield = 0;
            playerBonusDamage = cpuBonusDamage = 0;
            gameOver = false;
            bossVictoryAwaitingAdvance = false;
            victoryAnimationActive = false;
            victoryRevealedPanels = 0;
            if (victoryPanel != nullptr) victoryPanel->Visible = false;
            if (resultPanel != nullptr) resultPanel->Visible = false;
            if (itemBoxPanel != nullptr) itemBoxPanel->Visible = false;
            roundAwaitingContinue = false;
            playerUsedItemThisRound = false;
            crystalBallActive = false;
            roundNote = L"";
            Array::Clear(playerHistory, 0, playerHistory->Length);
            Array::Clear(usedDeckCounts, 0, usedDeckCounts->Length);
            Array::Clear(playerInitialCounts, 0, playerInitialCounts->Length);
            Array::Clear(cpuInitialCounts, 0, cpuInitialCounts->Length);
            usedCardHistory->Clear();
            playerHand->Clear();
            cpuHand->Clear();
            discardPile->Clear();

            // Shared deck for this run (may have been trimmed at campfires).
            List<CardType>^ deck = gcnew List<CardType>();
            for (int t = 0; t < 3; ++t)
                for (int i = 0; i < runDeckCounts[t]; ++i)
                    deck->Add(static_cast<CardType>(t));
            Shuffle(deck);
            // 奇數張時隨機決定誰多一張（和 RedealIfNeeded 一致）
            int playerCount = deck->Count / 2 + ((deck->Count % 2 == 1 && rng->Next(2) == 0) ? 1 : 0);
            for (int i = 0; i < deck->Count; ++i)
                (i < playerCount ? playerHand : cpuHand)->Add(deck[i]);

            for each (CardType card in playerHand)
                ++playerInitialCounts[static_cast<int>(card)];
            for each (CardType card in cpuHand)
                ++cpuInitialCounts[static_cast<int>(card)];
            for (int i = 0; i < 3; ++i)
                deckTotals[i] = playerInitialCounts[i] + cpuInitialCounts[i];
        }

void Form1::Shuffle(List<CardType>^ cards) {
            for (int i = cards->Count - 1; i > 0; --i) {
                int j = rng->Next(i + 1);
                CardType temp = cards[i];
                cards[i] = cards[j];
                cards[j] = temp;
            }
        }

int Form1::CompareCards(CardType a, CardType b) { return CardDuel::CardRules::Compare(a, b); }

void Form1::BuildEventScreen() {
            eventCtx = gcnew CardDuel::EventContext();
            eventCtx->Items = playerItemCounts;   // shared arrays
            eventCtx->Deck = runDeckCounts;
            eventScreen = gcnew CardDuel::EventScreen(this->ClientSize.Width, this->ClientSize.Height, rng, eventCtx);
            eventScreen->StateChanged += gcnew EventHandler(this, &Form1::OnEventStateChanged);
            eventScreen->Finished += gcnew EventHandler(this, &Form1::OnEventFinished);
            this->Controls->Add(eventScreen);
        }

void Form1::SyncFromEvent() {
            runHp = eventCtx->Hp;
            MaxHp = eventCtx->MaxHp;
        }

void Form1::ShowEventScreen() {
            eventCtx->Hp = runHp;
            eventCtx->MaxHp = MaxHp;
            eventCtx->Items = playerItemCounts;
            eventCtx->Deck = runDeckCounts;
            eventScreen->Begin();
            settingsPanel->BringToFront();
        }

void Form1::OnEventStateChanged(Object^ sender, EventArgs^ e) {
            SyncFromEvent();
            RefreshMap();         // refresh the HP label
        }

void Form1::OnEventFinished(Object^ sender, EventArgs^ e) {
            SyncFromEvent();
            eventScreen->Visible = false;
            RefreshMap();
        }

void Form1::BuildRemainsScreen() {
            remainsPanel = MakeModal(560, 360);

            Label^ title = MakeLabel(L"", 30, 24, 500, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"remains.title");
            title->TextAlign = ContentAlignment::MiddleCenter;

            Label^ hint = MakeLabel(L"", 30, 76, 500, 26, 11, muted, true);
            RegisterLocalizedKey(hint, L"remains.desc");
            hint->TextAlign = ContentAlignment::MiddleCenter;

            remainsIconA = MakeLabel(L"", 150, 120, 80, 80, 10, Color::White, false);
            remainsIconA->ImageAlign = ContentAlignment::MiddleCenter;
            remainsIconB = MakeLabel(L"", 330, 120, 80, 80, 10, Color::White, false);
            remainsIconB->ImageAlign = ContentAlignment::MiddleCenter;

            remainsNameA = MakeLabel(L"", 100, 206, 180, 48, 11, gold, true);
            remainsNameA->TextAlign = ContentAlignment::TopCenter;
            remainsNameB = MakeLabel(L"", 280, 206, 180, 48, 11, gold, true);
            remainsNameB->TextAlign = ContentAlignment::TopCenter;

            Button^ ok = MakeButton(L"", 185, 284, 190, 46, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(ok, L"ui.continue");
            ok->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            ok->Click += gcnew EventHandler(this, &Form1::OnRemainsContinue);

            remainsPanel->Controls->Add(title);
            remainsPanel->Controls->Add(hint);
            remainsPanel->Controls->Add(remainsIconA);
            remainsPanel->Controls->Add(remainsIconB);
            remainsPanel->Controls->Add(remainsNameA);
            remainsPanel->Controls->Add(remainsNameB);
            remainsPanel->Controls->Add(ok);
            remainsPanel->Visible = false;
            this->Controls->Add(remainsPanel);
        }

void Form1::RefreshRemainsText() {
            remainsNameA->Text = ItemName(remainsItemA);
            remainsNameB->Text = ItemName(remainsItemB);
        }

void Form1::ShowRemainsScreen() {
            remainsItemA = rng->Next(CardDuel::ItemDatabase::Count);
            remainsItemB = rng->Next(CardDuel::ItemDatabase::Count);   // may be the same item as A
            ++playerItemCounts[remainsItemA];
            ++playerItemCounts[remainsItemB];

            Image^ oldA = remainsIconA->Image;
            Image^ oldB = remainsIconB->Image;
            remainsIconA->Image = LoadScaledAsset(ItemIconPath(remainsItemA), 80, 80);
            remainsIconB->Image = LoadScaledAsset(ItemIconPath(remainsItemB), 80, 80);
            if (oldA != nullptr) delete oldA;
            if (oldB != nullptr) delete oldB;

            RefreshRemainsText();
            remainsPanel->Visible = true;
            remainsPanel->BringToFront();
            settingsPanel->BringToFront();
        }

void Form1::OnRemainsContinue(Object^ sender, EventArgs^ e) {
            remainsPanel->Visible = false;
            RefreshMap();
        }

String^ Form1::AssetPath(String^ relativePath) {
            return System::IO::Path::Combine(Application::StartupPath, relativePath);
        }

Bitmap^ Form1::LoadAsset(String^ relativePath) {
            String^ path = AssetPath(relativePath);
            if (!System::IO::File::Exists(path))
                return nullptr;
            Image^ source = nullptr;
            Bitmap^ copy = nullptr;
            try {
                source = Image::FromFile(path);
                copy = gcnew Bitmap(source);
            }
            catch (Exception^) {
                if (source != nullptr) delete source;
                return nullptr;
            }
            if (source != nullptr) delete source;
            return copy;
        }

Bitmap^ Form1::LoadScaledAsset(String^ relativePath, int width, int height) {
            Bitmap^ source = LoadAsset(relativePath);
            if (source == nullptr) return nullptr;
            Bitmap^ scaled = gcnew Bitmap(width, height);
            Graphics^ g = Graphics::FromImage(scaled);
            g->Clear(Color::Transparent);
            g->InterpolationMode = Drawing2D::InterpolationMode::NearestNeighbor;
            g->PixelOffsetMode = Drawing2D::PixelOffsetMode::Half;
            g->DrawImage(source, Rectangle(0, 0, width, height));
            delete g;
            delete source;
            return scaled;
        }

void Form1::LoadCardImages() {
            cardImages = gcnew array<Bitmap^>(3);
            cardImages[0] = LoadScaledAsset(L"Assets\\Cards\\card_rock.png", 75, 105);
            cardImages[1] = LoadScaledAsset(L"Assets\\Cards\\card_paper.png", 75, 105);
            cardImages[2] = LoadScaledAsset(L"Assets\\Cards\\card_scissors.png", 75, 105);
            // Larger copies for the hand, so cards read well at the bottom of the screen.
            handCardImages = gcnew array<Bitmap^>(3);
            handCardImages[0] = LoadScaledAsset(L"Assets\\Cards\\card_rock.png", 96, 134);
            handCardImages[1] = LoadScaledAsset(L"Assets\\Cards\\card_paper.png", 96, 134);
            handCardImages[2] = LoadScaledAsset(L"Assets\\Cards\\card_scissors.png", 96, 134);
            cardBackImage = LoadScaledAsset(L"Assets\\Cards\\card_back.png", 75, 105);
            fanBackImage = LoadScaledAsset(L"Assets\\Cards\\card_back.png", 56, 82);
            usedCardImages = gcnew array<Bitmap^>(3);
            usedCardImages[0] = LoadScaledAsset(L"Assets\\Cards\\card_rock.png", 60, 84);
            usedCardImages[1] = LoadScaledAsset(L"Assets\\Cards\\card_paper.png", 60, 84);
            usedCardImages[2] = LoadScaledAsset(L"Assets\\Cards\\card_scissors.png", 60, 84);
        }

void Form1::LoadEnemyImages() {
            enemyImages = gcnew array<Bitmap^>(4);
            Bitmap^ sheet = LoadAsset(L"Assets\\Enemies\\enemy_idle_sheet.png");
            if (sheet == nullptr) return;

            // 2x2 sprite sheet: green slime, blue slime, red imp, purple imp. Drawn large.
            for (int i = 0; i < enemyImages->Length; ++i) {
                Bitmap^ sprite = gcnew Bitmap(176, 176);
                Graphics^ g = Graphics::FromImage(sprite);
                g->InterpolationMode = Drawing2D::InterpolationMode::NearestNeighbor;
                g->PixelOffsetMode = Drawing2D::PixelOffsetMode::Half;
                Rectangle sourceRect((i % 2) * 64, (i / 2) * 64, 64, 64);
                g->DrawImage(sheet, Rectangle(0, 0, 176, 176), sourceRect, GraphicsUnit::Pixel);
                delete g;
                enemyImages[i] = sprite;
            }
            delete sheet;
        }

Bitmap^ Form1::LoadEnemyFileImage(String^ fileName) {
            Bitmap^ source = LoadAsset(L"Assets\\Enemies\\" + fileName);
            if (source == nullptr) return nullptr;
            const int box = 176;
            float scale = Math::Min((float)box / source->Width, (float)box / source->Height);
            int w = Math::Max(1, (int)(source->Width * scale));
            int h = Math::Max(1, (int)(source->Height * scale));
            Bitmap^ fitted = gcnew Bitmap(box, box);
            Graphics^ g = Graphics::FromImage(fitted);
            g->Clear(Color::Transparent);
            g->InterpolationMode = Drawing2D::InterpolationMode::NearestNeighbor;
            g->PixelOffsetMode = Drawing2D::PixelOffsetMode::Half;
            g->DrawImage(source, Rectangle((box - w) / 2, box - h, w, h)); // bottom-aligned
            delete g;
            delete source;
            return fitted;
        }

Bitmap^ Form1::GetEnemyImage(CardDuel::EnemyData^ enemy) {
            if (enemy->ImageFile == nullptr)
                return (enemyImages != nullptr && enemy->SpriteIndex >= 0) ? enemyImages[enemy->SpriteIndex] : nullptr;
            Bitmap^ img;
            if (!enemyFileImages->TryGetValue(enemy->ImageFile, img)) {
                img = LoadEnemyFileImage(enemy->ImageFile);
                enemyFileImages[enemy->ImageFile] = img;
            }
            return img;
        }

void Form1::ShowCardBackImage(Label^ display) {
            display->Image = cardBackImage;
            display->Text = cardBackImage == nullptr ? L"?" : L"";
            display->ImageAlign = ContentAlignment::MiddleCenter;
            display->BackColor = Color::Transparent;
            display->Visible = true;
        }

void Form1::ShowCardImage(Label^ display, CardType card) {
            Bitmap^ img = cardImages[static_cast<int>(card)];
            display->Image = img;
            display->Text = img == nullptr ? CardName(card) : L"";
            display->ImageAlign = ContentAlignment::MiddleCenter;
            display->BackColor = Color::Transparent;
            display->Visible = true;
        }

void Form1::ClearCardImage(Label^ display) {
            display->Image = nullptr;
            display->Text = L"";
            display->BackColor = Color::Transparent;
            display->Visible = false;
        }

int Form1::CpuFanCount() {
            int n = (cpuHand == nullptr) ? 0 : cpuHand->Count;
            bool cpuCardPending = !gameOver && !roundAwaitingContinue &&
                selectedCardIndex >= 0 && selectedCardIndex < playerHand->Count;
            if (cpuCardPending && n > 0) --n;
            return n;
        }

void Form1::DrawCpuHandFan(Object^ sender, PaintEventArgs^ e) {
            int count = CpuFanCount();
            if (count == 0 || fanBackImage == nullptr) return;
            Graphics^ g = e->Graphics;
            g->InterpolationMode = Drawing2D::InterpolationMode::NearestNeighbor;
            g->PixelOffsetMode = Drawing2D::PixelOffsetMode::Half;
            int cardW = 56, cardH = 82;
            float maxAngle = Math::Min(30.0f, 10.0f * Math::Max(0, count - 1));
            for (int i = 0; i < count; ++i) {
                float angle = count == 1
                    ? 0.0f
                    : -maxAngle + (2.0f * maxAngle * i / (count - 1));
                float offset = (i - (count - 1) / 2.0f) * 50.0f;
                float y = 56.0f + Math::Abs(angle) * 0.2f;
                Drawing2D::GraphicsState^ state = g->Save();
                float x = cpuHandFanPanel->Width / 2.0f + offset;
                g->TranslateTransform(x, y);
                g->RotateTransform(angle);
                g->DrawImage(fanBackImage, Rectangle(-cardW / 2, -cardH / 2, cardW, cardH));
                g->Restore(state);
            }
        }

void Form1::FillDifficultyItems(ComboBox^ box) {
            if (box == nullptr) return;
            int selected = box->SelectedIndex;
            box->Items->Clear();
            box->Items->Add(Tr(L"ui.easy"));
            box->Items->Add(Tr(L"ui.normal"));
            box->Items->Add(Tr(L"ui.hard"));
            box->SelectedIndex = selected >= 0 ? selected : difficulty;
        }

void Form1::ApplyLanguage() {
            for each (KeyValuePair<Control^, String^> entry in localizedKeys)
                entry.Key->Text = Tr(entry.Value);

            this->Text = Tr(L"ui.title");
            FillDifficultyItems(settingsDifficultyBox);
            FillDifficultyItems(startDifficultyBox);

            if (itemToolTip != nullptr) {
                if (itemBoxButton != nullptr) itemToolTip->SetToolTip(itemBoxButton, Tr(L"ui.item.box"));
                if (mapBagButton != nullptr) itemToolTip->SetToolTip(mapBagButton, Tr(L"ui.item.box"));
            }
            if (itemButtons != nullptr && itemToolTip != nullptr)
                for (int i = 0; i < itemButtons->Length; ++i)
                    itemToolTip->SetToolTip(itemButtons[i], ItemName(i) + L"\r\n" + ItemDesc(i));
            if (!roundAwaitingContinue && !gameOver && resultLabel != nullptr && selectedCardIndex < 0)
                resultLabel->Text = L"";
            if (rewardPanel != nullptr && rewardPanel->Visible) RefreshRewardText();
            if (eventScreen != nullptr && eventScreen->Visible) eventScreen->RefreshText();
            if (remainsPanel != nullptr && remainsPanel->Visible) RefreshRemainsText();
            if (mapPanel != nullptr && gameMap != nullptr) RefreshMap();
            if (deckButton != nullptr) itemToolTip->SetToolTip(deckButton, Tr(L"ui.deck"));
            if (mapDeckButton != nullptr) itemToolTip->SetToolTip(mapDeckButton, Tr(L"ui.deck"));
            UpdateInterface();
        }

void Form1::OnLanguageChanged(Object^ sender, EventArgs^ e) {
            if (settingsLanguageBox == nullptr || settingsLanguageBox->SelectedIndex < 0) return;
            CardDuel::Strings::SetLanguage(
                settingsLanguageBox->SelectedIndex == 1 ? CardDuel::Language::ZhTW : CardDuel::Language::En);
            ApplyLanguage();
        }

CardDuel::StsPanel^ Form1::MakeModal(int w, int h) {
            CardDuel::StsPanel^ p = gcnew CardDuel::StsPanel();
            p->Size = Drawing::Size(w, h);
            p->Location = Point((this->ClientSize.Width - w) / 2, (this->ClientSize.Height - h) / 2);
            p->Fill = Color::FromArgb(250, 33, 22, 28);
            p->Radius = 12.0f;
            return p;
        }

void Form1::BuildRewardScreen() {
            rewardPanel = MakeModal(520, 380);

            Label^ title = MakeLabel(L"", 30, 24, 460, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"reward.title");
            title->TextAlign = ContentAlignment::MiddleCenter;

            Label^ hint = MakeLabel(L"", 30, 76, 460, 26, 11, muted, true);
            RegisterLocalizedKey(hint, L"reward.found");
            hint->TextAlign = ContentAlignment::MiddleCenter;

            rewardIconLabel = MakeLabel(L"", 220, 114, 80, 80, 10, Color::White, false);
            rewardIconLabel->ImageAlign = ContentAlignment::MiddleCenter;

            rewardNameLabel = MakeLabel(L"", 30, 204, 460, 30, 14, gold, true);
            rewardNameLabel->TextAlign = ContentAlignment::MiddleCenter;

            rewardDescLabel = MakeLabel(L"", 40, 238, 440, 52, 11, Color::White, false);
            rewardDescLabel->TextAlign = ContentAlignment::MiddleCenter;

            Button^ take = MakeButton(L"", 270, 308, 190, 46, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(take, L"reward.take");
            take->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            take->Click += gcnew EventHandler(this, &Form1::OnRewardTake);

            Button^ skip = MakeButton(L"", 60, 308, 190, 46, panel2, Color::White);
            RegisterLocalizedKey(skip, L"reward.skip");
            skip->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            skip->Click += gcnew EventHandler(this, &Form1::OnRewardSkip);

            rewardPanel->Controls->Add(title);
            rewardPanel->Controls->Add(hint);
            rewardPanel->Controls->Add(rewardIconLabel);
            rewardPanel->Controls->Add(rewardNameLabel);
            rewardPanel->Controls->Add(rewardDescLabel);
            rewardPanel->Controls->Add(take);
            rewardPanel->Controls->Add(skip);
            rewardPanel->Visible = false;
            this->Controls->Add(rewardPanel);
        }

void Form1::BuildRestScreen() {
            // ---- Choice panel ----
            restPanel = MakeModal(560, 320);
            Label^ title = MakeLabel(L"", 30, 24, 500, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"rest.title");
            title->TextAlign = ContentAlignment::MiddleCenter;
            Label^ hint = MakeLabel(L"", 30, 72, 500, 26, 11, muted, true);
            RegisterLocalizedKey(hint, L"rest.hint");
            hint->TextAlign = ContentAlignment::MiddleCenter;

            restHealButton = MakeButton(L"", 40, 120, 225, 120, panel2, Color::White);
            restHealButton->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            restHealButton->Click += gcnew EventHandler(this, &Form1::OnRestHeal);

            restRemoveButton = MakeButton(L"", 295, 120, 225, 120, panel2, Color::White);
            restRemoveButton->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            restRemoveButton->Click += gcnew EventHandler(this, &Form1::OnRestRemoveOpen);

            restPanel->Controls->Add(title);
            restPanel->Controls->Add(hint);
            restPanel->Controls->Add(restHealButton);
            restPanel->Controls->Add(restRemoveButton);
            restPanel->Visible = false;
            this->Controls->Add(restPanel);

            // ---- Pick-a-card-to-remove panel ----
            restRemovePanel = MakeModal(560, 390);
            Label^ rtitle = MakeLabel(L"", 30, 20, 500, 40, 20, gold, true);
            RegisterLocalizedKey(rtitle, L"rest.remove.title");
            rtitle->TextAlign = ContentAlignment::MiddleCenter;
            restRemovePanel->Controls->Add(rtitle);

            restDeckLabel = MakeLabel(L"", 30, 60, 500, 24, 11, muted, true);
            restDeckLabel->TextAlign = ContentAlignment::MiddleCenter;
            restRemovePanel->Controls->Add(restDeckLabel);

            restCardButtons = gcnew array<CardDuel::StsButton^>(3);
            restCountLabels = gcnew array<Label^>(3);
            for (int i = 0; i < 3; ++i) {
                int x = 60 + i * 165;
                restCardButtons[i] = MakeButton(L"", x, 92, 110, 150, panel2, Color::White);
                restCardButtons[i]->Bare = true;
                restCardButtons[i]->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
                restCardButtons[i]->Image = handCardImages[i];
                restCardButtons[i]->Tag = i;
                restCardButtons[i]->Click += gcnew EventHandler(this, &Form1::OnRestCardPick);
                restRemovePanel->Controls->Add(restCardButtons[i]);

                restCountLabels[i] = MakeLabel(L"", x, 248, 110, 26, 12, Color::White, true);
                restCountLabels[i]->TextAlign = ContentAlignment::MiddleCenter;
                restRemovePanel->Controls->Add(restCountLabels[i]);
            }

            Button^ back = MakeButton(L"", 180, 300, 200, 44, panel2, Color::White);
            RegisterLocalizedKey(back, L"ui.back");
            back->Click += gcnew EventHandler(this, &Form1::OnRestRemoveBack);
            restRemovePanel->Controls->Add(back);
            restRemovePanel->Visible = false;
            this->Controls->Add(restRemovePanel);
        }

void Form1::RefreshRestPanel() {
            if (restPanel == nullptr) return;
            restHealButton->Text = Tr(L"rest.heal") + L"\r\n" +
                String::Format(Tr(L"rest.heal.desc"), RestHealPercent, RestHealAmount());

            bool canRemove = DeckSize() > MinDeckSize;
            restRemoveButton->Enabled = canRemove;
            restRemoveButton->Text = Tr(L"rest.remove") + L"\r\n" +
                (canRemove ? String::Format(Tr(L"rest.remove.desc"), DeckSize())
                    : String::Format(Tr(L"rest.remove.min"), MinDeckSize));
            restHealButton->Invalidate();
            restRemoveButton->Invalidate();

            restDeckLabel->Text = String::Format(Tr(L"rest.deck.size"), DeckSize());
            for (int i = 0; i < 3; ++i) {
                restCardButtons[i]->Text = restCardButtons[i]->Image == nullptr
                    ? CardCountName(i) : L"";
                restCardButtons[i]->Enabled = canRemove && runDeckCounts[i] > 0;
                restCardButtons[i]->Invalidate();
                restCountLabels[i]->Text = String::Format(L"x{0}", runDeckCounts[i]);
            }
        }

String^ Form1::CardCountName(int type) { return CardName(static_cast<CardType>(type)); }

void Form1::ShowRestChoice() {
            RefreshRestPanel();
            restRemovePanel->Visible = false;
            restPanel->Visible = true;
            restPanel->BringToFront();
            settingsPanel->BringToFront();
        }

void Form1::OnRestHeal(Object^ sender, EventArgs^ e) {
            int before = runHp;
            runHp = Math::Min(MaxHp, runHp + RestHealAmount());
            mapStatusLabel->Text = String::Format(Tr(L"map.rest.healed"), runHp - before);
            restPanel->Visible = false;
            RefreshMap();
        }

void Form1::OnRestRemoveOpen(Object^ sender, EventArgs^ e) {
            restPanel->Visible = false;
            RefreshRestPanel();
            restRemovePanel->Visible = true;
            restRemovePanel->BringToFront();
            settingsPanel->BringToFront();
        }

void Form1::OnRestRemoveBack(Object^ sender, EventArgs^ e) {
            ShowRestChoice();
        }

void Form1::OnRestCardPick(Object^ sender, EventArgs^ e) {
            Button^ button = safe_cast<Button^>(sender);
            int t = safe_cast<int>(button->Tag);
            if (runDeckCounts[t] <= 0 || DeckSize() <= MinDeckSize) return;
            --runDeckCounts[t];
            mapStatusLabel->Text = String::Format(Tr(L"rest.removed"),
                CardName(static_cast<CardType>(t)), DeckSize());
            restRemovePanel->Visible = false;
            RefreshMap();
        }

void Form1::RefreshRewardText() {
            rewardNameLabel->Text = ItemName(rewardItem);
            rewardDescLabel->Text = ItemDesc(rewardItem);
        }

void Form1::ShowRewardScreen() {
            rewardItem = rng->Next(CardDuel::ItemDatabase::Count);
            Image^ old = rewardIconLabel->Image;
            rewardIconLabel->Image = LoadScaledAsset(ItemIconPath(rewardItem), 80, 80);
            if (old != nullptr) delete old;
            RefreshRewardText();
            if (restPanel != nullptr) RefreshRestPanel();
            rewardPanel->Visible = true;
            rewardPanel->BringToFront();
            settingsPanel->BringToFront();
        }

void Form1::OnRewardTake(Object^ sender, EventArgs^ e) {
            ++playerItemCounts[rewardItem];
            rewardPanel->Visible = false;
            ShowMapScreen();
        }

void Form1::OnRewardSkip(Object^ sender, EventArgs^ e) {
            rewardPanel->Visible = false;
            ShowMapScreen();
        }

void Form1::BuildInterface() {
            this->SuspendLayout();
            this->Text = Tr(L"ui.title");
            this->StartPosition = FormStartPosition::CenterScreen;
            this->ClientSize = Drawing::Size(1120, 735);
            this->MinimumSize = this->Size;
            this->BackColor = bg;
            this->ForeColor = Color::White;
            this->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Regular);
            int formW = this->ClientSize.Width;

            itemToolTip = gcnew ToolTip();
            itemToolTip->InitialDelay = 350;
            itemToolTip->ReshowDelay = 100;
            itemToolTip->AutoPopDelay = 12000;

            // ===== TOP BAR =====
            topBar = gcnew BufferedPanel();
            topBar->Location = Point(0, 0);
            topBar->Size = Drawing::Size(formW, 60);
            topBar->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
            topBar->Paint += gcnew PaintEventHandler(this, &Form1::DrawTopBar);
            this->Controls->Add(topBar);

            Label^ battleAvatar = MakeLabel(L"", 12, 6, 48, 48, 10, Color::White, false);
            battleAvatar->BackColor = Color::FromArgb(43, 32, 52);
            battleAvatar->BorderStyle = BorderStyle::FixedSingle;
            battleAvatar->Image = wizardAvatarImage;
            battleAvatar->ImageAlign = ContentAlignment::MiddleCenter;
            topBar->Controls->Add(battleAvatar);

            battleInfoLabel = MakeLabel(L"", 80, 14, 720, 32, 12, gold, true);
            battleInfoLabel->TextAlign = ContentAlignment::MiddleCenter;
            topBar->Controls->Add(battleInfoLabel);

            CardDuel::StsButton^ deckBtn = MakeButton(L"", formW - 262, 8, 64, 44, gold, Color::FromArgb(28, 28, 32));
            deckBtn->Image = deckIconImage;
            deckBtn->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            deckBtn->Click += gcnew EventHandler(this, &Form1::OnDeckClick);
            deckButton = deckBtn;
            itemToolTip->SetToolTip(deckButton, Tr(L"ui.deck"));
            topBar->Controls->Add(deckButton);


            CardDuel::StsButton^ settingsBtn = MakeButton(L"", formW - 110, 12, 100, 36, panel2, Color::White);
            RegisterLocalizedKey(settingsBtn, L"ui.settings");
            settingsBtn->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            settingsBtn->Click += gcnew EventHandler(this, &Form1::OnSettingsClick);
            settingsButton = settingsBtn;
            topBar->Controls->Add(settingsButton);

            CardDuel::StsButton^ bagBtn = MakeButton(L"", formW - 190, 8, 64, 44, gold, Color::FromArgb(28, 28, 32));
            bagBtn->Image = inventoryBagImage;
            bagBtn->BagFallback = true;
            bagBtn->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            bagBtn->Click += gcnew EventHandler(this, &Form1::OnItemBoxClick);
            itemBoxButton = bagBtn;
            itemToolTip->SetToolTip(itemBoxButton, Tr(L"ui.item.box"));
            topBar->Controls->Add(itemBoxButton);

            // ===== STAGE (arena) =====
            // Everything on the stage is a child of the arena so transparent labels show the table art.
            arenaPanel = gcnew BufferedPanel();
            arenaPanel->Location = Point(0, 60);
            arenaPanel->Size = Drawing::Size(formW, 476);
            arenaPanel->BackColor = bg;
            arenaPanel->BackgroundImage = battleTableImage;
            arenaPanel->BackgroundImageLayout = ImageLayout::Stretch;
            arenaPanel->Paint += gcnew PaintEventHandler(this, &Form1::DrawArena);
            this->Controls->Add(arenaPanel);

            roundLabel = MakeLabel(L"", 460, 8, 200, 28, 13, gold, true);
            roundLabel->TextAlign = ContentAlignment::MiddleCenter;

            // Opponent: hand fan on top, sprite, name and HP bar below.
            cpuHandFanPanel = gcnew Panel();
            cpuHandFanPanel->Location = Point(775, 4);
            cpuHandFanPanel->Size = Drawing::Size(330, 120);
            cpuHandFanPanel->BackColor = Color::Transparent;
            cpuHandFanPanel->Paint += gcnew PaintEventHandler(this, &Form1::DrawCpuHandFan);

            cpuEnemyDisplay = MakeLabel(L"", 816, 200, 200, 200, 9, Color::White, false);
            cpuEnemyDisplay->ImageAlign = ContentAlignment::MiddleCenter;
            cpuEnemyDisplay->TextAlign = ContentAlignment::MiddleCenter;
            if (enemyImages != nullptr && enemyImages[0] != nullptr)
                cpuEnemyDisplay->Image = enemyImages[0];

            cpuHpLabel = MakeLabel(L"", 806, 356, 220, 22, 11, Color::FromArgb(241, 115, 126), true);
            cpuHpLabel->TextAlign = ContentAlignment::MiddleCenter;

            cpuHpBar = gcnew BufferedPanel();
            cpuHpBar->Location = Point(806, 382);
            cpuHpBar->Size = Drawing::Size(220, 22);
            cpuHpBar->BackColor = Color::Transparent;
            cpuHpBar->Paint += gcnew PaintEventHandler(this, &Form1::DrawHpBar);

            // Player on the left.
            playerAvatarDisplay = MakeLabel(L"", 80, 138, 200, 200, 9, Color::White, false);
            playerAvatarDisplay->ImageAlign = ContentAlignment::MiddleCenter;
            playerAvatarDisplay->Image = wizardBigImage;

            playerHpLabel = MakeLabel(L"", 80, 356, 200, 22, 11, Color::FromArgb(128, 218, 160), true);
            playerHpLabel->TextAlign = ContentAlignment::MiddleCenter;

            playerHpBar = gcnew BufferedPanel();
            playerHpBar->Location = Point(80, 382);
            playerHpBar->Size = Drawing::Size(200, 22);
            playerHpBar->BackColor = Color::Transparent;
            playerHpBar->Paint += gcnew PaintEventHandler(this, &Form1::DrawHpBar);

            // Centre: result text and the two played cards.
            resultLabel = MakeLabel(L"", 300, 40, 460, 32, 12, gold, true);
            resultLabel->TextAlign = ContentAlignment::MiddleCenter;

            statusLabel = MakeLabel(L"", 300, 74, 460, 54, 9.5f, muted, true);
            statusLabel->TextAlign = ContentAlignment::TopCenter;

            playerCardDisplay = MakeLabel(L"", 410, 200, 75, 105, 12, Color::White, true);
            playerCardDisplay->TextAlign = ContentAlignment::MiddleCenter;
            playerCardDisplay->Visible = false;


            cpuCardDisplay = MakeLabel(L"", 635, 200, 75, 105, 12, Color::White, true);
            cpuCardDisplay->TextAlign = ContentAlignment::MiddleCenter;
            cpuCardDisplay->Visible = false;

            arenaPanel->Controls->Add(roundLabel);
            arenaPanel->Controls->Add(cpuHandFanPanel);
            arenaPanel->Controls->Add(cpuHpLabel);
            arenaPanel->Controls->Add(cpuHpBar);
            arenaPanel->Controls->Add(cpuEnemyDisplay);
            arenaPanel->Controls->Add(playerHpLabel);
            arenaPanel->Controls->Add(playerHpBar);
            arenaPanel->Controls->Add(playerAvatarDisplay);
            arenaPanel->Controls->Add(resultLabel);
            arenaPanel->Controls->Add(statusLabel);
            arenaPanel->Controls->Add(playerCardDisplay);
            arenaPanel->Controls->Add(cpuCardDisplay);

            // ===== HAND (bottom centre) =====
            Label^ handTitle = MakeLabel(L"", 262, 538, 580, 18, 9, muted, true);
            RegisterLocalizedKey(handTitle, L"ui.hand.select");
            handTitle->TextAlign = ContentAlignment::MiddleCenter;
            this->Controls->Add(handTitle);

            handButtons = gcnew array<CardDuel::StsButton^>(5);
            for (int i = 0; i < 5; ++i) {
                handButtons[i] = MakeButton(L"", 262 + i * 116, 558, 110, 150, panel2, Color::White);
                handButtons[i]->Bare = true;
                handButtons[i]->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
                handButtons[i]->TextAlign = ContentAlignment::MiddleCenter;
                handButtons[i]->Tag = i;
                handButtons[i]->Click += gcnew EventHandler(this, &Form1::OnHandCardClick);
                this->Controls->Add(handButtons[i]);
            }

            // ===== PLAY / CONTINUE (bottom right, like End Turn) =====
            playCardButton = MakeButton(L"", 884, 604, 220, 70, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(playCardButton, L"ui.playcard");
            playCardButton->Font = gcnew Drawing::Font(L"Segoe UI", 14, FontStyle::Bold);
            playCardButton->Enabled = false;
            playCardButton->Click += gcnew EventHandler(this, &Form1::OnPlayCardClick);
            this->Controls->Add(playCardButton);

            // ===== USED CARDS (bottom left) =====
            CardDuel::StsPanel^ logPanel = gcnew CardDuel::StsPanel();
            logPanel->Location = Point(16, 546);
            logPanel->Size = Drawing::Size(222, 178);
            logPanel->Fill = Color::FromArgb(245, 33, 22, 28);
            logPanel->Radius = 10.0f;
            logPanel->Studs = false;
            this->Controls->Add(logPanel);

            Label^ logTitle = MakeLabel(L"", 8, 8, 206, 20, 9, gold, true);
            RegisterLocalizedKey(logTitle, L"ui.used.cards");
            logTitle->TextAlign = ContentAlignment::MiddleCenter;
            logPanel->Controls->Add(logTitle);

            usedCardIcons = gcnew array<Label^>(3);
            usedCardCountLabels = gcnew array<Label^>(3);
            for (int i = 0; i < 3; ++i) {
                int x = 12 + i * 70;

                usedCardIcons[i] = MakeLabel(L"", x, 34, 60, 84, 9, Color::White, true);
                usedCardIcons[i]->TextAlign = ContentAlignment::MiddleCenter;
                usedCardIcons[i]->ImageAlign = ContentAlignment::MiddleCenter;
                usedCardIcons[i]->Image = usedCardImages[i];
                if (usedCardImages[i] == nullptr)
                    usedCardIcons[i]->Text = CardName(static_cast<CardType>(i));
                logPanel->Controls->Add(usedCardIcons[i]);

                usedCardCountLabels[i] = MakeLabel(L"x0", x, 124, 60, 24, 12, Color::White, true);
                usedCardCountLabels[i]->TextAlign = ContentAlignment::MiddleCenter;
                logPanel->Controls->Add(usedCardCountLabels[i]);
            }

            // ===== ITEM BOX (centred modal, usable from battle and from the map) =====
            itemBoxPanel = MakeModal(560, 440);
            itemBoxPanel->Visible = false;
            Label^ itemTitle = MakeLabel(L"", 20, 16, 520, 32, 14, gold, true);
            RegisterLocalizedKey(itemTitle, L"ui.item.title");
            itemTitle->TextAlign = ContentAlignment::MiddleCenter;
            itemBoxPanel->Controls->Add(itemTitle);

            itemButtons = gcnew array<CardDuel::StsButton^>(CardDuel::ItemDatabase::Count);
            for (int i = 0; i < CardDuel::ItemDatabase::Count; ++i) {
                int col = i % 2;
                int row = i / 2;
                itemButtons[i] = MakeButton(ItemName(i),
                    20 + col * 270, 60 + row * 74, 250, 64, panel2, Color::White);
                itemButtons[i]->Font = gcnew Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Bold);
                itemButtons[i]->TextAlign = ContentAlignment::MiddleLeft;
                itemButtons[i]->Image = LoadScaledAsset(ItemIconPath(i), 40, 40);
                itemButtons[i]->Tag = i;
                itemButtons[i]->Click += gcnew EventHandler(this, &Form1::OnItemClick);
                itemToolTip->SetToolTip(itemButtons[i], ItemName(i) + L"\r\n" + ItemDesc(i));
                itemBoxPanel->Controls->Add(itemButtons[i]);
            }

            itemBoxCloseButton = MakeButton(L"", 190, 380, 180, 44, panel2, Color::White);
            RegisterLocalizedKey(itemBoxCloseButton, L"ui.close");
            itemBoxCloseButton->Click += gcnew EventHandler(this, &Form1::OnItemBoxCloseClick);
            itemBoxPanel->Controls->Add(itemBoxCloseButton);
            this->Controls->Add(itemBoxPanel);

            this->KeyPreview = true;
            this->KeyDown += gcnew KeyEventHandler(this, &Form1::OnFormKeyDown);
            BuildSettingsScreen();
            BuildResultScreen();
            BuildRewardScreen();
            BuildEventScreen();
            BuildRemainsScreen();
            BuildRestScreen();
            BuildInitialCompositionScreen();
            BuildDifficultyScreen();
            BuildMapScreen();

            settingsPanel->BringToFront();
            resultPanel->Visible = false;

            this->ResumeLayout(false);
        }

void Form1::BuildInitialCompositionScreen() {
            initialCompositionPanel = MakeModal(700, 300);

            Label^ title = MakeLabel(L"", 20, 20, 660, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"ui.initial.title");
            title->TextAlign = ContentAlignment::MiddleCenter;
            initialCompositionPanel->Controls->Add(title);

            initialCpuCardDisplays = gcnew array<Label^>(3);
            initialCpuCountLabels = gcnew array<Label^>(3);

            Label^ subtitle = MakeLabel(L"", 20, 78, 660, 24, 11, muted, true);
            RegisterLocalizedKey(subtitle, L"ui.initial.combined");
            subtitle->TextAlign = ContentAlignment::MiddleCenter;
            initialCompositionPanel->Controls->Add(subtitle);

            for (int i = 0; i < 3; ++i) {
                int x = 85 + i * 190;

                initialCpuCardDisplays[i] = MakeLabel(L"", x, 108, 150, 105, 10, Color::White, true);
                initialCpuCardDisplays[i]->BackColor = Color::Transparent;
                initialCpuCardDisplays[i]->BorderStyle = BorderStyle::None;
                initialCpuCardDisplays[i]->TextAlign = ContentAlignment::MiddleCenter;
                initialCompositionPanel->Controls->Add(initialCpuCardDisplays[i]);

                initialCpuCountLabels[i] = MakeLabel(L"", x, 218, 150, 24, 11, Color::White, true);
                initialCpuCountLabels[i]->TextAlign = ContentAlignment::MiddleCenter;
                initialCompositionPanel->Controls->Add(initialCpuCountLabels[i]);
            }

            initialCompositionConfirmButton = MakeButton(
                L"", 515, 244, 150, 42, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(initialCompositionConfirmButton, L"ui.confirm");
            initialCompositionConfirmButton->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            initialCompositionConfirmButton->Click += gcnew EventHandler(this, &Form1::OnInitialCompositionConfirm);
            initialCompositionPanel->Controls->Add(initialCompositionConfirmButton);

            this->Controls->Add(initialCompositionPanel);
            initialCompositionPanel->Visible = false;
        }

void Form1::ShowInitialCompositionScreen() {
            array<CardType>^ order = gcnew array<CardType>{
                CardType::Rock, CardType::Paper, CardType::Scissors
            };
            for (int i = 0; i < 3; ++i) {
                ShowCardImage(initialCpuCardDisplays[i], order[i]);
                int cardType = static_cast<int>(order[i]);
                int totalCount = runDeckCounts[cardType];
                initialCpuCountLabels[i]->Text = String::Format(L"x{0}", totalCount);
                initialCpuCountLabels[i]->Visible = true;
            }
            initialCompositionPanel->Visible = true;
            initialCompositionPanel->BringToFront();
        }

void Form1::OnInitialCompositionConfirm(Object^ sender, EventArgs^ e) {
            initialCompositionPanel->Visible = false;
            if (introPendingMap) {
                introPendingMap = false;
                mapCanvas->Invalidate();   // 節點現在可以選了
            }
        }

void Form1::BuildResultScreen() {
            resultPanel = MakeModal(560, 360);

            // Title/detail text is set in ShowEndGameScreen (depends on win or loss).
            resultTitleLabel = MakeLabel(Tr(L"ui.victory"), 35, 42, 490, 70, 32, Color::FromArgb(128, 218, 160), true);
            resultTitleLabel->TextAlign = ContentAlignment::MiddleCenter;
            resultDetailLabel = MakeLabel(Tr(L"ui.victory.detail"), 45, 125, 470, 52, 13, Color::White, false);
            resultDetailLabel->TextAlign = ContentAlignment::MiddleCenter;

            resultAgainButton = MakeButton(L"", 70, 235, 190, 52, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(resultAgainButton, L"ui.play.again");
            resultAgainButton->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            resultAgainButton->Click += gcnew EventHandler(this, &Form1::OnNewGame);

            Button^ homeButton = MakeButton(L"", 300, 235, 190, 52, panel2, Color::White);
            RegisterLocalizedKey(homeButton, L"ui.return.home");
            homeButton->Font = gcnew Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            homeButton->Click += gcnew EventHandler(this, &Form1::OnReturnHome);

            resultPanel->Controls->Add(resultTitleLabel);
            resultPanel->Controls->Add(resultDetailLabel);
            resultPanel->Controls->Add(resultAgainButton);
            resultPanel->Controls->Add(homeButton);
            this->Controls->Add(resultPanel);
            resultPanel->BringToFront();
        }

void Form1::ShowEndGameScreen() {
            if (resultPanel == nullptr) return;
            if (bossVictoryAwaitingAdvance || victoryAnimationActive) return;

            bool won = cpuHp <= 0;
            bool bossWin = won && currentNode != nullptr && currentNode->Type == CardDuel::MapNodeType::Boss;
            if (won && !bossWin) {
                runHp = playerHp;
                resultPanel->Visible = false;
                ShowRewardScreen();
                return;
            }

            resultTitleLabel->Text = won ? Tr(L"ui.victory") : Tr(L"ui.defeat");
            resultTitleLabel->ForeColor = won ? Color::FromArgb(128, 218, 160) : Color::FromArgb(241, 115, 126);
            resultDetailLabel->Text = bossWin ? Tr(L"map.victory.restart.prompt") : Tr(L"ui.defeat.detail");
            resultAgainButton->Visible = true;
            resultPanel->Visible = true;
            resultPanel->BringToFront();
        }

void Form1::OnReturnHome(Object^ sender, EventArgs^ e) {
            gameOver = false;
            roundAwaitingContinue = false;
            bossVictoryAwaitingAdvance = false;
            victoryAnimationActive = false;
            selectedCardIndex = -1;
            if (victoryPanel != nullptr) victoryPanel->Visible = false;
            if (resultPanel != nullptr) resultPanel->Visible = false;
            if (settingsPanel != nullptr) settingsPanel->Visible = false;
            if (difficultyPanel != nullptr) difficultyPanel->Visible = false;
            if (initialCompositionPanel != nullptr) initialCompositionPanel->Visible = false;
            if (mapPanel != nullptr) mapPanel->Visible = false;
            if (rewardPanel != nullptr) rewardPanel->Visible = false;
            if (itemBoxPanel != nullptr) itemBoxPanel->Visible = false;
            if (restPanel != nullptr) restPanel->Visible = false;
            if (restRemovePanel != nullptr) restRemovePanel->Visible = false;
            if (eventScreen != nullptr) eventScreen->Visible = false;
            if (remainsPanel != nullptr) remainsPanel->Visible = false;
            introPendingMap = false;
            homePanel->Visible = true;
            homePanel->BringToFront();
        }

void Form1::BuildSettingsScreen() {
            settingsPanel = MakeModal(520, 430);

            Label^ title = MakeLabel(L"", 30, 25, 460, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"ui.settings.title");
            title->TextAlign = ContentAlignment::MiddleCenter;

            Button^ homeButton = MakeButton(L"", 35, 90, 215, 48, panel2, Color::White);
            RegisterLocalizedKey(homeButton, L"ui.return.home");
            homeButton->Click += gcnew EventHandler(this, &Form1::OnReturnHome);

            Button^ restartButton = MakeButton(L"", 270, 90, 215, 48, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(restartButton, L"ui.start.new");
            restartButton->Click += gcnew EventHandler(this, &Form1::OnStartNewGameFromSettings);

            Label^ languageTitle = MakeLabel(L"", 35, 155, 450, 28, 11, muted, true);
            RegisterLocalizedKey(languageTitle, L"ui.language");
            languageTitle->TextAlign = ContentAlignment::MiddleCenter;

            settingsLanguageBox = gcnew ComboBox();
            settingsLanguageBox->DropDownStyle = ComboBoxStyle::DropDownList;
            settingsLanguageBox->Items->AddRange(gcnew array<Object^>{ L"English", L"\u7E41\u9AD4\u4E2D\u6587" });
            settingsLanguageBox->SelectedIndex =
                CardDuel::Strings::GetLanguage() == CardDuel::Language::ZhTW ? 1 : 0;
            settingsLanguageBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            settingsLanguageBox->Location = Point(140, 188);
            settingsLanguageBox->Size = Drawing::Size(240, 38);
            settingsLanguageBox->BackColor = panel2;
            settingsLanguageBox->ForeColor = Color::White;
            settingsLanguageBox->FlatStyle = FlatStyle::Flat;
            settingsLanguageBox->SelectedIndexChanged += gcnew EventHandler(this, &Form1::OnLanguageChanged);

            Label^ difficultyTitle = MakeLabel(L"", 35, 245, 450, 28, 11, muted, true);
            RegisterLocalizedKey(difficultyTitle, L"ui.settings.difficulty");
            difficultyTitle->TextAlign = ContentAlignment::MiddleCenter;

            settingsDifficultyBox = gcnew ComboBox();
            settingsDifficultyBox->DropDownStyle = ComboBoxStyle::DropDownList;
            settingsDifficultyBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            settingsDifficultyBox->Location = Point(140, 278);
            settingsDifficultyBox->Size = Drawing::Size(240, 38);
            settingsDifficultyBox->BackColor = panel2;
            settingsDifficultyBox->ForeColor = Color::White;
            settingsDifficultyBox->FlatStyle = FlatStyle::Flat;
            FillDifficultyItems(settingsDifficultyBox);

            Label^ hint = MakeLabel(L"", 25, 330, 470, 22, 9, muted, false);
            RegisterLocalizedKey(hint, L"ui.settings.hint");
            hint->TextAlign = ContentAlignment::MiddleCenter;

            Button^ backButton = MakeButton(L"", 160, 368, 200, 40, panel2, Color::White);
            RegisterLocalizedKey(backButton, L"ui.back");
            backButton->Click += gcnew EventHandler(this, &Form1::OnSettingsBackClick);

            settingsPanel->Controls->Add(title);
            settingsPanel->Controls->Add(homeButton);
            settingsPanel->Controls->Add(restartButton);
            settingsPanel->Controls->Add(languageTitle);
            settingsPanel->Controls->Add(settingsLanguageBox);
            settingsPanel->Controls->Add(difficultyTitle);
            settingsPanel->Controls->Add(settingsDifficultyBox);
            settingsPanel->Controls->Add(hint);
            settingsPanel->Controls->Add(backButton);
            settingsPanel->Visible = false;
            this->Controls->Add(settingsPanel);
            settingsPanel->BringToFront();
        }

void Form1::OnSettingsClick(Object^ sender, EventArgs^ e) {
            settingsPanel->Visible = !settingsPanel->Visible;
            if (settingsPanel->Visible) settingsPanel->BringToFront();
        }

void Form1::OnDeckClick(Object^ sender, EventArgs^ e) {
            if (settingsPanel != nullptr) settingsPanel->Visible = false;
            if (initialCompositionPanel->Visible) {
                OnInitialCompositionConfirm(sender, e);
                return;
            }
            if (itemBoxPanel != nullptr) itemBoxPanel->Visible = false;
            ShowInitialCompositionScreen();
        }

void Form1::OnSettingsBackClick(Object^ sender, EventArgs^ e) {
            settingsPanel->Visible = false;
        }

void Form1::OnFormKeyDown(Object^ sender, KeyEventArgs^ e) {
            if (e->KeyCode == Keys::Escape) {
                if (!settingsPanel->Visible && homePanel != nullptr && homePanel->Visible) return;
                settingsPanel->Visible = !settingsPanel->Visible;
                if (settingsPanel->Visible) settingsPanel->BringToFront();
                e->Handled = true;
                return;
            }

            // Cheat: press P during a battle to win it instantly.
            if (e->KeyCode == Keys::P) {
                bool inBattle = !gameOver
                    && currentNode != nullptr && currentEnemy != nullptr
                    && !(mapPanel != nullptr && mapPanel->Visible)
                    && !(homePanel != nullptr && homePanel->Visible)
                    && !(difficultyPanel != nullptr && difficultyPanel->Visible)
                    && !(rewardPanel != nullptr && rewardPanel->Visible);
                if (!inBattle) return;

                cpuHp = 0;
                gameOver = true;
                bossVictoryAwaitingAdvance = currentNode->Type == CardDuel::MapNodeType::Boss;
                roundAwaitingContinue = false;
                purpleImpPreparationPending = false;
                selectedCardIndex = -1;
                settingsPanel->Visible = false;
                itemBoxPanel->Visible = false;
                initialCompositionPanel->Visible = false;
                resultLabel->Text = Tr(L"ui.victory.line");
                resultLabel->ForeColor = gold;
                UpdateInterface();   // gameOver && !onMap -> ShowEndGameScreen()
                e->Handled = true;
            }
        }

void Form1::ResetBoardDisplay() {
            ClearCardImage(playerCardDisplay);
            ClearCardImage(cpuCardDisplay);
            resultLabel->Text = L"";
            resultLabel->ForeColor = gold;
            statusLabel->Text = L"";
            UpdateInterface();
        }


void Form1::BuildIntroScreen() {
            introElapsedMs = 0;
            introRevealedPanels = 0;
            introFinished = false;
            introPanel = gcnew BufferedPanel();
            introPanel->Dock = DockStyle::Fill;
            introPanel->BackColor = Color::Black;
            introPanel->Paint += gcnew PaintEventHandler(this, &Form1::OnIntroPaint);
            introPanel->MouseClick += gcnew MouseEventHandler(this, &Form1::OnIntroPanelClick);

            introSkipButton = MakeButton(
                CardDuel::Strings::GetLanguage() == CardDuel::Language::ZhTW ? L"跳過" : L"SKIP",
                introPanel->ClientSize.Width - 112, 16, 94, 38, Color::FromArgb(18, 18, 22), Color::White);
            introSkipButton->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            introSkipButton->Font = gcnew Drawing::Font(L"Consolas", 10.0f, FontStyle::Bold);
            introSkipButton->FlatStyle = FlatStyle::Flat;
            introSkipButton->FlatAppearance->BorderColor = Color::White;
            introSkipButton->FlatAppearance->BorderSize = 1;
            introSkipButton->Click += gcnew EventHandler(this, &Form1::OnIntroSkip);
            introPanel->Controls->Add(introSkipButton);

            homePanel->Visible = false;
            settingsPanel->Visible = false;
            this->Controls->Add(introPanel);
            introPanel->BringToFront();
        }

void Form1::OnIntroPaint(Object^ sender, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            int w = introPanel->ClientSize.Width;
            int h = introPanel->ClientSize.Height;
            g->Clear(Color::Black);
            if (w < 100 || h < 100) return;

            // Comic layout: two small panels above one wide panel.
            int margin = Math::Max(6, Math::Min(w, h) / 100);
            int gap = Math::Max(6, margin);
            int topW = (w - margin * 2 - gap) / 2;
            int topH = (h - margin * 2 - gap) / 2;
            int bottomY = margin + topH + gap;
            int bottomH = h - bottomY - margin;
            array<Rectangle>^ panelRects = gcnew array<Rectangle>(3);
            panelRects[0] = Rectangle(margin, margin, topW, topH);
            panelRects[1] = Rectangle(margin + topW + gap, margin, topW, topH);
            panelRects[2] = Rectangle(margin, bottomY, w - margin * 2, bottomH);

            bool zh = CardDuel::Strings::GetLanguage() == CardDuel::Language::ZhTW;
            array<String^>^ captions = gcnew array<String^>(3);
            if (zh) {
                captions[0] = L"……頭好痛。這裡是什麼地方？";
                captions[1] = L"道具袋和卡組都還在。";
                captions[2] = L"看來得想辦法穿越迷宮了";
            }
            else {
                captions[0] = L"...My head hurts. Where am I?";
                captions[1] = L"My pouch and deck are still here.";
                captions[2] = L"Looks like I'll have to find a way through the maze..";
            }

            Drawing::Font^ captionFont = gcnew Drawing::Font(
                zh ? L"Microsoft JhengHei" : L"Consolas",
                Math::Max(11.0f, (float)h * 0.021f), FontStyle::Bold);
            SolidBrush^ white = gcnew SolidBrush(Color::White);
            SolidBrush^ captionShade = gcnew SolidBrush(Color::FromArgb(190, 0, 0, 0));
            Pen^ brightBorder = gcnew Pen(Color::FromArgb(235, 235, 235), 3.0f);
            Pen^ darkBorder = gcnew Pen(Color::FromArgb(65, 65, 72), 3.0f);

            for (int i = 0; i < 3; ++i) {
                Rectangle r = panelRects[i];
                Bitmap^ scene = (introSceneImages != nullptr && i < introSceneImages->Length)
                    ? introSceneImages[i] : nullptr;

                if (i < introRevealedPanels && scene != nullptr) {
                    g->DrawImage(scene, r);
                    int captionH = Math::Max(34, r.Height / 7);
                    Rectangle captionRect(r.X, r.Bottom - captionH, r.Width, captionH);
                    g->FillRectangle(captionShade, captionRect);
                    StringFormat^ format = gcnew StringFormat();
                    format->Alignment = StringAlignment::Center;
                    format->LineAlignment = StringAlignment::Center;
                    g->DrawString(captions[i], captionFont, white,
                        RectangleF((float)captionRect.X + 8, (float)captionRect.Y + 2,
                            (float)captionRect.Width - 16, (float)captionRect.Height - 4), format);
                    delete format;
                    g->DrawRectangle(brightBorder, r);
                }
                else {
                    g->FillRectangle(Brushes::Black, r);
                    g->DrawRectangle(darkBorder, r);
                    // A faint frame keeps the unrevealed comic cells visible without exposing them.
                    if (i == introRevealedPanels) {
                        String^ hint = zh ? L"點擊以揭露" : L"CLICK TO REVEAL";
                        Drawing::Font^ hintFont = gcnew Drawing::Font(L"Consolas", 11.0f, FontStyle::Regular);
                        SizeF size = g->MeasureString(hint, hintFont);
                        g->DrawString(hint, hintFont, Brushes::DimGray,
                            (float)r.X + (r.Width - size.Width) / 2.0f,
                            (float)r.Y + (r.Height - size.Height) / 2.0f);
                        delete hintFont;
                    }
                }
            }

            if (introRevealedPanels >= 3) {
                String^ prompt = zh ? L"點擊任意處進入遊戲" : L"CLICK ANYWHERE TO BEGIN";
                Drawing::Font^ promptFont = gcnew Drawing::Font(L"Consolas", 10.0f, FontStyle::Bold);
                SizeF size = g->MeasureString(prompt, promptFont);
                g->DrawString(prompt, promptFont, Brushes::White,
                    (float)w - size.Width - (float)margin - 8.0f,
                    (float)h - size.Height - 4.0f);
                delete promptFont;
            }

            delete darkBorder;
            delete brightBorder;
            delete captionShade;
            delete white;
            delete captionFont;
        }

void Form1::OnIntroTick(Object^ sender, EventArgs^ e) {
            // Kept as a no-op for compatibility with older designer-generated references.
        }

void Form1::OnIntroPanelClick(Object^ sender, MouseEventArgs^ e) {
            if (introFinished) return;
            if (introRevealedPanels < 3) {
                ++introRevealedPanels;
                if (introPanel != nullptr) introPanel->Invalidate();
                return;
            }
            FinishIntro();
        }

void Form1::OnIntroSkip(Object^ sender, EventArgs^ e) {
            FinishIntro();
        }

void Form1::FinishIntro() {
            if (introFinished) return;
            introFinished = true;
            if (introTimer != nullptr) introTimer->Stop();
            if (introPanel != nullptr) introPanel->Visible = false;
            if (homePanel != nullptr) {
                homePanel->Visible = true;
                homePanel->BringToFront();
            }
            if (settingsPanel != nullptr && settingsPanel->Visible)
                settingsPanel->BringToFront();
        }

void Form1::BuildVictoryScreen() {
            victoryPanel = gcnew BufferedPanel();
            victoryPanel->Dock = DockStyle::Fill;
            victoryPanel->BackColor = Color::Black;
            victoryPanel->Paint += gcnew PaintEventHandler(this, &Form1::OnVictoryPaint);
            victoryPanel->MouseClick += gcnew MouseEventHandler(this, &Form1::OnVictoryPanelClick);
            victoryPanel->Visible = false;
            this->Controls->Add(victoryPanel);
        }

void Form1::StartVictoryAnimation() {
            bossVictoryAwaitingAdvance = false;
            victoryAnimationActive = true;
            victoryRevealedPanels = 0;
            if (settingsPanel != nullptr) settingsPanel->Visible = false;
            if (resultPanel != nullptr) resultPanel->Visible = false;
            victoryPanel->Visible = true;
            victoryPanel->BringToFront();
            victoryPanel->Invalidate();
        }

void Form1::OnVictoryPaint(Object^ sender, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            int w = victoryPanel->ClientSize.Width;
            int h = victoryPanel->ClientSize.Height;
            g->Clear(Color::Black);
            if (!victoryAnimationActive || w < 100 || h < 100) return;

            int margin = Math::Max(6, Math::Min(w, h) / 100);
            int gap = Math::Max(6, margin);
            int topW = (w - margin * 2 - gap) / 2;
            int topH = (h - margin * 2 - gap) / 2;
            int bottomY = margin + topH + gap;
            int bottomH = h - bottomY - margin;
            array<Rectangle>^ panelRects = gcnew array<Rectangle>(3);
            panelRects[0] = Rectangle(margin, margin, topW, topH);
            panelRects[1] = Rectangle(margin + topW + gap, margin, topW, topH);
            panelRects[2] = Rectangle(margin, bottomY, w - margin * 2, bottomH);

            array<String^>^ captions = gcnew array<String^>{
                Tr(L"map.victory.panel1"), Tr(L"map.victory.panel2"), Tr(L"map.victory.panel3") };
            Drawing::Font^ captionFont = gcnew Drawing::Font(
                CardDuel::Strings::GetLanguage() == CardDuel::Language::ZhTW ? L"Microsoft JhengHei" : L"Consolas",
                Math::Max(11.0f, (float)h * 0.021f), FontStyle::Bold);
            SolidBrush^ white = gcnew SolidBrush(Color::White);
            SolidBrush^ captionShade = gcnew SolidBrush(Color::FromArgb(190, 0, 0, 0));
            Pen^ brightBorder = gcnew Pen(Color::FromArgb(235, 235, 235), 3.0f);
            Pen^ darkBorder = gcnew Pen(Color::FromArgb(65, 65, 72), 3.0f);

            for (int i = 0; i < 3; ++i) {
                Rectangle r = panelRects[i];
                Bitmap^ scene = victorySceneImages != nullptr && i < victorySceneImages->Length
                    ? victorySceneImages[i] : nullptr;
                if (i < victoryRevealedPanels) {
                    if (scene != nullptr) {
                        g->DrawImage(scene, r);
                        int captionH = Math::Max(34, r.Height / 7);
                        Rectangle captionRect(r.X, r.Bottom - captionH, r.Width, captionH);
                        g->FillRectangle(captionShade, captionRect);
                        StringFormat^ format = gcnew StringFormat();
                        format->Alignment = StringAlignment::Center;
                        format->LineAlignment = StringAlignment::Center;
                        g->DrawString(captions[i], captionFont, white,
                            RectangleF((float)captionRect.X + 8, (float)captionRect.Y + 2,
                                (float)captionRect.Width - 16, (float)captionRect.Height - 4), format);
                        delete format;
                    }
                    else {
                        g->FillRectangle(Brushes::MidnightBlue, r);
                        String^ missing = String::Format(L"Missing image: Assets\\Victory\\panel_{0}.png", i + 1);
                        SizeF size = g->MeasureString(missing, captionFont);
                        g->DrawString(missing, captionFont, Brushes::White,
                            (float)r.X + (r.Width - size.Width) / 2.0f,
                            (float)r.Y + (r.Height - size.Height) / 2.0f);
                    }
                    g->DrawRectangle(brightBorder, r);
                }
                else {
                    g->FillRectangle(Brushes::Black, r);
                    g->DrawRectangle(darkBorder, r);
                    if (i == victoryRevealedPanels) {
                        String^ hint = Tr(L"map.victory.reveal");
                        Drawing::Font^ hintFont = gcnew Drawing::Font(L"Consolas", 11.0f, FontStyle::Regular);
                        SizeF size = g->MeasureString(hint, hintFont);
                        g->DrawString(hint, hintFont, Brushes::DimGray,
                            (float)r.X + (r.Width - size.Width) / 2.0f,
                            (float)r.Y + (r.Height - size.Height) / 2.0f);
                        delete hintFont;
                    }
                }
            }

            if (victoryRevealedPanels >= 3) {
                String^ prompt = Tr(L"map.victory.continue");
                Drawing::Font^ promptFont = gcnew Drawing::Font(L"Consolas", 10.0f, FontStyle::Bold);
                SizeF size = g->MeasureString(prompt, promptFont);
                g->DrawString(prompt, promptFont, Brushes::White,
                    (float)w - size.Width - (float)margin - 8.0f,
                    (float)h - size.Height - 4.0f);
                delete promptFont;
            }

            delete darkBorder;
            delete brightBorder;
            delete captionShade;
            delete white;
            delete captionFont;
        }

void Form1::OnVictoryPanelClick(Object^ sender, MouseEventArgs^ e) {
            if (!victoryAnimationActive) return;
            if (victoryRevealedPanels < 3) {
                ++victoryRevealedPanels;
                victoryPanel->Invalidate();
                return;
            }
            FinishVictoryAnimation();
        }

void Form1::FinishVictoryAnimation() {
            victoryAnimationActive = false;
            victoryPanel->Invalidate();
            ShowEndGameScreen();
        }

void Form1::BuildHomeScreen() {
            homePanel = gcnew Panel();
            homePanel->Dock = DockStyle::Fill;
            homePanel->BackColor = bg;
            homePanel->BackgroundImage = dungeonBackgroundImage;
            homePanel->BackgroundImageLayout = ImageLayout::Stretch;

            // Title with a drop shadow for contrast over the art.
            Label^ titleShadow = MakeLabel(L"", 123, 123, 880, 80, 34, Color::FromArgb(10, 6, 8), true);
            RegisterLocalizedKey(titleShadow, L"ui.title");
            titleShadow->TextAlign = ContentAlignment::MiddleCenter;

            Label^ titleLabel = MakeLabel(L"", 120, 120, 880, 80, 34, gold, true);
            RegisterLocalizedKey(titleLabel, L"ui.title");
            titleLabel->TextAlign = ContentAlignment::MiddleCenter;

            Label^ description = MakeLabel(L"", 170, 215, 780, 30, 11, Color::FromArgb(205, 207, 216), false);
            RegisterLocalizedKey(description, L"ui.home.desc");
            description->TextAlign = ContentAlignment::MiddleCenter;

            CardDuel::StsPanel^ menuCard = gcnew CardDuel::StsPanel();
            menuCard->Size = Drawing::Size(400, 250);
            menuCard->Location = Point((this->ClientSize.Width - 400) / 2, 300);
            menuCard->Fill = Color::FromArgb(236, 30, 20, 26);
            menuCard->Radius = 12.0f;

            Button^ startButton = MakeButton(L"", 30, 28, 340, 62, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(startButton, L"ui.start");
            startButton->Font = gcnew Drawing::Font(L"Segoe UI", 15, FontStyle::Bold);
            startButton->Click += gcnew EventHandler(this, &Form1::OnStartGame);

            Button^ settingsHomeButton = MakeButton(L"", 30, 106, 340, 50, panel2, Color::White);
            RegisterLocalizedKey(settingsHomeButton, L"ui.settings");
            settingsHomeButton->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            settingsHomeButton->Click += gcnew EventHandler(this, &Form1::OnSettingsClick);

            Button^ exitButton = MakeButton(L"", 30, 172, 340, 50, panel2, Color::White);
            RegisterLocalizedKey(exitButton, L"ui.exit");
            exitButton->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            exitButton->Click += gcnew EventHandler(this, &Form1::OnExitGame);

            menuCard->Controls->Add(startButton);
            menuCard->Controls->Add(settingsHomeButton);
            menuCard->Controls->Add(exitButton);

            Label^ footer = MakeLabel(L"", 170, 650, 780, 24, 9, muted, false);
            RegisterLocalizedKey(footer, L"ui.home.footer");
            footer->TextAlign = ContentAlignment::MiddleCenter;

            homePanel->Controls->Add(titleShadow);
            homePanel->Controls->Add(titleLabel);
            homePanel->Controls->Add(description);
            homePanel->Controls->Add(menuCard);
            homePanel->Controls->Add(footer);
            titleLabel->BringToFront();
            this->Controls->Add(homePanel);
            homePanel->BringToFront();
            // Settings panel must stay above the home panel.
            settingsPanel->BringToFront();
        }

void Form1::BuildDifficultyScreen() {
            difficultyPanel = gcnew Panel();
            difficultyPanel->Dock = DockStyle::Fill;     // full screen, covers the battle UI
            difficultyPanel->BackColor = bg;
            difficultyPanel->BackgroundImage = dungeonBackgroundImage;
            difficultyPanel->BackgroundImageLayout = ImageLayout::Stretch;

            CardDuel::StsPanel^ card = gcnew CardDuel::StsPanel();
            card->Size = Drawing::Size(520, 300);
            card->Location = Point((this->ClientSize.Width - 520) / 2, (this->ClientSize.Height - 300) / 2);
            card->Fill = Color::FromArgb(240, 33, 22, 28);
            card->Radius = 12.0f;

            Label^ title = MakeLabel(L"", 30, 28, 460, 42, 22, gold, true);
            RegisterLocalizedKey(title, L"ui.select.difficulty");
            title->TextAlign = ContentAlignment::MiddleCenter;

            startDifficultyBox = gcnew ComboBox();
            startDifficultyBox->DropDownStyle = ComboBoxStyle::DropDownList;
            startDifficultyBox->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            startDifficultyBox->Location = Point(140, 95);
            startDifficultyBox->Size = Drawing::Size(240, 38);
            startDifficultyBox->BackColor = panel2;
            startDifficultyBox->ForeColor = Color::White;
            startDifficultyBox->FlatStyle = FlatStyle::Flat;
            FillDifficultyItems(startDifficultyBox);

            Button^ confirm = MakeButton(L"", 160, 160, 200, 52, gold, Color::FromArgb(28, 28, 32));
            RegisterLocalizedKey(confirm, L"ui.confirm");
            confirm->Font = gcnew Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            confirm->Click += gcnew EventHandler(this, &Form1::OnDifficultyConfirmed);

            Button^ back = MakeButton(L"", 160, 228, 200, 40, panel2, Color::White);
            RegisterLocalizedKey(back, L"ui.back");
            back->Click += gcnew EventHandler(this, &Form1::OnReturnHome);

            card->Controls->Add(title);
            card->Controls->Add(startDifficultyBox);
            card->Controls->Add(confirm);
            card->Controls->Add(back);
            difficultyPanel->Controls->Add(card);
            this->Controls->Add(difficultyPanel);
            difficultyPanel->Visible = false;
        }

void Form1::OnDifficultyConfirmed(Object^ sender, EventArgs^ e) {
            if (startDifficultyBox->SelectedIndex >= 0)
                runDifficulty = startDifficultyBox->SelectedIndex;
            if (settingsDifficultyBox != nullptr)
                settingsDifficultyBox->SelectedIndex = runDifficulty;
            difficultyPanel->Visible = false;
            StartRun();
        }

void Form1::OnStartGame(Object^ sender, EventArgs^ e) {
            homePanel->Visible = false;
            difficultyPanel->Visible = true;
            difficultyPanel->BringToFront();
        }

void Form1::OnStartNewGameFromSettings(Object^ sender, EventArgs^ e) {
            if (settingsDifficultyBox->SelectedIndex >= 0)
                runDifficulty = settingsDifficultyBox->SelectedIndex;
            if (startDifficultyBox != nullptr)
                startDifficultyBox->SelectedIndex = runDifficulty;
            settingsPanel->Visible = false;
            if (homePanel != nullptr) homePanel->Visible = false;
            if (difficultyPanel != nullptr) difficultyPanel->Visible = false;
            StartRun();
        }

void Form1::OnNewGame(Object^ sender, EventArgs^ e) {
            StartRun();
        }

void Form1::OnExitGame(Object^ sender, EventArgs^ e) {
            Application::Exit();
        }

Label^ Form1::MakeLabel(String^ text, int x, int y, int w, int h, float size, Color color, bool bold) {
            Label^ l = gcnew Label();
            l->Text = text;
            l->Location = Point(x, y);
            l->Size = Drawing::Size(w, h);
            l->ForeColor = color;
            l->BackColor = Color::Transparent;
            l->Font = gcnew Drawing::Font(L"Segoe UI", size, bold ? FontStyle::Bold : FontStyle::Regular);
            l->TextAlign = ContentAlignment::MiddleLeft;
            return l;
        }

CardDuel::StsButton^ Form1::MakeButton(String^ text, int x, int y, int w, int h, Color back, Color fore) {
            CardDuel::StsButton^ b = gcnew CardDuel::StsButton();
            b->Text = text;
            b->Location = Point(x, y);
            b->Size = Drawing::Size(w, h);
            b->Fill = back;
            b->ForeColor = fore;
            // Primary (gold) buttons get a brighter trim.
            b->Accent = (back.ToArgb() == gold.ToArgb()) ? Color::FromArgb(255, 236, 190) : gold;
            b->Cursor = Cursors::Hand;
            return b;
        }

void Form1::UpdateDeckTracker() {
            if (usedCardCountLabels == nullptr || discardPile == nullptr) return;
            array<int>^ counts = gcnew array<int>(3);
            for each (CardType c in discardPile) ++counts[static_cast<int>(c)];
            for (int i = 0; i < 3; ++i) {
                usedCardCountLabels[i]->Text = String::Format(L"x{0}", counts[i]);
                // 沒用過的牌種顯示淡一點
                usedCardCountLabels[i]->ForeColor = counts[i] > 0 ? Color::White : muted;
                if (usedCardImages[i] == nullptr)
                    usedCardIcons[i]->Text = CardName(static_cast<CardType>(i));  // 切語言時更新
            }
        }

void Form1::RefreshItemButtons() {
            bool onMap = mapPanel != nullptr && mapPanel->Visible;
            bool canUseItem = !gameOver && !roundAwaitingContinue && !playerUsedItemThisRound && !onMap;
            for (int i = 0; i < itemButtons->Length; ++i) {
                int count = playerItemCounts[i];
                bool none = count <= 0;
                itemButtons[i]->Enabled = canUseItem && !none && !(i == ItemIdx(ItemType::CrystalBall) && cpuHand->Count <= 1);
                itemButtons[i]->Fill = none ? Color::FromArgb(55, 56, 62) : panel2;
                itemButtons[i]->ForeColor = none ? Color::FromArgb(115, 117, 126) : Color::White;
                itemButtons[i]->Text = String::Format(L"{0}  x{1}", ItemName(i), count);
                itemButtons[i]->Invalidate();
            }
        }

void Form1::UpdateInterface() {
            if (playerHpLabel == nullptr) return;
            UpdateDeckTracker();
            playerHpLabel->Text = Tr(L"ui.player");
            cpuHpLabel->Text = (currentEnemy != nullptr) ? currentEnemy->DisplayName : Tr(L"ui.cpu");
            roundLabel->Text = String::Format(Tr(L"ui.round"), roundNumber);
            if (playerHpBar != nullptr) playerHpBar->Invalidate();
            if (cpuHpBar != nullptr) cpuHpBar->Invalidate();
            if (battleInfoLabel != nullptr && currentNode != nullptr) {
                String^ diffKey = difficulty == 0 ? L"ui.easy" : (difficulty == 1 ? L"ui.normal" : L"ui.hard");
                battleInfoLabel->Text = String::Format(L"{0}  \u00B7  {1}  \u00B7  {2}",
                    String::Format(Tr(L"map.floor"), currentNode->Floor + 1, CardDuel::GameMap::Floors),
                    Tr(NodeKey(currentNode->Type)), Tr(diffKey));
            }
            if (cpuHandFanPanel != nullptr) cpuHandFanPanel->Invalidate();

            for (int i = 0; i < handButtons->Length; ++i) {
                if (i < playerHand->Count && !gameOver) {
                    CardType c = playerHand[i];
                    Bitmap^ img = handCardImages[static_cast<int>(c)];
                    handButtons[i]->Text = img == nullptr ? CardName(c) : L"";
                    handButtons[i]->Image = img;
                    handButtons[i]->AccessibleName = CardName(c);
                    handButtons[i]->Enabled = !roundAwaitingContinue;
                    // Temporarily remove the selected card from the hand area.
                    handButtons[i]->Visible = (i != selectedCardIndex);
                    handButtons[i]->Invalidate();
                }
                else {
                    handButtons[i]->Text = L"";
                    handButtons[i]->Image = nullptr;
                    handButtons[i]->Enabled = false;
                    handButtons[i]->Visible = false;
                }
            }

            if (playCardButton != nullptr) {
                playCardButton->Visible = !gameOver || bossVictoryAwaitingAdvance;
                playCardButton->Text = bossVictoryAwaitingAdvance ? Tr(L"map.victory.forward") :
                    (roundAwaitingContinue ? Tr(L"ui.continue") :
                    (purpleImpPreparationPending
                        ? (CardDuel::Strings::GetLanguage() == CardDuel::Language::ZhTW ? L"翻開卡牌" : L"Reveal Cards")
                        : Tr(L"ui.playcard")));
                playCardButton->Enabled = bossVictoryAwaitingAdvance || (!gameOver &&
                    (roundAwaitingContinue || (selectedCardIndex >= 0 && selectedCardIndex < playerHand->Count)));
            }

            itemBoxButton->Enabled = !gameOver;
            if (mapBagButton != nullptr) mapBagButton->Enabled = true;
            RefreshItemButtons();

            // gameOver stays true after a win until the next battle starts. While the map is
            // showing, do not pop the result screen again (this used to also block the map bag).
            bool onMap = mapPanel != nullptr && mapPanel->Visible;
            if (rewardPanel != nullptr && rewardPanel->Visible) return;
            if (gameOver && !onMap && !bossVictoryAwaitingAdvance && !victoryAnimationActive) {
                itemBoxPanel->Visible = false;
                ShowEndGameScreen();
            }
        }

void Form1::OnHandCardClick(Object^ sender, EventArgs^ e) {
            if (gameOver || roundAwaitingContinue) return;
            Button^ button = safe_cast<Button^>(sender);
            int index = safe_cast<int>(button->Tag);
            if (index < 0 || index >= playerHand->Count) return;
            selectedCardIndex = index;
            ShowCardBackImage(playerCardDisplay);
            ShowCardBackImage(cpuCardDisplay);
            resultLabel->Text = L"";
            resultLabel->ForeColor = gold;
            if (!purpleImpPreparationPending) statusLabel->Text = L"";
            UpdateInterface();
        }

void Form1::OnPlayCardClick(Object^ sender, EventArgs^ e) {
            if (bossVictoryAwaitingAdvance) {
                StartVictoryAnimation();
                return;
            }
            if (gameOver) return;

            if (roundAwaitingContinue) {
                // Clear the revealed cards before the next round so they cannot be
                // mistaken for the cards currently in either hand.
                roundAwaitingContinue = false;
                selectedCardIndex = -1;
                ClearCardImage(playerCardDisplay);
                ClearCardImage(cpuCardDisplay);
                resultLabel->Text = L"";
                resultLabel->ForeColor = gold;
                statusLabel->Text = L"";
                UpdateInterface();
                return;
            }

            if (selectedCardIndex < 0 || selectedCardIndex >= playerHand->Count) return;

            // Purple Imp announces its spell before either card is revealed.
            // The player gets another action to prepare or change the selected card.
            if (!purpleImpPreparationPending && enemyAbilityLogic->ShouldSwapCards(roundNumber)) {
                purpleImpPreparationPending = true;
                statusLabel->Text = CardDuel::Strings::GetLanguage() == CardDuel::Language::ZhTW
                    ? L"惡魔正在詠唱咒語……"
                    : L"The demon is chanting a spell...";
                UpdateInterface();
                return;
            }
            PlayRound(selectedCardIndex);
        }

void Form1::OnItemBoxClick(Object^ sender, EventArgs^ e) {
            bool onMap = mapPanel != nullptr && mapPanel->Visible;
            if (gameOver && !onMap) return;
            itemBoxPanel->Visible = !itemBoxPanel->Visible;
            if (itemBoxPanel->Visible) {
                RefreshItemButtons();
                itemBoxPanel->BringToFront();
            }
        }

void Form1::OnItemBoxCloseClick(Object^ sender, EventArgs^ e) {
            itemBoxPanel->Visible = false;
        }

CardType Form1::DifferentCard(CardType old) {
            return static_cast<CardType>((static_cast<int>(old) + 1 + rng->Next(2)) % 3);
        }

void Form1::OnItemClick(Object^ sender, EventArgs^ e) {
            if (gameOver || roundAwaitingContinue || playerUsedItemThisRound ||
                (mapPanel != nullptr && mapPanel->Visible)) return;
            Button^ button = safe_cast<Button^>(sender);
            int itemIndex = safe_cast<int>(button->Tag);
            ItemType item = CardDuel::ItemDatabase::FromIndex(itemIndex);
            if (playerItemCounts[itemIndex] <= 0) return;
            if (item == ItemType::Potion && playerHp >= MaxHp) {
                statusLabel->Text = Tr(L"msg.hp.full");
                return;
            }
            if (item == ItemType::CrystalBall && cpuHand->Count <= 1) return;
            if (item == ItemType::CardCutter && cpuHand->Count == 0) return;
            if (item == ItemType::Transformer && playerHand->Count == 0) return;
            if (item == ItemType::Exchanger && (playerHand->Count == 0 || cpuHand->Count == 0)) return;

            // Item effects can change the hand, so require a fresh card selection afterward.
            selectedCardIndex = -1;
            ClearCardImage(playerCardDisplay);
            ClearCardImage(cpuCardDisplay);
            resultLabel->Text = L"";
            resultLabel->ForeColor = gold;
            --playerItemCounts[itemIndex];
            playerUsedItemThisRound = true;
            String^ message = L"";
            switch (item) {
            case ItemType::Magnifier: {
                if (cpuHand->Count > 0) {
                    int i = rng->Next(cpuHand->Count);
                    message = String::Format(Tr(L"msg.magnifier"), CardName(cpuHand[i]));
                    resultLabel->Text = message;
                }
                break;
            }
            case ItemType::CrystalBall:
                crystalBallActive = true;
                message = Tr(L"msg.crystal");
                break;
            case ItemType::CardCutter: {
                int i = rng->Next(cpuHand->Count);
                CardType removed = cpuHand[i];
                cpuHand->RemoveAt(i);
                discardPile->Add(removed);
                message = Tr(L"msg.cutter");
                break;
            }
            case ItemType::Dagger:
                playerBonusDamage = 1;
                message = Tr(L"msg.dagger");
                break;
            case ItemType::Shield:
                playerShield = 1;
                message = Tr(L"msg.shield");
                break;
            case ItemType::Potion:
                playerHp = Math::Min(MaxHp, playerHp + 1);
                message = Tr(L"msg.potion");
                break;
            case ItemType::Transformer: {
                int i = rng->Next(playerHand->Count);
                CardType oldCard = playerHand[i];
                CardType newCard = DifferentCard(oldCard);
                playerHand[i] = newCard;
                message = String::Format(Tr(L"msg.transformer"), CardName(oldCard), CardName(newCard));
                break;
            }
            case ItemType::Exchanger: {
                int pi = rng->Next(playerHand->Count);
                int ci = rng->Next(cpuHand->Count);
                CardType temp = playerHand[pi];
                playerHand[pi] = cpuHand[ci];
                cpuHand[ci] = temp;
                message = Tr(L"msg.exchanger");
                break;
            }
            }
            itemBoxPanel->Visible = false;
            statusLabel->Text = message;
            UpdateInterface();
        }

void Form1::PlayRound(int playerIndex) {
            roundNote = L"";

            // A hand ran out (e.g. via Card Cutter): redeal and ask for a fresh selection,
            // because the old hand index is no longer valid.
            if (playerHand->Count == 0 || cpuHand->Count == 0) {
                RedealIfNeeded();
                selectedCardIndex = -1;
                ClearCardImage(playerCardDisplay);
                ClearCardImage(cpuCardDisplay);
                resultLabel->Text = L"";
                resultLabel->ForeColor = gold;
                statusLabel->Text = roundNote;
                UpdateInterface();
                return;
            }
            if (playerIndex < 0 || playerIndex >= playerHand->Count) {
                selectedCardIndex = -1;
                UpdateInterface();
                return;
            }

            int roundHeal = enemyAbilityLogic->GetRoundStartHeal(roundNumber);
            if (roundHeal > 0 && cpuHp < cpuMaxHp) {
                int actualHeal = Math::Min(roundHeal, cpuMaxHp - cpuHp);
                cpuHp += actualHeal;
                AddNote(String::Format(L"{0} recovered {1} HP.", currentEnemy->DisplayName, actualHeal));
            }

            CardType playerCard = playerHand[playerIndex];
            int cpuIndex = ChooseCpuCard();
            CardType cpuCard = cpuHand[cpuIndex];

            if (purpleImpPreparationPending) {
                CardType exchanged = playerCard;
                playerCard = cpuCard;
                cpuCard = exchanged;
                bool useChinese = CardDuel::Strings::GetLanguage() == CardDuel::Language::ZhTW;
                AddNote(useChinese
                    ? L"咒語完成！你的牌已與怪物原本準備出的牌交換！"
                    : L"The spell is complete! Your card has been exchanged with the monster's chosen card!");
                purpleImpPreparationPending = false;
            }

            // Crystal Ball removes a different, unselected CPU card.
            if (crystalBallActive && cpuHand->Count > 1) {
                crystalBallActive = false;
                List<int>^ candidates = gcnew List<int>();
                for (int i = 0; i < cpuHand->Count; ++i)
                    if (i != cpuIndex) candidates->Add(i);
                int removeIndex = candidates[rng->Next(candidates->Count)];
                CardType removedCard = cpuHand[removeIndex];
                cpuHand->RemoveAt(removeIndex);
                if (removeIndex < cpuIndex) --cpuIndex;
                discardPile->Add(removedCard);
                AddNote(Tr(L"msg.crystal.removed"));
            }

            playerHand->RemoveAt(playerIndex);
            selectedCardIndex = -1;
            cpuHand->RemoveAt(cpuIndex);
            discardPile->Add(playerCard);
            discardPile->Add(cpuCard);
            ++usedDeckCounts[static_cast<int>(playerCard)];
            ++usedDeckCounts[static_cast<int>(cpuCard)];
            usedCardHistory->Add(gcnew array<int>{ roundNumber, 1, static_cast<int>(playerCard) });
            usedCardHistory->Add(gcnew array<int>{ roundNumber, 0, static_cast<int>(cpuCard) });

            ShowCardImage(playerCardDisplay, playerCard);
            ShowCardImage(cpuCardDisplay, cpuCard);

            int outcome = CompareCards(playerCard, cpuCard);
            playerHistory[static_cast<int>(playerCard)]++;
            int redImpExtraDamage = enemyAbilityLogic->OnRoundResolved(outcome);
            int crossbowExtraDamage = enemyAbilityLogic->GetEnemyWinBonusDamage(cpuCard, outcome);

            if (outcome == 0) {
                resultLabel->Text = Tr(L"ui.tie");
                resultLabel->ForeColor = gold;
                if (enemyAbilityLogic->DealsDamageOnTie()) {
                    int dealt = ApplyDamage(true, 1);
                    AddNote(String::Format(L"{0} dealt {1} damage on the tie.", currentEnemy->DisplayName, dealt));
                }
            }
            else if (outcome > 0) {
                int damage = (1 + playerBonusDamage) *
                    enemyAbilityLogic->GetPlayerDamageMultiplier(playerCard);
                int dealt = ApplyDamage(false, damage);
                resultLabel->Text = String::Format(Tr(L"ui.round.win"), dealt);
                resultLabel->ForeColor = Color::FromArgb(128, 218, 160);
                if (redImpExtraDamage > 0) {
                    int retaliation = ApplyDamage(true, redImpExtraDamage);
                    AddNote(String::Format(L"Red Imp's rage dealt {0} extra damage.", retaliation));
                }
            }
            else {
                int damage = 1 + cpuBonusDamage + crossbowExtraDamage;
                int dealt = ApplyDamage(true, damage);
                resultLabel->Text = String::Format(Tr(L"ui.round.lose"), dealt);
                resultLabel->ForeColor = Color::FromArgb(241, 115, 126);
            }
            // Bonus damage only lasts for the round it was armed in.
            playerBonusDamage = cpuBonusDamage = 0;

            ++roundNumber;
            playerUsedItemThisRound = false;
            crystalBallActive = false;

            if (playerHp <= 0 || cpuHp <= 0) {
                gameOver = true;
                resultLabel->Text = cpuHp <= 0 ? Tr(L"ui.victory.line") : Tr(L"ui.defeat.line");
                resultLabel->ForeColor = gold;
                statusLabel->Text = roundNote;

                // Summoned enemies continue the same encounter. Preserve the player's
                // remaining run HP, but reset the board and battle-local state.
                if (cpuHp <= 0 && playerHp > 0) {
                    CardDuel::EnemyData^ summoned = enemyAbilityLogic->GetDeathSpawn();
                    if (summoned != nullptr) {
                        runHp = playerHp;
                        currentEnemy = summoned;
                        enemyAbilityLogic->BeginBattle(currentEnemy);
                        enemySpriteIndex = currentEnemy->SpriteIndex;
                        Bitmap^ summonedImage = GetEnemyImage(currentEnemy);
                        if (summonedImage != nullptr) cpuEnemyDisplay->Image = summonedImage;
                        StartNewGame();
                        ResetBoardDisplay();
                        return;
                    }
                }
                if (cpuHp <= 0 && currentNode != nullptr && currentNode->Type == CardDuel::MapNodeType::Boss)
                    bossVictoryAwaitingAdvance = true;
                ShowEndGameScreen();
            }
            else {
                if (playerHand->Count == 0 || cpuHand->Count == 0)
                    RedealIfNeeded();
                statusLabel->Text = roundNote;
            }
            roundAwaitingContinue = !gameOver;
            UpdateInterface();
        }

int Form1::ApplyDamage(bool toPlayer, int damage) {
            if (toPlayer) {
                if (playerShield > 0) {
                    --playerShield;
                    AddNote(String::Format(Tr(L"log.shield"), Tr(L"ui.player")));
                    return 0;
                }
                playerHp = Math::Max(0, playerHp - damage);
            }
            else {
                if (enemyAbilityLogic->TryBlockEnemyDamage()) {
                    AddNote(L"Blue Slime blocked the first damage it received!");
                    return 0;
                }
                if (cpuShield > 0) {
                    --cpuShield;
                    AddNote(String::Format(Tr(L"log.shield"), Tr(L"ui.cpu")));
                    return 0;
                }
                cpuHp = Math::Max(0, cpuHp - damage);
            }
            return damage;
        }

int Form1::ChooseCpuCard() {
            return CardDuel::CpuAi::ChooseCard(difficulty, cpuHand, discardPile, playerHistory, deckTotals, rng);
        }

void Form1::RedealIfNeeded() {
            if (playerHand->Count != 0 && cpuHand->Count != 0) return;
            for each (CardType card in playerHand) discardPile->Add(card);
            for each (CardType card in cpuHand) discardPile->Add(card);
            playerHand->Clear(); cpuHand->Clear();
            if (discardPile->Count == 0) return;
            Shuffle(discardPile);
            // With an odd number of cards, randomly decide who gets the extra one.
            int half = discardPile->Count / 2;
            int playerCount = half + ((discardPile->Count % 2 == 1 && rng->Next(2) == 0) ? 1 : 0);
            for (int i = 0; i < discardPile->Count; ++i)
                (i < playerCount ? playerHand : cpuHand)->Add(discardPile[i]);
            discardPile->Clear();
            Array::Clear(usedDeckCounts, 0, usedDeckCounts->Length);
            // Keep the history so the last round stays visible; just mark the redeal.
            usedCardHistory->Add(gcnew array<int>{ 0, -1, -1 });
            AddNote(Tr(L"log.redeal"));
        }
}
