#pragma once
// UI/ComicPanel.h
// Full-screen three-panel comic strip (two small panels over one wide panel). The player reveals
// one panel per click; a click after the last panel raises Finished.
// Used by the intro and by the boss-victory scene. Presentation only: the owner supplies the
// images, captions and texts (so it can re-supply them when the language changes).

namespace CardDuel
{
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;

    public ref class ComicPanel : public Panel
    {
    private:
        literal int PanelCount = 3;
        int revealed;
        System::Drawing::Font^ captionFont;
        float captionFontSize;
        String^ captionFontUsed;
        System::Drawing::Font^ hintFont;
        System::Drawing::Font^ promptFont;

        void EnsureCaptionFont(int h)
        {
            float size = Math::Max(11.0f, (float)h * 0.021f);
            if (captionFont != nullptr && captionFontSize == size &&
                String::Equals(captionFontUsed, this->CaptionFontName))
                return;
            if (captionFont != nullptr) delete captionFont;
            captionFont = gcnew System::Drawing::Font(this->CaptionFontName, size, FontStyle::Bold);
            captionFontSize = size;
            captionFontUsed = this->CaptionFontName;
        }

    public:
        property array<Bitmap^>^ Images;     // not owned; one bitmap per panel
        property array<String^>^ Captions;
        property String^ RevealHint;         // shown in the next unrevealed panel
        property String^ ContinuePrompt;     // shown once every panel is revealed
        property String^ CaptionFontName;
        property bool Active;                // when false the panel just paints black
        property int RevealedCount { int get() { return revealed; } }

        event EventHandler^ Finished;        // click after the last panel was revealed

        ComicPanel()
        {
            Images = nullptr;
            Captions = nullptr;
            RevealHint = L"";
            ContinuePrompt = L"";
            CaptionFontName = L"Consolas";
            Active = true;
            revealed = 0;
            captionFont = nullptr;
            captionFontSize = 0.0f;
            captionFontUsed = nullptr;
            hintFont = gcnew System::Drawing::Font(L"Consolas", 11.0f, FontStyle::Regular);
            promptFont = gcnew System::Drawing::Font(L"Consolas", 10.0f, FontStyle::Bold);
            this->BackColor = Color::Black;
            this->DoubleBuffered = true;
            this->ResizeRedraw = true;
        }

        void Reset()
        {
            revealed = 0;
            Invalidate();
        }

    protected:
        ~ComicPanel()
        {
            if (captionFont != nullptr) delete captionFont;
            if (hintFont != nullptr) delete hintFont;
            if (promptFont != nullptr) delete promptFont;
        }

        virtual void OnMouseClick(MouseEventArgs^ e) override
        {
            Panel::OnMouseClick(e);
            if (!Active) return;
            if (revealed < PanelCount) {
                ++revealed;
                Invalidate();
                return;
            }
            Finished(this, EventArgs::Empty);
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            int w = this->ClientSize.Width;
            int h = this->ClientSize.Height;
            g->Clear(Color::Black);
            if (!Active || w < 100 || h < 100) return;

            // Layout: two small panels above one wide panel.
            int margin = Math::Max(6, Math::Min(w, h) / 100);
            int gap = Math::Max(6, margin);
            int topW = (w - margin * 2 - gap) / 2;
            int topH = (h - margin * 2 - gap) / 2;
            int bottomY = margin + topH + gap;
            int bottomH = h - bottomY - margin;
            array<Rectangle>^ rects = gcnew array<Rectangle>(PanelCount);
            rects[0] = Rectangle(margin, margin, topW, topH);
            rects[1] = Rectangle(margin + topW + gap, margin, topW, topH);
            rects[2] = Rectangle(margin, bottomY, w - margin * 2, bottomH);

            EnsureCaptionFont(h);
            array<Bitmap^>^ images = this->Images;
            array<String^>^ captions = this->Captions;
            String^ hintText = this->RevealHint;
            String^ promptText = this->ContinuePrompt;

            SolidBrush^ white = gcnew SolidBrush(Color::White);
            SolidBrush^ captionShade = gcnew SolidBrush(Color::FromArgb(190, 0, 0, 0));
            Pen^ brightBorder = gcnew Pen(Color::FromArgb(235, 235, 235), 3.0f);
            Pen^ darkBorder = gcnew Pen(Color::FromArgb(65, 65, 72), 3.0f);

            for (int i = 0; i < PanelCount; ++i) {
                Rectangle r = rects[i];
                if (i < revealed) {
                    Bitmap^ scene = (images != nullptr && i < images->Length) ? images[i] : nullptr;
                    if (scene != nullptr) {
                        g->DrawImage(scene, r);
                        String^ caption = L"";
                        if (captions != nullptr && i < captions->Length) caption = captions[i];
                        int captionH = Math::Max(34, r.Height / 7);
                        Rectangle captionRect(r.X, r.Bottom - captionH, r.Width, captionH);
                        g->FillRectangle(captionShade, captionRect);
                        StringFormat^ format = gcnew StringFormat();
                        format->Alignment = StringAlignment::Center;
                        format->LineAlignment = StringAlignment::Center;
                        g->DrawString(caption, captionFont, white,
                            RectangleF((float)captionRect.X + 8, (float)captionRect.Y + 2,
                                (float)captionRect.Width - 16, (float)captionRect.Height - 4), format);
                        delete format;
                    }
                    else {
                        g->FillRectangle(Brushes::MidnightBlue, r);
                        String^ missing = String::Format(L"Missing image #{0}", i + 1);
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
                    // Only the next panel shows a hint, so the others stay hidden.
                    if (i == revealed && hintText != nullptr) {
                        SizeF size = g->MeasureString(hintText, hintFont);
                        g->DrawString(hintText, hintFont, Brushes::DimGray,
                            (float)r.X + (r.Width - size.Width) / 2.0f,
                            (float)r.Y + (r.Height - size.Height) / 2.0f);
                    }
                }
            }

            if (revealed >= PanelCount && promptText != nullptr) {
                SizeF size = g->MeasureString(promptText, promptFont);
                g->DrawString(promptText, promptFont, Brushes::White,
                    (float)w - size.Width - (float)margin - 8.0f,
                    (float)h - size.Height - 4.0f);
            }

            delete darkBorder;
            delete brightBorder;
            delete captionShade;
            delete white;
        }
    };
}
