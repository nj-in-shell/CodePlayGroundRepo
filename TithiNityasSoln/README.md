# TithiNityasSoln - Vedic Calendar Calculator 🕉️

A modular C++20 library and command-line application for Hindu lunar calendar calculations with Nitya Devi mapping.

---

## 📖 Overview

This tool converts Paksha (lunar phase) and Tithi (lunar day) names into canonical forms and numbers, with support for:
- Multiple input formats (Sanskrit, English, numeric)
- Fuzzy matching and autocorrect
- Nitya Devi deity associations
- JSON output for programmatic use

**Version:** 2.0.0 (Modular Architecture)  
**Language:** C++20  
**Platform:** Windows (cross-platform compatible)

---

## 🏗️ Architecture

### **Project Structure**

```
TithiNityasProj/
├── include/tithi/        # Public API headers
│   ├── types.h          # Core data structures
│   └── data.h    # Data table declarations
├── src/       # Implementation files
│   └── data.cpp  # Data table implementations
└── TithiNityasProj.cpp  # Main CLI application
```

### **Modular Design (v2.0.0)**

The codebase is organized into reusable modules:

- **`types.h`** - Core data structures (Paksha, TithiResult, NityaDeviInfo, OneResult)
- **`data.h/.cpp`** - Canonical tithi names, synonyms, Nitya Devi mappings
- **`TithiNityasProj.cpp`** - CLI application (parsing, I/O, mode runners)

**Benefits:**
- ✅ Reusable core logic for future web backend
- ✅ Clear separation of concerns
- ✅ Easier testing and maintenance
- ✅ Foundation for library extraction

**Future:** Extract into separate library project (`TithiNityasLib`) for use by web APIs and GUI applications.

---

## ✨ Features

### Core Functionality
- ✅ **Paksha Recognition:** Shukla (waxing) and Krishna (waning) phases
- ✅ **Tithi Parsing:** Names (Pratipada, Ekadashi, etc.) or numbers (1-15)
- ✅ **Special Tithis:** Purnima (full moon) and Amavasya (new moon)
- ✅ **Nitya Devi Mapping:** 15 Nitya deities based on Shukla-Krishna pairs

### Input Handling
- 🌐 **IAST Support:** Handles Sanskrit diacritics (`Ā ā Ṛ ṛ Ṅ ṅ`)
- 🔍 **Fuzzy Matching:** Levenshtein distance-based suggestions
- 🔧 **Autocorrect:** Automatically corrects minor typos
- 📝 **Synonym Recognition:** Multiple names for same tithi (e.g., Dooj, Dwitiya)

### Output Modes
- 📋 **JSON Mode:** Machine-readable output
- 🎨 **Colored Output:** User-friendly terminal display
- 📊 **Extended Info:** Show opposite, previous, next tithis

### Operating Modes
- **MODE 0:** InteractiveCE - Batch via stdin (Compiler Explorer compatible)
- **MODE 1:** Interactive - Prompted input
- **MODE 2:** CmdlineArgs - Command-line arguments (default)
- **MODE 3:** FixedInputs - Hardcoded for testing

---

## 🏗️ Build Instructions

### **Visual Studio 2022:**
```
# Open solution:
TithiNityasSoln.sln

# Build:
Build → Build Solution (Ctrl+Shift+B)
# or press F7

# Output location:
x64/Release/TithiNityasProj.exe
```

### **Command Line (MSBuild):**
```
msbuild TithiNityasSoln.sln /p:Configuration=Release /p:Platform=x64
```

### **Compiler Requirements:**
- Visual Studio 2022 (MSVC 14.30+)
- C++20 standard enabled
- Windows SDK 10.0+

### **Compile-Time Flags:**
```
Preprocessor Definitions:
  MODE=2          # Operating mode (0-3)
  RUN_TESTS       # Enable built-in tests
```

---

## 🚀 Usage

### **Basic Examples:**

```
cd x64/Release

# Query a tithi:
./TithiNityasProj.exe shukla 11
# Output: Paksha: Shukla (Waxing)
#         Tithi: 11 (Ekadashi)
#         Nitya: [11] Sri Neelapataka Nityadevi

# Use numbers:
./TithiNityasProj.exe krishna 15
# Output: Tithi: 15 (Amavasya)

# Autocorrect typos:
./TithiNityasProj.exe shukla ekadshi --autocorrect
# Recognizes "ekadshi" → "Ekadashi"
```

### **Advanced Features:**

```
# Show previous and next tithis:
./TithiNityasProj.exe krishna 10 --show-prevnext

# Show opposite tithi (1↔15 symmetry):
./TithiNityasProj.exe shukla 8 --show-opposite

# JSON output for scripts:
./TithiNityasProj.exe shukla 11 --json
# {"ok":true,"tithi_number":11,"tithi_name":"Ekadashi",...}

# Combine flags:
./TithiNityasProj.exe krishna ekadashi --show-prevnext --json --autocorrect
```

### **List Commands:**

```
# List all tithis:
./TithiNityasProj.exe --list-tithis

# List Nitya Devis:
./TithiNityasProj.exe --list-nityadevis

# Show version:
./TithiNityasProj.exe --version

# Show mode:
./TithiNityasProj.exe --mode

# Help:
./TithiNityasProj.exe --help
```

### **All Flags:**

| Flag | Description |
|------|-------------|
| `--json` | Output in JSON format |
| `--autocorrect` | Automatically fix typos |
| `--show-prevnext` | Display previous and next tithis |
| `--show-opposite` | Display opposite tithi (1↔15) |
| `--list-tithis` | List all canonical tithi names |
| `--list-nityadevis` | List all 15 Nitya Devis |
| `--no-color` | Disable colored output |
| `--no-header` | Suppress banners (CI-friendly) |
| `--mode` | Show current operating mode |
| `--version`, `-v` | Show version |
| `--help`, `-h` | Show help message |
| `--test` | Run test suite |

---

## 📚 Supported Tithis

### **Tithis 1-14 (Common to both Pakshas):**
1. Pratipada (Prathama)
2. Dwitiya (Dvitiya, Dooj)
3. Tritiya (Teej)
4. Chaturthi (Ganesh Chaturthi)
5. Panchami
6. Shashthi (Shashti)
7. Saptami
8. Ashtami
9. Navami
10. Dashami (Vijayadashami, Dussehra)
11. Ekadashi (Ekadasi)
12. Dwadashi (Dvadashi)
13. Trayodashi (Dhanteras)
14. Chaturdashi (Naraka Chaturdashi)

### **Tithi 15 (Paksha-specific):**
- **Shukla 15:** Purnima (full moon)
- **Krishna 15:** Amavasya (new moon)

---

## 🕉️ Nitya Devi Mapping

The 15 Nitya Devis (eternal goddesses) are mapped to Shukla-Krishna tithi pairs:

| Index | Shukla | Krishna | Nitya Devi |
|-------|--------|---------|------------|
| 1 | 1 | 15 | Sri Kameswari Nityadevi |
| 2 | 2 | 14 | Sri Bhagamalinee Nityadevi |
| 3 | 3 | 13 | Sri Nityaklinna Nityadevi |
| 4 | 4 | 12 | Sri Bherunda Nityadevi |
| 5 | 5 | 11 | Sri Vahnivasinee Nityadevi |
| 6 | 6 | 10 | Sri Vajreshwaree Nityadevi |
| 7 | 7 | 9 | Sri Shivadootee (Shiva Dooti) Nityadevi |
| 8 | 8 | 8 | Sri Twarita Nityadevi |
| 9 | 9 | 7 | Sri Kulasundaree Nityadevi |
| 10 | 10 | 6 | Sri Nitya Nityadevi |
| 11 | 11 | 5 | Sri Neelapataka Nityadevi |
| 12 | 12 | 4 | Sri Vijaya Nitya Nityadevi |
| 13 | 13 | 3 | Sri Sarvamangala Nityadevi |
| 14 | 14 | 2 | Sri Jvalamalini Nityadevi |
| 15 | 15 | 1 | Sri Chitra Nityadevi |

---

## 🧪 Testing

### **Run Built-in Tests:**
```
# MODE=2 (command-line mode):
./TithiNityasProj.exe --test

# Compile with tests enabled:
# Project Properties → C/C++ → Preprocessor → Add: RUN_TESTS
```

### **Test Coverage:**
- ✅ Paksha validation (Shukla, Krishna, invalid inputs)
- ✅ Tithi parsing (names, numbers, synonyms)
- ✅ Fuzzy matching (typos, suggestions)
- ✅ Purnima/Amavasya cross-validation
- ✅ Nitya Devi mapping accuracy
- ✅ Edge cases (15↔1 boundaries)

---

## 🛠️ Technical Details

### **Architecture:**

```
Input → Parse Paksha → Parse Tithi → Compute Nitya → Output
          ↓              ↓ (fuzzy)       ↓
        Validate    Autocorrect?   Lookup table
```

### **Key Algorithms:**

**Levenshtein Distance (Fuzzy Matching):**
- Time complexity: O(n × m)
- Space complexity: O(m) with two-row optimization
- Threshold: Distance ≤ 2 for suggestions

**IAST Normalization:**
- Decomposes Unicode diacritics to ASCII
- Pattern matching after normalization
- Preserves original for display

### **Code Structure:**

```
TithiNityasProj.cpp (single-file for portability)
├── Feature Toggles (MODE, RUN_TESTS)
├── Platform Detection (Windows, Unix, macOS)
├── Domain Model (Paksha, TithiResult, NityaDeviInfo)
├── String Utils (decompose_IAST, normalize_ascii)
├── Parsing Logic (parsePaksha, parseTithi)
├── Fuzzy Matching (levenshtein)
├── Nitya Devi Mapping (nityaIndexFor, nityaDeviFor)
├── Output Formatting (printOneHuman, printOneJSON)
├── Mode Runners (InteractiveCE, Interactive, CmdlineArgs, FixedInputs)
└── Tests (namespace test)
```

### **Design Decisions:**

1. **Single-file design:** Easier for Compiler Explorer sharing
2. **Compile-time modes:** Zero runtime overhead
3. **Optional-based error handling:** No exceptions, cleaner flow
4. **Static lookup tables:** Fast, no file I/O
5. **String_view parameters:** Avoid unnecessary copying

---

## 🌐 Cross-Platform Notes

### **Windows:**
- ✅ Native Console (CMD, PowerShell) - Full UTF-8 support
- ⚠️ Git Bash (mintty) - ASCII messages, UTF-8 data
- ✅ Windows Terminal - Full support
- ✅ ANSI colors via `ENABLE_VIRTUAL_TERMINAL_PROCESSING`

### **Linux/macOS:**
- ✅ Full UTF-8 support (native)
- ✅ ANSI colors work natively
- ✅ Compiles with GCC/Clang (`-std=c++20`)

### **Compiler Explorer:**
- ✅ Use MODE=0 for batch stdin processing
- ✅ Set flags: `-std=c++20 -DMODE=0 -DRUN_TESTS`
- ✅ Use `--json` in Program arguments

---

## 📋 Example Sessions

### **Interactive Mode (MODE=1):**
```
=== Vedic Choghadiya: Paksha & Tithi → Number ===

Paksha: shukla
Tithi : ekadashi

Paksha : Shukla (Waxing)
Tithi  : 11 (Ekadashi)
Nitya  : [11] Sri Neelapataka Nityadevi  (Shukla 11 – Krishna 5)
```

### **Error Handling:**
```
./TithiNityasProj.exe krishna purnima

Error: "Purnima" corresponds to the 15th of Shukla Paksha (waxing), not Krishna (waning).
Hint: For Krishna 15, use "Amavasya".
```

### **Autocorrect in Action:**
```
./TithiNityasProj.exe shukla ekadshi --autocorrect

Paksha : Shukla (Waxing)
Tithi  : 11 (Ekadashi)  # Corrected from "ekadshi"
```

---

## 🔗 Links

- **Development Log:** [DEVLOG.md](DEVLOG.md) - Detailed technical notes
- **Main Repository:** [../README.md](../README.md)
- **Learning Index:** [../LEARNING_INDEX.md](../LEARNING_INDEX.md)

---

## 📝 Version History

### v2.0.0 (2025-01-25) - Modular Architecture ⭐ Current
- ✅ **Modular design:** Extracted types and data into separate headers
- ✅ **Namespace organization:** All core types in `namespace tithi`
- ✅ **Reusable foundation:** Prepared for library extraction
- ✅ **Enhanced documentation:** Comprehensive code comments
- 🔜 **Coming next:** String utils, parser, calculator modules

### v1.5.0 (2025-01-24)
- ✅ Nitya Devi mapping
- ✅ Unicode/UTF-8 handling fixes
- ✅ `--no-header` flag for CI
- ✅ TTY detection for adaptive prompting
- ✅ Comprehensive documentation

### v1.0.0 (2025-01)
- Initial release with core functionality

---

## 🔮 Future Roadmap

### Phase 2: Complete Library Extraction (In Progress)
- [ ] Extract `string_utils.h/.cpp` - IAST, normalization, Levenshtein
- [ ] Extract `parser.h/.cpp` - Parsing logic
- [ ] Extract `calculator.h/.cpp` - Business logic
- [ ] Extract `formatter.h/.cpp` - JSON output

### Phase 3: Separate Projects
- [ ] Create `TithiNityasLib` static library project
- [ ] Create `TithiNityasCLI` executable project
- [ ] Create `TithiNityasTests` unit test project

### Phase 4: Web Integration
- [ ] Design REST API (`POST /api/nitya` endpoint)
- [ ] Integrate with Vedic calendar API (location → Paksha + Tithi)
- [ ] Create web frontend with geolocation
- [ ] Deploy as web service

---

## 🤝 Contributing

This is a learning project. Suggestions and feedback welcome via issues!

---

## 📄 License

MIT License - See [../LICENSE](../LICENSE)

**Part of CodePlayGroundRepo** - Personal learning projects
