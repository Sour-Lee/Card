#pragma once
// UI/StsControls.h
// Owner-drawn controls with a Slay the Spire 2 flavour: dark ornate panels with
// gold trim, gradient rounded buttons, and "bare" card buttons that lift on hover.
// Presentation only - no game rules in here.

namespace CardDuel
{
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;

    public ref class StsDraw abstract sealed
    {
    public:
        static Color Scale(Color c, float f)
        {
            return Color::FromArgb(c.A,
                Math::Min(255, (int)(c.R * f)),
                Math::Min(255, (int)(c.G * f)),
                Math::Min(255, (int)(c.B * f)));
        }

        static GraphicsPath^ RoundRect(RectangleF r, float radius)
        {
            float d = radius * 2.0f;
            if (d > r.Width) d = r.Width;
            if (d > r.Height) d = r.Height;
            if (d < 2.0f) d = 2.0f;
            GraphicsPath^ p = gcnew GraphicsPath();
            p->AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
            p->AddArc(r.Right - d, r.Y, d, d, 270.0f, 90.0f);
            p->AddArc(r.Right - d, r.Bottom - d, d, d, 0.0f, 90.0f);
            p->AddArc(r.X, r.Bottom - d, d, d, 90.0f, 90.0f);
            p->CloseFigure();
            return p;
        }
    };

    // ----------------------------------------------------------------------
    // Button: gradient rounded rectangle, or (Bare) just an image that lifts on hover.
    // Use Fill instead of BackColor (BackColor stays transparent).
    // ----------------------------------------------------------------------
    public ref class StsButton : public Button
    {
    private:
        bool hover;
        bool down;

        void DrawBagGlyph(Graphics^ g, int cx, int cy, Color c)
        {
            Pen^ pen = gcnew Pen(c, 2.5f);
            SolidBrush^ fill = gcnew SolidBrush(Color::FromArgb(90, 60, 40));
            Rectangle bag(cx - 12, cy - 8, 24, 21);
            g->FillRectangle(fill, bag);
            g->DrawRectangle(pen, bag);
            g->DrawArc(pen, cx - 7, cy - 17, 14, 17, 180, 180);
            g->DrawLine(pen, cx - 4, cy - 1, cx + 4, cy - 1);
            delete pen;
            delete fill;
        }

        void PaintBare(Graphics^ g, bool lit)
        {
            System::Drawing::Image^ img = this->Image;
            if (img != nullptr) {
                int iw = img->Width, ih = img->Height;
                int x = (Width - iw) / 2;
                int y = Height - ih - (lit ? 14 : 2);
                if (lit) {
                    GraphicsPath^ gp = StsDraw::RoundRect(
                        RectangleF((float)x - 3.0f, (float)y - 3.0f, (float)iw + 6.0f, (float)ih + 6.0f), 8.0f);
                    Pen^ glow = gcnew Pen(Accent, 3.0f);
                    g->DrawPath(glow, gp);
                    delete glow;
                    delete gp;
                }
                g->DrawImage(img, x, y, iw, ih);
                if (!Enabled) {
                    SolidBrush^ dim = gcnew SolidBrush(Color::FromArgb(110, 12, 8, 14));
                    g->FillRectangle(dim, x, y, iw, ih);
                    delete dim;
                }
            }
            else {
                RectangleF r(8.0f, 14.0f, (float)Width - 18.0f, (float)Height - 20.0f);
                GraphicsPath^ gp = StsDraw::RoundRect(r, 8.0f);
                SolidBrush^ fb = gcnew SolidBrush(Enabled ? Fill : Color::FromArgb(52, 50, 55));
                g->FillPath(fb, gp);
                Pen^ pen = gcnew Pen(lit ? StsDraw::Scale(Accent, 1.2f) : Accent, 2.0f);
                g->DrawPath(pen, gp);
                StringFormat^ sf = gcnew StringFormat();
                sf->Alignment = StringAlignment::Center;
                sf->LineAlignment = StringAlignment::Center;
                SolidBrush^ tb = gcnew SolidBrush(ForeColor);
                g->DrawString(this->Text, this->Font, tb, r, sf);
                delete tb; delete sf; delete pen; delete fb; delete gp;
            }
        }

    public:
        property Color Fill;
        property Color Accent;
        property bool Bare;
        property bool BagFallback;

        StsButton()
        {
            hover = false;
            down = false;
            Fill = Color::FromArgb(67, 39, 39);
            Accent = Color::FromArgb(226, 177, 112);
            Bare = false;
            BagFallback = false;
            this->SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint |
                ControlStyles::OptimizedDoubleBuffer | ControlStyles::ResizeRedraw |
                ControlStyles::SupportsTransparentBackColor, true);
            this->BackColor = Color::Transparent;
        }

    protected:
        virtual void OnMouseEnter(EventArgs^ e) override { hover = true; Invalidate(); Button::OnMouseEnter(e); }
        virtual void OnMouseLeave(EventArgs^ e) override { hover = false; down = false; Invalidate(); Button::OnMouseLeave(e); }
        virtual void OnMouseDown(MouseEventArgs^ e) override { down = true; Invalidate(); Button::OnMouseDown(e); }
        virtual void OnMouseUp(MouseEventArgs^ e) override { down = false; Invalidate(); Button::OnMouseUp(e); }
        virtual void OnVisibleChanged(EventArgs^ e) override { hover = false; down = false; Button::OnVisibleChanged(e); }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            if (Bare) Button::OnPaintBackground(e);
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->PixelOffsetMode = PixelOffsetMode::Half;
            bool lit = Enabled && hover;
            if (Bare) { PaintBare(g, lit); return; }

            Color fill = Enabled ? Fill : Color::FromArgb(52, 50, 55);
            float k = (Enabled && down) ? 0.82f : (lit ? 1.15f : 1.0f);
            RectangleF r(1.0f, 1.0f, (float)Width - 3.0f, (float)Height - 3.0f);
            GraphicsPath^ path = StsDraw::RoundRect(r, 8.0f);
            LinearGradientBrush^ br = gcnew LinearGradientBrush(r,
                StsDraw::Scale(fill, 1.22f * k), StsDraw::Scale(fill, 0.80f * k), LinearGradientMode::Vertical);
            g->FillPath(br, path);
            delete br;

            Color edge = Enabled ? (lit ? StsDraw::Scale(Accent, 1.2f) : Accent) : Color::FromArgb(88, 86, 92);
            Pen^ pen = gcnew Pen(edge, 2.0f);
            g->DrawPath(pen, path);
            delete pen;
            Pen^ hi = gcnew Pen(Color::FromArgb(60, 255, 255, 255), 1.0f);
            g->DrawLine(hi, 9.0f, 3.0f, (float)Width - 10.0f, 3.0f);
            delete hi;
            delete path;

            Color fore = Enabled ? ForeColor : Color::FromArgb(130, 128, 136);
            RectangleF tr(6.0f, 0.0f, (float)Width - 12.0f, (float)Height);
            System::Drawing::Image^ img = this->Image;
            if (img != nullptr) {
                int iw = img->Width, ih = img->Height;
                if (String::IsNullOrEmpty(this->Text)) {
                    g->DrawImage(img, (Width - iw) / 2, (Height - ih) / 2, iw, ih);
                    if (!Enabled) {
                        SolidBrush^ dim = gcnew SolidBrush(Color::FromArgb(110, 30, 30, 34));
                        g->FillRectangle(dim, (Width - iw) / 2, (Height - ih) / 2, iw, ih);
                        delete dim;
                    }
                }
                else {
                    g->DrawImage(img, 8, (Height - ih) / 2, iw, ih);
                    if (!Enabled) {
                        SolidBrush^ dim = gcnew SolidBrush(Color::FromArgb(110, 30, 30, 34));
                        g->FillRectangle(dim, 8, (Height - ih) / 2, iw, ih);
                        delete dim;
                    }
                    tr = RectangleF((float)(iw + 14), 0.0f, (float)(Width - iw - 20), (float)Height);
                }
            }
            else if (BagFallback) {
                DrawBagGlyph(g, Width / 2, Height / 2, fore);
            }

            if (!String::IsNullOrEmpty(this->Text)) {
                StringFormat^ sf = gcnew StringFormat();
                sf->Alignment = (img != nullptr && this->TextAlign == ContentAlignment::MiddleLeft)
                    ? StringAlignment::Near : StringAlignment::Center;
                sf->LineAlignment = StringAlignment::Center;
                sf->Trimming = StringTrimming::EllipsisCharacter;
                SolidBrush^ shadow = gcnew SolidBrush(Color::FromArgb(120, 0, 0, 0));
                g->DrawString(this->Text, this->Font, shadow,
                    RectangleF(tr.X + 1.0f, tr.Y + 1.0f, tr.Width, tr.Height), sf);
                SolidBrush^ tb = gcnew SolidBrush(fore);
                g->DrawString(this->Text, this->Font, tb, tr, sf);
                delete tb; delete shadow; delete sf;
            }
        }
    };

    // ----------------------------------------------------------------------
    // Panel: dark gradient body, dark outer rim, gold trim, inner hairline, corner studs.
    // Use Fill instead of BackColor (BackColor stays transparent so rounded corners blend in).
    // ----------------------------------------------------------------------
    public ref class StsPanel : public Panel
    {
    public:
        property Color Fill;
        property Color Accent;
        property float Radius;
        property bool Studs;

        StsPanel()
        {
            Fill = Color::FromArgb(250, 48, 29, 31);
            Accent = Color::FromArgb(226, 177, 112);
            Radius = 10.0f;
            Studs = true;
            this->SetStyle(ControlStyles::SupportsTransparentBackColor, true);
            this->DoubleBuffered = true;
            this->ResizeRedraw = true;
            this->BackColor = Color::Transparent;
        }

    protected:
        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            float rad = Math::Max(4.0f, Radius);
            RectangleF r(2.5f, 2.5f, (float)Width - 6.0f, (float)Height - 6.0f);

            GraphicsPath^ body = StsDraw::RoundRect(r, rad);
            LinearGradientBrush^ br = gcnew LinearGradientBrush(r,
                StsDraw::Scale(Fill, 1.18f), StsDraw::Scale(Fill, 0.82f), LinearGradientMode::Vertical);
            g->FillPath(br, body);
            delete br;

            Pen^ rim = gcnew Pen(Color::FromArgb(210, 10, 6, 8), 5.0f);
            g->DrawPath(rim, body);
            delete rim;
            delete body;

            GraphicsPath^ trim = StsDraw::RoundRect(r, rad);
            Pen^ gold = gcnew Pen(Accent, 2.0f);
            g->DrawPath(gold, trim);
            delete gold;
            delete trim;

            RectangleF ri(r.X + 6.0f, r.Y + 6.0f, r.Width - 12.0f, r.Height - 12.0f);
            if (ri.Width > 8.0f && ri.Height > 8.0f) {
                GraphicsPath^ inner = StsDraw::RoundRect(ri, Math::Max(3.0f, rad - 4.0f));
                Pen^ hair = gcnew Pen(Color::FromArgb(70, Accent), 1.0f);
                g->DrawPath(hair, inner);
                delete hair;
                delete inner;
            }

            if (Studs && Width > 60 && Height > 60) {
                SolidBrush^ stud = gcnew SolidBrush(StsDraw::Scale(Accent, 0.85f));
                float s = 7.0f, o = 9.0f;
                g->FillEllipse(stud, r.X + o, r.Y + o, s, s);
                g->FillEllipse(stud, r.Right - o - s, r.Y + o, s, s);
                g->FillEllipse(stud, r.X + o, r.Bottom - o - s, s, s);
                g->FillEllipse(stud, r.Right - o - s, r.Bottom - o - s, s, s);
                delete stud;
            }
            Panel::OnPaint(e);
        }
    };
}
