#pragma once
// Data/Strings.h
// Centralised, language-aware UI text. Game logic must NOT depend on these strings;
// logic uses enums / keys, UI calls Strings::Get(key) when it needs display text.

namespace CardDuel
{
    public enum class Language
    {
        ZhTW,
        En
    };

    public ref class Strings abstract sealed
    {
    public:
        // Switch language. After calling this, the UI should refresh (e.g. UpdateInterface()).
        static void SetLanguage(Language lang);
        static Language GetLanguage();

        // Look up a key in the current language.
        // Fallback order: current language -> English -> the key itself (so missing text is easy to spot).
        static System::String^ Get(System::String^ key);

        // Same as Get, then String::Format, e.g. Format("log.damage", "CPU", 1)
        // with the table entry "{0} loses {1} HP".
        static System::String^ Format(System::String^ key, ... array<System::Object^>^ args);

    private:
        static void EnsureInit();
        static void Add(System::String^ key, System::String^ zhTW, System::String^ en);

        // C++/CLI: static members of managed types must be initialised inside the class.
        static Language current = Language::ZhTW;
        static System::Collections::Generic::Dictionary<System::String^, System::String^>^ tableZhTW = nullptr;
        static System::Collections::Generic::Dictionary<System::String^, System::String^>^ tableEn = nullptr;
    };
}
