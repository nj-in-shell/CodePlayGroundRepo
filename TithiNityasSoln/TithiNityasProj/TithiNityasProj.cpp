// tithi_paksha_with_tests.cpp
//
// New in this version:
// - Nitya Devi mapping from table (Shukla–Krishna pair → Devi).
// - Functions: nityaDeviNames(), nityaIndexFor(), nityaDeviFor().
// - Output now shows the Nitya Devi in both human and JSON modes.
// - CLI: --list-nityadevis to print the complete table.
// - Tests: a few extra checks for the Nitya Devi mapping.
//
// Existing features preserved:
// - Modes: 0=InteractiveCE (batch via Stdin; no prompts), 1=Interactive (prompts),
//          2=CmdlineArgs (args), 3=FixedInputs.
// - Flags: --json, --help, --version, --mode, --list-tithis, --no-color,
//          --autocorrect, --show-opposite, --show-prevnext, --test.
// - IAST handling, fuzzy matching, opposite/prev/next, colored tests.
//
// Suggested CE settings:
//   Compiler options: -std=c++20 -O2 -Wall -Wextra -Wpedantic -DMODE=0 -DRUN_TESTS
//   Program arguments: --json
//   Stdin (pairs for batch):
//     Shukla
//     Ekadashi
//     Krishna
//     10
//
// Version:
//
// Example of flags :  --test --version --mode --list-tithis --list-nityadevis --show-opposite with -DMODE=2

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

static constexpr auto APP_NAME = "tithi-paksha";
static constexpr auto APP_VERSION = "1.5.0";


// Platform includes for TTY detection (put near top-level includes)
#if defined(_WIN32)
#define NOMINMAX  // Prevent Windows.h from defining min/max macros
#include <io.h>
#include "windows.h"  // For SetConsoleOutputCP

inline bool stdin_is_tty()
{
    return _isatty(_fileno(stdin)) != 0;
}
#elif defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
inline bool stdin_is_tty()
{
    return ::isatty(fileno(stdin)) != 0;
}
#else
inline bool stdin_is_tty()
{
    return false;
} // conservative default
#endif

// =================== Feature Toggles ===================
#ifdef RUN_TESTS
#  define RUN_TESTS_ENABLED 1
#else
#  define RUN_TESTS_ENABLED 0
#endif

// --------- Modes ---------
enum class Mode
{
    InteractiveCE = 0, Interactive = 1, CmdlineArgs = 2, FixedInputs = 3
};
#ifndef MODE
#  define MODE 2
#endif
constexpr Mode kMode =
    (MODE == 0)
        ? Mode::InteractiveCE
        : (MODE == 1)
        ? Mode::Interactive
        : (MODE == 2)
        ? Mode::CmdlineArgs
        : Mode::FixedInputs;

constexpr std::string_view kFixedPaksha = "Shukla";
constexpr std::string_view kFixedTithi = "Ashtami";

// =================== Color & JSON helpers ===================
struct Flags
{
    bool json = false;
    bool listTithis = false;
    bool listNityas = false;
    bool help = false;
    bool version = false;
    bool showMode = false;
    bool color = true;
    bool autocorrect = false;
    bool showOpposite = false;
    bool showPrevNext = false;
    // NEW:
    bool noHeader = false; // suppress banners/headers in human output (CI-friendly)
};

struct Colors
{
    std::string reset, green, red, yellow, cyan, bold;
};

Colors makeColors(bool enable)
{
    if (!enable) return {};
    return {"\x1b[0m", "\x1b[32m", "\x1b[31m", "\x1b[33m", "\x1b[36m", "\x1b[1m"};
}

std::string json_escape(std::string_view s)
{
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s)
    {
        switch (c)
        {
        case '\\': out += "\\\\";
            break;
        case '"': out += "\\\"";
            break;
        case '\n': out += "\\n";
            break;
        case '\r': out += "\\r";
            break;
        case '\t': out += "\\t";
            break;
        default:
            if (static_cast<unsigned char>(c) < 0x20)
            {
                char buf[7];
                std::snprintf(buf, sizeof(buf), "\\u%04x", c & 0xFF);
                out += buf;
            }
            else out += c;
        }
    }
    return out;
}

const char* modeName(Mode m)
{
    switch (m)
    {
    case Mode::InteractiveCE: return "InteractiveCE (batch via stdin, no prompts)";
    case Mode::Interactive: return "Interactive (prompted)";
    case Mode::CmdlineArgs: return "CmdlineArgs (argc/argv)";
    case Mode::FixedInputs: return "FixedInputs (constants)";
    }
    return "Unknown";
}


// =================== Domain Model ===================
enum class Paksha : std::uint8_t
{
    Shukla, Krishna
};

struct TithiResult
{
    int number;
    std::string canonicalName;
};

struct ParseDiag
{
    std::optional<std::string> suggestion;
    std::optional<std::string> hint;
};

// =================== String/Unicode utils ===================
std::string decompose_IAST(std::string_view in)
{
    static const std::pair<const char*, const char*> map[] = {
        {"Ā", "A"}, {"ā", "a"}, {"Ī", "I"}, {"ī", "i"}, {"Ū", "U"}, {"ū", "u"},
        {"Ṛ", "R"}, {"ṛ", "r"}, {"Ṅ", "N"}, {"ṅ", "n"}, {"Ñ", "N"}, {"ñ", "n"},
        {"Ṭ", "T"}, {"ṭ", "t"}, {"Ḍ", "D"}, {"ḍ", "d"}, {"ṇ", "n"}, {"Ṇ", "N"},
        {"Ḷ", "L"}, {"ḷ", "l"},
        {"Ś", "Sh"}, {"ś", "sh"}, {"Ṣ", "Sh"}, {"ṣ", "sh"},
        {"ṃ", "m"}, {"ṁ", "m"}, {"ḥ", "h"},
        {"–", "-"}, {"—", "-"}, {"‑", "-"}
    };
    std::string s(in);
    for (auto [from, to] : map)
    {
        size_t pos = 0;
        while ((pos = s.find(from, pos)) != std::string::npos)
        {
            s.replace(pos, std::char_traits<char>::length(from), to);
            pos += std::char_traits<char>::length(to);
        }
    }
    return s;
}

std::string normalize_ascii(std::string_view in)
{
    std::string pre = decompose_IAST(in);
    std::string out;
    out.reserve(pre.size());
    for (unsigned char ch : pre) if (std::isalnum(ch)) out.push_back(static_cast<char>(std::tolower(ch)));
    return out;
}

bool is_blank(std::string_view s)
{
    return std::all_of(s.begin(), s.end(), [](unsigned char c) { return std::isspace(c); });
}

std::optional<std::string> getline_opt(std::istream& in)
{
    std::string line;
    if (!std::getline(in, line)) return std::nullopt;
    return line;
}

std::optional<std::string> next_nonblank_line(std::istream& in)
{
    while (true)
    {
        auto l = getline_opt(in);
        if (!l)return std::nullopt;
        if (!is_blank(*l)) return l;
    }
}

// =================== Levenshtein (fuzzy) ===================
int levenshtein(std::string_view a, std::string_view b)
{
    const size_t n = a.size(), m = b.size();
    if (!n) return static_cast<int>(m);
    if (!m) return static_cast<int>(n);
    std::vector<int> prev(m + 1), cur(m + 1);
    for (size_t j = 0; j <= m; ++j) prev[j] = static_cast<int>(j);
    for (size_t i = 1; i <= n; ++i)
    {
        cur[0] = static_cast<int>(i);
        for (size_t j = 1; j <= m; ++j)
        {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            cur[j] = std::min({prev[j] + 1, cur[j - 1] + 1, prev[j - 1] + cost});
        }
        std::swap(prev, cur);
    }
    return prev[m];
}

// =================== Canonical tithis & synonyms ===================
const std::vector<std::string>& canonicalTithiNames1to14()
{
    static const std::vector<std::string> names = {
        "Pratipada", "Dwitiya", "Tritiya", "Chaturthi", "Panchami", "Shashthi", "Saptami",
        "Ashtami", "Navami", "Dashami", "Ekadashi", "Dwadashi", "Trayodashi", "Chaturdashi"
    };
    return names;
}

const std::unordered_map<std::string, int>& tithiBaseSynonyms()
{
    static const std::unordered_map<std::string, int> map = {
        {"pratipada", 1}, {"prathama", 1}, {"pratham", 1}, {"prathamai", 1},
        {"dwitiya", 2}, {"dvitiya", 2}, {"dwithiya", 2}, {"dooj", 2}, {"dutiya", 2}, {"dwiteeya", 2},
        {"tritiya", 3}, {"trutya", 3}, {"teej", 3},
        {"chaturthi", 4}, {"chauth", 4}, {"ganeshchaturthi", 4},
        {"panchami", 5}, {"panchmi", 5},
        {"shashthi", 6}, {"shashti", 6}, {"sashti", 6}, {"shasti", 6},
        {"saptami", 7},
        {"ashtami", 8}, {"ashtmi", 8},
        {"navami", 9},
        {"dashami", 10}, {"dasami", 10}, {"vijayadashami", 10}, {"dussehra", 10},
        {"ekadashi", 11}, {"ekadasi", 11}, {"ekadashee", 11},
        {"dwadashi", 12}, {"dvadashi", 12}, {"dwadasi", 12}, {"dvadasi", 12},
        {"trayodashi", 13}, {"tryodashi", 13}, {"trayodasi", 13}, {"dhanteras", 13},
        {"chaturdashi", 14}, {"chaturdasi", 14}, {"narakachaturdashi", 14}, {"kali-chaudash", 14}
    };
    return map;
}

const std::vector<std::string>& shukla15Synonyms()
{
    static const std::vector<std::string> s = {
        "purnima", "poornima", "pournami", "pournima", "pornima", "pouranmi", "pournmi"
    };
    return s;
}

const std::vector<std::string>& krishna15Synonyms()
{
    static const std::vector<std::string> s = {"amavasya", "amavas", "amavasai", "amavasi", "amabasya"};
    return s;
}

std::vector<std::pair<std::string, int>> allTithiTokens()
{
    std::vector<std::pair<std::string, int>> v;
    for (auto& kv : tithiBaseSynonyms()) v.emplace_back(kv.first, kv.second);
    for (auto& s : shukla15Synonyms()) v.emplace_back(s, 15);
    for (auto& s : krishna15Synonyms()) v.emplace_back(s, 15);
    const auto& canon = canonicalTithiNames1to14();
    for (int i = 1; i <= 14; ++i) v.emplace_back(normalize_ascii(canon[i - 1]), i);
    return v;
}

// =================== Parsing ===================
std::optional<Paksha> parsePaksha(std::string_view input)
{
    const std::string norm = normalize_ascii(input);
    static const std::unordered_map<std::string, Paksha> map = {
        {"shukla", Paksha::Shukla}, {"sukla", Paksha::Shukla},
        {"krishna", Paksha::Krishna}, {"krisna", Paksha::Krishna},
        {"krushna", Paksha::Krishna}, {"krsna", Paksha::Krishna}
    };
    if (auto it = map.find(norm); it != map.end()) return it->second;
    return std::nullopt;
}

std::optional<int> tryParseNumericTithi(std::string_view input)
{
    const std::string norm = normalize_ascii(input);
    std::string digits;
    for (char c : norm) if (std::isdigit(static_cast<unsigned char>(c))) digits.push_back(c);
    if (digits.empty()) return std::nullopt;
    try
    {
        int n = std::stoi(digits);
        if (n >= 1 && n <= 15) return n;
    }
    catch (...)
    {
    }
    return std::nullopt;
}

std::optional<TithiResult> parseTithi(std::string_view input, Paksha paksha,
                                      std::string& error, ParseDiag* diag = nullptr)
{
    if (auto asNum = tryParseNumericTithi(input))
    {
        int n = *asNum;
        if (n >= 1 && n <= 14) return TithiResult{n, canonicalTithiNames1to14()[n - 1]};
        return (paksha == Paksha::Shukla) ? TithiResult{15, "Purnima"} : TithiResult{15, "Amavasya"};
    }
    const std::string norm = normalize_ascii(input);
    if (auto it = tithiBaseSynonyms().find(norm); it != tithiBaseSynonyms().end())
    {
        int n = it->second;
        return TithiResult{n, canonicalTithiNames1to14()[n - 1]};
    }
    if (std::find(shukla15Synonyms().begin(), shukla15Synonyms().end(), norm) != shukla15Synonyms().end())
    {
        if (paksha == Paksha::Krishna)
        {
            error = "\"Purnima\" corresponds to the 15th of Shukla Paksha (waxing), not Krishna (waning).";
            if (diag) diag->hint = "Hint: For Krishna 15, use \"Amavasya\".";
            return std::nullopt;
        }
        return TithiResult{15, "Purnima"};
    }
    if (std::find(krishna15Synonyms().begin(), krishna15Synonyms().end(), norm) != krishna15Synonyms().end())
    {
        if (paksha == Paksha::Shukla)
        {
            error = "\"Amavasya\" corresponds to the 15th of Krishna Paksha (waning), not Shukla (waxing).";
            if (diag) diag->hint = "Hint: For Shukla 15, use \"Purnima\".";
            return std::nullopt;
        }
        return TithiResult{15, "Amavasya"};
    }
    // Fuzzy
    int best = 1e9;
    std::string bestTok;
    int bestNum = -1;
    for (auto& [tok, num] : allTithiTokens())
    {
        int d = levenshtein(norm, tok);
        if (d < best)
        {
            best = d;
            bestTok = tok;
            bestNum = num;
        }
    }
    if (best <= 2)
    {
        std::string canonical = (bestNum >= 1 && bestNum <= 14)
                                    ? canonicalTithiNames1to14()[bestNum - 1]
                                    : (paksha == Paksha::Shukla ? "Purnima" : "Amavasya");
        if (diag) diag->suggestion = "Did you mean \"" + canonical + "\"?";
    }
    error = "Unrecognized tithi. Use names like Pratipada/Ashtami/Ekadashi or Purnima/Amavasya, or a number 1–15.";
    return std::nullopt;
}

std::string toString(Paksha p)
{
    return (p == Paksha::Shukla) ? "Shukla (Waxing)" : "Krishna (Waning)";
}

// =================== Behavioral helpers (opposite/prev/next) ===================
int opposite_day(int n)
{
    return 16 - n;
}

Paksha toggle(Paksha p)
{
    return (p == Paksha::Shukla) ? Paksha::Krishna : Paksha::Shukla;
}

TithiResult canonical_for(Paksha p, int n)
{
    return (n >= 1 && n <= 14)
               ? TithiResult{n, canonicalTithiNames1to14()[n - 1]}
               : (p == Paksha::Shukla ? TithiResult{15, "Purnima"} : TithiResult{15, "Amavasya"});
}

TithiResult next_tithi(Paksha p, int n, Paksha& outPaksha)
{
    if (n < 15)
    {
        outPaksha = p;
        return canonical_for(p, n + 1);
    }
    outPaksha = toggle(p);
    return canonical_for(outPaksha, 1);
}

TithiResult prev_tithi(Paksha p, int n, Paksha& outPaksha)
{
    if (n > 1)
    {
        outPaksha = p;
        return canonical_for(p, n - 1);
    }
    outPaksha = toggle(p);
    return canonical_for(outPaksha, 15);
}

// =================== Nitya Devi mapping ===================
struct NityaDeviInfo
{
    int index; // 1..15 according to the table order
    std::string name; // e.g., "Sri Kameswari Nityadevi"
    int shuklaTithi; // equals index
    int krishnaTithi; // equals 16 - index
};

const std::vector<std::string>& nityaDeviNames()
{
    static const std::vector<std::string> names = {
        "Sri Kameswari Nityadevi", // 1–15
        "Sri Bhagamalinee Nityadevi", // 2–14
        "Sri Nityaklinna Nityadevi", // 3–13
        "Sri Bherunda Nityadevi", // 4–12
        "Sri Vahnivasinee Nityadevi", // 5–11
        "Sri Vajreshwaree Nityadevi", // 6–10
        "Sri Shivadootee (Shiva Dooti) Nityadevi", // 7–9
        "Sri Twarita Nityadevi", // 8–8
        "Sri Kulasundaree Nityadevi", // 9–7
        "Sri Nitya Nityadevi", // 10–6
        "Sri Neelapataka Nityadevi", // 11–5
        "Sri Vijaya Nitya Nityadevi", // 12–4
        "Sri Sarvamangala Nityadevi", // 13–3
        "Sri Jvalamalini Nityadevi", // 14–2
        "Sri Chitra Nityadevi" // 15–1
    };
    return names;
}

// Given paksha & tithi number (1..15), compute the table index (1..15).
int nityaIndexFor(Paksha p, int tithiNumber)
{
    return (p == Paksha::Shukla) ? tithiNumber : (16 - tithiNumber);
}

NityaDeviInfo nityaDeviFor(Paksha p, int tithiNumber)
{
    int idx = nityaIndexFor(p, tithiNumber);
    const auto& names = nityaDeviNames();
    if (idx < 1 || idx > 15) idx = std::clamp(idx, 1, 15);
    return NityaDeviInfo{idx, names[idx - 1], idx, 16 - idx};
}

// =================== Core Processor ===================
struct OneResult
{
    Paksha paksha;
    std::string pakshaInput;
    std::string tithiInput;
    std::optional<TithiResult> tithi;
    std::optional<std::string> error;
    ParseDiag diag;
    std::optional<NityaDeviInfo> nitya; // ← new
};

OneResult computeOne(std::string_view pakshaInput,
                     std::string_view tithiInput,
                     bool autocorrect)
{
    OneResult r;
    r.pakshaInput = std::string(pakshaInput);
    r.tithiInput = std::string(tithiInput);
    auto pakshaOpt = parsePaksha(pakshaInput);
    if (!pakshaOpt)
    {
        r.error = "Invalid Paksha. Use \"Shukla\" (Sukla) or \"Krishna\" (Krushna).";
        return r;
    }
    r.paksha = *pakshaOpt;

    std::string error;
    ParseDiag diag;
    auto t = parseTithi(tithiInput, r.paksha, error, &diag);
    if (!t)
    {
        if (autocorrect && diag.suggestion)
        {
            // Pull canonical term from suggestion and retry.
            auto b = diag.suggestion->find("\""), e = diag.suggestion->find("\"", b + 1);
            if (b != std::string::npos && e != std::string::npos && e > b + 1)
            {
                std::string suggested = diag.suggestion->substr(b + 1, e - (b + 1));
                std::string err2;
                ParseDiag d2;
                auto t2 = parseTithi(suggested, r.paksha, err2, &d2);
                if (t2)
                {
                    r.tithi = t2;
                    r.diag = d2;
                    r.nitya = nityaDeviFor(r.paksha, r.tithi->number);
                    return r;
                }
            }
        }
        r.error = error;
        r.diag = diag;
        return r;
    }

    r.tithi = t;
    r.diag = diag;
    r.nitya = nityaDeviFor(r.paksha, r.tithi->number);
    return r;
}

// =================== Printers ===================
void printModeBanner(std::ostream& out, const Colors& c)
{
    out << c.bold << "[" << APP_NAME << "] Mode: " << modeName(kMode) << c.reset << "\n";
}

// Helper: show header only in human mode unless explicitly suppressed.
inline bool shouldShowHeader(const Flags& f)
{
    // No headers in JSON; allow suppressing human headers via --no-header.
    return !f.json && !f.noHeader;
}

void printOneHuman(const OneResult& r, std::ostream& out,
                   const Colors& c, const Flags& f)
{
    if (shouldShowHeader(f))
    {
        printModeBanner(out, c);
    }

    if (r.error)
    {
        out << c.red << "Error: " << *r.error << c.reset << "\n";
        if (r.diag.hint) out << c.yellow << *r.diag.hint << c.reset << "\n";
        if (r.diag.suggestion) out << c.cyan << *r.diag.suggestion << c.reset << "\n";
        return;
    }
    out << "Paksha : " << toString(r.paksha) << "\n";
    out << "Tithi  : " << r.tithi->number << " (" << r.tithi->canonicalName << ")\n";
    if (r.nitya)
    {
        out << "Nitya  : [" << r.nitya->index << "] " << r.nitya->name
            << "  (Shukla " << r.nitya->shuklaTithi << " – Krishna " << r.nitya->krishnaTithi << ")\n";
    }
    if (f.showOpposite)
    {
        int opp = opposite_day(r.tithi->number);
        auto oppRes = canonical_for(r.paksha, opp);
        out << "Opposite day (1↔15): " << opp << " (" << oppRes.canonicalName << ")\n";
    }
    if (f.showPrevNext)
    {
        Paksha pn;
        auto next = next_tithi(r.paksha, r.tithi->number, pn);
        Paksha pp;
        auto prev = prev_tithi(r.paksha, r.tithi->number, pp);
        out << "Previous: " << prev.number << " (" << prev.canonicalName << "), Paksha=" << toString(pp) << "\n";
        out << "Next    : " << next.number << " (" << next.canonicalName << "), Paksha=" << toString(pn) << "\n";
    }
}

void printOneJSON(const OneResult& r, std::ostream& out, const Flags& f)
{
    out << "{";
    out << "\"app\":\"" << APP_NAME << "\","
        << "\"version\":\"" << APP_VERSION << "\","
        << "\"mode\":\"" << modeName(kMode) << "\","
        << "\"paksha_input\":\"" << json_escape(r.pakshaInput) << "\","
        << "\"tithi_input\":\"" << json_escape(r.tithiInput) << "\",";
    if (r.error)
    {
        out << "\"ok\":false,"
            << "\"error\":\"" << json_escape(*r.error) << "\"";
        if (r.diag.hint) out << ",\"hint\":\"" << json_escape(*r.diag.hint) << "\"";
        if (r.diag.suggestion) out << ",\"suggestion\":\"" << json_escape(*r.diag.suggestion) << "\"";
    }
    else
    {
        out << "\"ok\":true,"
            << "\"paksha\":\"" << json_escape(toString(r.paksha)) << "\","
            << "\"tithi_number\":" << r.tithi->number << ","
            << "\"tithi_name\":\"" << json_escape(r.tithi->canonicalName) << "\"";
        if (r.nitya)
        {
            out << ",\"nitya\":{\"index\":" << r.nitya->index
                << ",\"name\":\"" << json_escape(r.nitya->name) << "\""
                << ",\"pair\":{\"shukla\":" << r.nitya->shuklaTithi
                << ",\"krishna\":" << r.nitya->krishnaTithi << "}}";
        }
        if (f.showOpposite)
        {
            int opp = opposite_day(r.tithi->number);
            auto oppRes = canonical_for(r.paksha, opp);
            out << ",\"opposite\":{\"number\":" << opp
                << ",\"name\":\"" << json_escape(oppRes.canonicalName) << "\"}";
        }
        if (f.showPrevNext)
        {
            Paksha pn;
            auto next = next_tithi(r.paksha, r.tithi->number, pn);
            Paksha pp;
            auto prev = prev_tithi(r.paksha, r.tithi->number, pp);
            out << ",\"previous\":{\"number\":" << prev.number << ",\"name\":\"" << json_escape(prev.canonicalName)
                << "\",\"paksha\":\"" << json_escape(toString(pp)) << "\"}";
            out << ",\"next\":{\"number\":" << next.number << ",\"name\":\"" << json_escape(next.canonicalName)
                << "\",\"paksha\":\"" << json_escape(toString(pn)) << "\"}";
        }
    }
    out << "}\n";
}

// =================== CLI helpers & Mode runners ===================
Flags parseFlags(int argc, char** argv, std::vector<std::string>& positionals)
{
    Flags f;
    for (int i = 1; i < argc; ++i)
    {
        std::string_view a(argv[i]);
        if (a == "--json") f.json = true;
        else if (a == "--help" || a == "-h") f.help = true;
        else if (a == "--version" || a == "-v") f.version = true;
        else if (a == "--mode") f.showMode = true;
        else if (a == "--list-tithis") f.listTithis = true;
        else if (a == "--list-nityadevis") f.listNityas = true;
        else if (a == "--no-color") f.color = false;
        else if (a == "--autocorrect") f.autocorrect = true;
        else if (a == "--show-opposite") f.showOpposite = true;
        else if (a == "--show-prevnext") f.showPrevNext = true;
        else if (a == "--no-header") f.noHeader = true; // <<< NEW
        else if (a == "--test")
        {
            /* handled elsewhere */
        }
        else positionals.emplace_back(argv[i]);
    }
    return f;
}

void printHelp(std::ostream& out)
{
    out << APP_NAME << " v" << APP_VERSION << "\n"
        << "Usage:\n"
        << "  (MODE=2) " << APP_NAME << " [flags] <Paksha> <Tithi>\n"
        << "  Flags: --json --no-color --autocorrect --show-opposite --show-prevnext\n"
        << "         --list-tithis --list-nityadevis --mode --version --help --test\n"
        << "  (MODE=0/1) You can still pass flags like --json via argv.\n\n"
        << "Examples:\n"
        << "  " << APP_NAME << " Shukla Ekadashi --show-prevnext\n"
        << "  " << APP_NAME << " --list-nityadevis\n";
}

void listTithis(std::ostream& out, bool json)
{
    if (json)
    {
        out << "{\"tithis\":[";
        const auto& names = canonicalTithiNames1to14();
        for (int i = 1; i <= 14; ++i)
        {
            if (i > 1) out << ",";
            out << "{\"number\":" << i << ",\"name\":\"" << json_escape(names[i - 1]) << "\"}";
        }
        out << ",{\"number\":15,\"name_shukla\":\"Purnima\",\"name_krishna\":\"Amavasya\"}]}\n";
    }
    else
    {
        const auto& names = canonicalTithiNames1to14();
        out << "1..14:\n";
        for (int i = 1; i <= 14; ++i) out << "  " << i << ": " << names[i - 1], "\n";
        out << "15 : Purnima (Shukla), Amavasya (Krishna)\n";
    }
}

void listNitya(std::ostream& out, bool json)
{
    const auto& names = nityaDeviNames();
    if (json)
    {
        out << "{\"nitya_devis\":[";
        for (int idx = 1; idx <= 15; ++idx)
        {
            if (idx > 1) out << ",";
            out << "{\"index\":" << idx << ",\"name\":\"" << json_escape(names[idx - 1]) << "\","
                << "\"pair\":{\"shukla\":" << idx << ",\"krishna\":" << (16 - idx) << "}}";
        }
        out << "]}\n";
    }
    else
    {
        out << "Index  Shukla–Krishna  Nitya Devi\n";
        for (int idx = 1; idx <= 15; ++idx)
        {
            out << " " << idx << "     " << idx << "–" << (16 - idx) << "          " << names[idx - 1] << "\n";
        }
    }
}

int runInteractiveCEBatch(std::istream& in, std::ostream& out, const Flags& f, const Colors& c)
{
    while (true)
    {
        auto p = next_nonblank_line(in);
        if (!p) break;
        if (normalize_ascii(*p) == "quit") break;
        auto t = next_nonblank_line(in);
        if (!t) break;
        auto r = computeOne(*p, *t, f.autocorrect);
        if (f.json) printOneJSON(r, out, f);
        else
        {
            printOneHuman(r, out, c, f);
            out << "\n";
        }
    }
    return EXIT_SUCCESS;
}

// Interactive (prompts) is  -DMODE=1  in Compiler Options. No flags except json
// Interactive (prompts) — MODE=1, now TTY-aware and CI-friendly via --no-header
int runInteractivePrompt(std::istream& in, std::ostream& out, const Flags& f, const Colors& c)
{
    const bool isTty = stdin_is_tty();

    if (shouldShowHeader(f))
    {
        out << "=== Vedic Choghadiya: Paksha & Tithi → Number ===\n\n"
            << "Enter pairs (Paksha line, then Tithi line). Type 'quit' to finish.\n";
    }

    std::string pakshaInput, tithiInput;

    while (true)
    {
        // ----- Paksha -----
        if (!isTty)
        {
            // Non-tty (CE/CI): only prompt if there is data to read
            if (in.peek() == std::char_traits<char>::eof()) break;
        }
        else
        {
            out << "\nPaksha: ";
            out.flush();
        }

        if (!std::getline(in, pakshaInput)) break; // EOF or read error
        if (normalize_ascii(pakshaInput) == "quit") break;
        if (is_blank(pakshaInput))
        {
            if (isTty) out << "Paksha cannot be blank. Try again.\n";
            continue;
        }

        // ----- Tithi -----
        if (!isTty)
        {
            if (in.peek() == std::char_traits<char>::eof()) break;
        }
        else
        {
            out << "Tithi : ";
            out.flush();
        }

        if (!std::getline(in, tithiInput)) break;
        if (is_blank(tithiInput))
        {
            if (isTty) out << "Tithi cannot be blank. Try again.\n";
            continue;
        }

        // ----- Process -----
        auto r = computeOne(pakshaInput, tithiInput, f.autocorrect);
        if (f.json) printOneJSON(r, out, f);
        else printOneHuman(r, out, c, f);
    }

    return EXIT_SUCCESS;
}

// CmdlineArgs (args) is  -DMODE=2  in Compiler Options. Can use flags
int runCmdlineArgs(int argc, char** argv, std::ostream& out, const Flags& f, const Colors& c)
{
    if (f.version)
    {
        out << APP_NAME << " v" << APP_VERSION << "\n";
    } //return EXIT_SUCCESS; }
    if (f.showMode)
    {
        out << "Mode: " << modeName(kMode) << "\n";
    } //return EXIT_SUCCESS; }
    if (f.help)
    {
        printHelp(out);
    } //return EXIT_SUCCESS; }
    if (f.listTithis)
    {
        listTithis(out, f.json);
    } //return EXIT_SUCCESS; }
    if (f.listNityas)
    {
        listNitya(out, f.json);
    } //return EXIT_SUCCESS; }
    for (int i = 1; i < argc; ++i)
        if (std::string_view(argv[i]) == "--test")
        {
            extern int runAllTestsAndMaybeExit(bool, std::ostream&);
            return runAllTestsAndMaybeExit(true, out);
        }
    std::vector<std::string> pos;
    (void)parseFlags(argc, argv, pos);
    if (pos.size() < 2)
    {
        if (f.json) out << "{\"ok\":false,\"error\":\"Usage: <Paksha> <Tithi> or --help\"}\n";
        else printHelp(out);
        return EXIT_FAILURE;
    }
    auto r = computeOne(pos[0], pos[1], f.autocorrect);
    if (f.json) printOneJSON(r, out, f);
    else printOneHuman(r, out, c, f);
    return EXIT_SUCCESS;
}

// FixedInputs is  -DMODE=3  in Compiler Options. No flags except json
int runFixedInputs(std::ostream& out, const Flags& f, const Colors& c)
{
    auto r = computeOne(kFixedPaksha, kFixedTithi, f.autocorrect);
    if (f.json) printOneJSON(r, out, f);
    else printOneHuman(r, out, c, f);
    return EXIT_SUCCESS;
}

// =================== Tests ===================
namespace test
{
    struct TestCase
    {
        std::string pakshaInput;
        std::string tithiInput;
        bool expectOk;
        std::optional<int> expectedNumber{};
        std::optional<std::string> expectedCanonical{};
        std::optional<std::string> expectedNitya{}; // ← NEW (name)
        std::string note;
    };

    struct Result
    {
        int run = 0, passed = 0, failed = 0;
    };

    bool eq(const std::string& a, const std::string& b)
    {
        return a == b;
    }

    Result runAll(bool json, const Colors& c)
    {
        using std::optional;
        using std::string;
        const std::vector<TestCase> cases = {
            {"Shukla", "1", true, 1, "Pratipada", "Sri Kameswari Nityadevi", "Nitya 1"},
            {"Krishna", "15", true, 15, "Amavasya", "Sri Kameswari Nityadevi", "Nitya 1 (Krishna side)"},
            {"Shukla", "10", true, 10, "Dashami", "Sri Nitya Nityadevi", "Nitya 10"},
            {"Krishna", "6", true, 6, "Shashthi", "Sri Nitya Nityadevi", "Nitya 10 via 10–6"},
            {"Shukla", "Ekadshi", true, 11, "Ekadashi", "Sri Neelapataka Nityadevi", "fuzzy+Nitya"},
            {"Krishna", "Purnima", false, {}, {}, {}, "invalid combo"},
        };
        Result sum{};
        if (json) std::cout << "{\"tests\":[";
        for (size_t i = 0; i < cases.size(); ++i)
        {
            ++sum.run;
            const auto& tc = cases[i];
            auto r = computeOne(tc.pakshaInput, tc.tithiInput, /*autocorrect=*/true);
            bool ok = r.error == std::nullopt;
            bool pass = (ok == tc.expectOk);
            if (pass && ok)
            {
                if (tc.expectedNumber && r.tithi->number != *tc.expectedNumber) pass = false;
                if (tc.expectedCanonical && !eq(r.tithi->canonicalName, *tc.expectedCanonical)) pass = false;
                if (tc.expectedNitya && (!r.nitya || !eq(r.nitya->name, *tc.expectedNitya))) pass = false;
            }
            if (json)
            {
                if (i) std::cout << ",";
                std::cout << "{\"note\":\"" << json_escape(tc.note) << "\",\"ok\":" << (ok ? "true" : "false")
                    << ",\"pass\":" << (pass ? "true" : "false") << "}";
            }
            else
            {
                if (pass) std::cout << c.green << "[PASS]" << c.reset << " " << tc.note << "\n";
                else
                {
                    std::cout << c.red << "[FAIL]" << c.reset << " " << tc.note;
                    if (r.error) std::cout << " -> " << *r.error;
                    std::cout << "\n";
                }
            }
            if (pass) ++sum.passed;
            else ++sum.failed;
        }
        if (json) std::cout << "],\"summary\":{\"total\":" << sum.run << ",\"passed\":" << sum.passed << ",\"failed\":"
            << sum.failed << "}}\n";
        else
        {
            std::cout << "\n=== TEST SUMMARY ===\nTotal: " << sum.run << ", Passed: " << sum.passed << ", Failed: " <<
                sum.failed << "\n";
        }
        return sum;
    }
} // namespace test

int runAllTestsAndMaybeExit(bool exitOnCompletion, std::ostream&)
{
    auto colors = makeColors(true);
    auto res = test::runAll(false, colors);
    if (exitOnCompletion) return (res.failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
    return 0;
}

// =================== Main ===================
int main(int argc, char** argv)
{
    // Enable UTF-8 output on Windows for proper Unicode display (IAST chars, en-dash, etc.)
#if defined(_WIN32)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Additional: Set console mode for better UTF-8 support on Windows 10+
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE)
    {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode))
        {
            dwMode |= ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::string> pos;
    Flags flags = parseFlags(argc, argv, pos);
    auto colors = makeColors(flags.color && !flags.json);

#if RUN_TESTS_ENABLED
    // Run tests first unless user explicitly asked for --test in MODE=2 (handled there).
    bool explicitTest = false;
    if (kMode == Mode::CmdlineArgs)
    {
        for (int i = 1; i < argc; ++i)
            if (std::string_view(argv[i]) == "--test")
            {
                explicitTest = true;
                break;
            }
    }
    if (!explicitTest)
    {
        (void)test::runAll(flags.json, colors);
        if (!flags.json) std::cout << "\n[RUN_TESTS] Tests complete.\n\n";
    }
#endif

    switch (kMode)
    {
    case Mode::InteractiveCE:
        return runInteractiveCEBatch(std::cin, std::cout, flags, colors);
    case Mode::Interactive:
        return runInteractivePrompt(std::cin, std::cout, flags, colors);
    case Mode::CmdlineArgs:
        return runCmdlineArgs(argc, argv, std::cout, flags, colors);
    case Mode::FixedInputs:
    default:
        return runFixedInputs(std::cout, flags, colors);
    }
}
