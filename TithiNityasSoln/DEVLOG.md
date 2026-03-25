# TithiNityasSoln - Development Log 🔧

Detailed technical notes, decisions, and learning for the Vedic Calendar Calculator project.

---

## Project Info

**Created:** January 2025  
**Status:** ✅ v2.0.0 - Modular Architecture (Phase 1 Complete)  
**Language:** C++20  
**Platform:** Windows (cross-platform compatible)  
**Type:** Command-line application → Library + CLI (in progress)

---

## 2025-01-25 - Phase 2: Modular Architecture Refactoring

### Session Summary
**Duration:** ~2 hours  
**Focus:** Extracting core types and data tables into separate modules  
**Objective:** Prepare codebase for future web API integration

### Motivation

The original `TithiNityasProj.cpp` was a monolithic 950-line file. While functional, it had limitations:
- ❌ Difficult to reuse logic in other projects (e.g., web backend)
- ❌ Testing required compiling entire file
- ❌ No clear separation between library code and CLI interface
- ❌ Hard to maintain as features grow

**Goal:** Create a reusable library that can be:
- Used by CLI applications
- Integrated into web backends (REST API)
- Linked by GUI applications (future Qt project)
- Tested independently

### Architecture Design

#### Target Structure
```
TithiNityasSoln/
├── TithiNityasLib/  # Core library (future)
│   ├── include/tithi/  # Public API headers
│   └── src/       # Implementation files
├── TithiNityasCLI/  # CLI wrapper (future)
└── TithiNityasTests/     # Unit tests (future)
```

#### Phase 1 Scope (Completed)
Extract foundational modules:
1. **types.h** - Core data structures
2. **data.h/.cpp** - Reference data tables

### Implementation Details

#### Step 1: Create Folder Structure

Created directories:
```
TithiNityasProj/
├── include/tithi/   # Public headers
└── src/     # Implementation files
```

**Command used:**
```powershell
New-Item -ItemType Directory -Force -Path "include\tithi"
New-Item -ItemType Directory -Force -Path "src"
```

#### Step 2: Extract Core Types (`types.h`)

**What moved:**
- `enum class Paksha : std::uint8_t { Shukla, Krishna }`
- `struct TithiResult { int number; std::string canonicalName; }`
- `struct ParseDiag { std::optional<std::string> suggestion, hint; }`
- `struct NityaDeviInfo { int index; std::string name; int shuklaTithi; int krishnaTithi; }`
- `struct OneResult { ... }` (complete computation result)
- `constexpr APP_NAME`, `constexpr APP_VERSION`

**Why header-only:**
- Simple POD types (no complex initialization)
- `inline constexpr` for constants (C++17 feature)
- No .cpp needed (no static storage required)

**Design decision:**
- Placed in `namespace tithi` to avoid global namespace pollution
- Used `inline` for constants to allow header-only usage

**Key learning:**
- `inline` variables (C++17) allow definition in headers without ODR violations
- Meyer's singleton pattern not needed for simple structs

#### Step 3: Extract Data Tables (`data.h` + `data.cpp`)

**What moved to data.cpp:**
- `canonicalTithiNames1to14()` - Returns const reference to static vector
- `tithiBaseSynonyms()` - Returns const reference to static unordered_map
- `shukla15Synonyms()` - Purnima synonyms
- `krishna15Synonyms()` - Amavasya synonyms
- `allTithiTokens()` - Aggregated synonym list for fuzzy matching
- `nityaDeviNames()` - 15 Nitya Devi names

**Why separate .cpp file:**
- Large data tables (80+ lines)
- Changes to data shouldn't require recompiling everything
- Easier to externalize to JSON/database later

**Implementation pattern - Meyer's Singleton:**
```cpp
const std::vector<std::string>& canonicalTithiNames1to14() {
    static const std::vector<std::string> names = { ... };
    return names;
}
```

**Benefits:**
- ✅ Thread-safe initialization (guaranteed by C++11 standard)
- ✅ Lazy initialization (created only when first called)
- ✅ Single instance (static local)
- ✅ No manual memory management

**Key learning:**
- Function-local static variables are initialized exactly once
- Thread-safety is guaranteed even without explicit locks (C++11+)
- Returning const reference avoids expensive copies

#### Step 4: Update Main File

**Changes to `TithiNityasProj.cpp`:**
```cpp
// Added includes
#include "tithi/types.h"
#include "tithi/data.h"

// Use namespace
using namespace tithi;

// Removed duplicate definitions (now in headers)
// - All structs
// - All data functions
// - APP_NAME, APP_VERSION constants
```

**Version bump:**
- `1.5.0` → `2.0.0` (major version for architectural change)

### Challenges & Solutions

#### Challenge 1: Visual Studio Project Configuration

**Problem:** IntelliSense couldn't find `"tithi/types.h"`

**Solution:** Added include directory to project properties:
```
C/C++ → General → Additional Include Directories: $(ProjectDir)include
```

**Learning:** `$(ProjectDir)` is a Visual Studio macro that resolves to project directory

#### Challenge 2: File Encoding Issues

**Problem:** Copy-paste operations introduced `?` characters (mojibake)

**Root cause:** Terminal encoding mismatches during file operations

**Solution:**
- Created clean files programmatically
- Used `Copy-Item -Force` in PowerShell for binary-safe copies
- Verified with `Format-Hex` before committing

#### Challenge 3: Duplicate Symbols During Refactoring

**Problem:** `OneResult` defined in both `types.h` and `.cpp` (initially)

**Error:**
```
error C2872: 'OneResult': ambiguous symbol
```

**Solution:**
- Commented out old definitions immediately after extraction
- Used `git restore` when edits became too complex
- Created fresh file (`TithiNityasProj_v2.cpp`) as template

**Learning:** When refactoring, create clean versions rather than incremental edits

#### Challenge 4: Multiple `main()` Functions

**Problem:** Linker error when both `test_headers.cpp` and main file were compiled:
```
error LNK2005: main already defined in test_headers.obj
```

**Solution:** Excluded helper files from build:
- Right-click file → **Exclude From Project**
- Only ONE file with `main()` should be in build

### Technical Insights

#### Namespace Usage

**Before:**
```cpp
enum class Paksha { Shukla, Krishna };  // Global namespace
TithiResult result;
```

**After:**
```cpp
namespace tithi {
    enum class Paksha { Shukla, Krishna };
}

using namespace tithi;  // In .cpp file
TithiResult result;     // Still works!
```

**Why namespaces:**
- Prevents name collisions when used as library
- Clear ownership of symbols
- Professional C++ practice

#### Include Path Resolution

**Relative to project directory:**
```cpp
#include "tithi/types.h"  // Looks in $(ProjectDir)include/tithi/types.h
```

**Visual Studio searches:**
1. Current file's directory
2. Project directory
3. Additional Include Directories (our addition)
4. System include paths

### Code Quality Improvements

#### Added Documentation Comments

**types.h example:**
```cpp
/// @brief Represents the lunar fortnight (Paksha)
/// Shukla = waxing moon, Krishna = waning moon
enum class Paksha : std::uint8_t {
    Shukla,   ///< Waxing moon phase (bright fortnight)
    Krishna   ///< Waning moon phase (dark fortnight)
};
```

**Benefits:**
- IntelliSense shows descriptions
- Doxygen-compatible documentation
- Self-documenting code

#### Inline Comments in Data

**data.cpp example:**
```cpp
static const std::vector<std::string> names = {
    "Sri Kameswari Nityadevi",    // Nitya 1:  Shukla 1  – Krishna 15
    "Sri Bhagamalinee Nityadevi",  // Nitya 2:  Shukla 2  – Krishna 14
    // ...
};
```

Shows the Shukla-Krishna pairing directly in the data.

### Build System Changes

#### Project File Updates

**Added to `.vcxproj`:**
```xml
<ClCompile Include="src\data.cpp" />
<ClInclude Include="include\tithi\types.h" />
<ClInclude Include="include\tithi\data.h" />
```

**Include path configuration:**
```xml
<IncludePath>$(ProjectDir)include;$(IncludePath)</IncludePath>
```

### Testing & Verification

#### Test Results
All existing functionality preserved:
- ✅ Paksha parsing (shukla, krishna, variants)
- ✅ Tithi parsing (numeric, names, fuzzy matching)
- ✅ Nitya Devi mapping
- ✅ Autocorrect feature
- ✅ JSON output mode
- ✅ All 6 built-in test cases pass

#### Manual Testing
```powershell
# Test basic functionality
.\TithiNityasProj.exe shukla ekadashi

# Test JSON output
.\TithiNityasProj.exe krishna 11 --json

# Test autocorrect
.\TithiNityasProj.exe shukla ekadshi --autocorrect

# Test Nitya Devi list
.\TithiNityasProj.exe --list-nityadevis
```

**Result:** All tests pass, functionality identical to v1.5.0 ✅

### Git Workflow

#### Commit Strategy
Used conventional commits with multiple message lines:
```bash
git commit -m "refactor: Extract types and data tables into modular headers (v2.0.0 Phase 1)" \
           -m "Created include/tithi/types.h with core data structures" \
    -m "Created include/tithi/data.h and src/data.cpp with canonical data"
```

**Files committed:**
- `TithiNityasProj/include/tithi/types.h` (new)
- `TithiNityasProj/include/tithi/data.h` (new)
- `TithiNityasProj/src/data.cpp` (new)
- `TithiNityasProj/TithiNityasProj.cpp` (modified - now uses headers)
- `TithiNityasProj/TithiNityasProj.vcxproj` (modified - include paths)
- `TithiNityasProj/TithiNityasProj.vcxproj.filters` (modified - file organization)

**Stats:** +552 insertions, -355 deletions (net +197 lines, mostly comments)

### Future Roadmap

#### Immediate Next Steps (Phase 2)
- [ ] Extract `string_utils.h/.cpp` (IAST, normalization, Levenshtein)
- [ ] Extract `parser.h/.cpp` (parsePaksha, parseTithi)
- [ ] Extract `calculator.h/.cpp` (business logic: opposite, next/prev, Nitya computation)
- [ ] Extract `formatter.h/.cpp` (JSON output functions)

#### Phase 3: Separate Projects
- [ ] Create `TithiNityasLib` static library project
- [ ] Create `TithiNityasCLI` executable project (depends on lib)
- [ ] Create `TithiNityasTests` test project (depends on lib)

#### Phase 4: Web Integration
- [ ] Design REST API endpoints
- [ ] Integrate with Vedic calendar API (location → Paksha + Tithi)
- [ ] Create web frontend (HTML/CSS/JS)
- [ ] Implement geolocation feature

### Lessons Learned

#### Refactoring Best Practices
1. **Start with pure data** - Easiest to extract, lowest risk
2. **Test incrementally** - Don't accumulate untested changes
3. **Use version control** - `git restore` saved us multiple times
4. **Document as you go** - Future-you will thank present-you
5. **Create clean files** - Sometimes easier than incremental edits

#### C++ Project Organization
1. **Header-only for simple types** - No .cpp needed for POD structs
2. **Separate .cpp for data** - Large tables belong in implementation files
3. **Namespaces are essential** - Prevent collisions when used as library
4. **Include guards** - Always use `#pragma once`

#### Visual Studio Tips
1. **Exclude vs Delete** - Exclude from build keeps file in project for reference
2. **Project properties are per-configuration** - Set for both Debug and Release
3. **Solution Explorer filters** - Don't reflect actual folder structure (use file system view)

---

## 2025-01-24 - Unicode Encoding Deep Dive

### Session Summary
**Duration:** ~2 hours  
**Focus:** Fixing Unicode display issues in Git Bash/MinGW terminals

### Problem Statement

Error messages with Unicode curly quotes displayed as garbled characters:
```
Expected: Use "Shukla" or "Krishna"
Actual:   Use �Shukla� or �Krishna�
```

### Investigation Steps

1. **Noticed behavior difference:**
   - ✅ Works on Compiler Explorer (https://godbolt.org/)
   - ❌ Fails on local Windows Git Bash

2. **Hypothesis:** Encoding mismatch

3. **Verification:**
```
   Format-Hex TithiNityasProj.cpp | Select-String "E2 80"
```
Result: Found `E2 80 9C` and `E2 80 9D` (Unicode curly quotes)

4. **Root cause confirmed:** UTF-8 source → CP1252 terminal = wrong display

### Technical Analysis

#### Character Encoding Comparison

| Character | Unicode | UTF-8 Bytes | CP1252 Display |
|-----------|---------|-------------|----------------|
| `"` (curly left) | U+201C | E2 80 9C | ô or � |
| `"` (curly right) | U+201D | E2 80 9D | ö or � |
| `"` (ASCII) | U+0022 | 22 | " ✅ |

#### Why Compiler Explorer Worked

**Compiler Explorer Pipeline (all UTF-8):**
```
Browser (UTF-8) → Linux GCC (UTF-8) → Web Terminal (UTF-8) → Browser Display (UTF-8)
```

**Local Windows Pipeline (encoding mismatch):**
```
VS Editor (UTF-8) → MSVC (UTF-8) → Git Bash (CP1252) ❌ → Display garbled
```

#### Git Bash vs Windows Console

**Key Discovery:**
- Git Bash uses **mintty** terminal emulator
- Mintty is a **pseudo-terminal (PTY)**, not native Windows Console
- `SetConsoleOutputCP(CP_UTF8)` **doesn't work** with mintty!
- mintty bypasses Windows Console API entirely

### Solutions Implemented

#### 1. Replace Unicode Quotes with ASCII

**Before:**
```
error = ""Purnima" corresponds to the 15th...";
```

**After:**
```
error = "\"Purnima\" corresponds to the 15th...";
```

**Method:** PowerShell character replacement
```
$content = $content.Replace([char]0x201C, '"')
$content = $content.Replace([char]0x201D, '"')
```

#### 2. Fix Substring Offset Calculation

**The Bug:**
```
// With Unicode quotes (3 bytes each):
auto b = suggestion->find(""");  // Position of E2
substr(b + 3, ...)              // Skip 3 bytes ✅

// With ASCII quotes (1 byte each):
auto b = suggestion->find("\""); // Position of 22
substr(b + 3, ...)              // Skip too much! ❌
substr(b + 1, ...)              // Correct ✅
```

**Fix Applied:**
```
auto b = diag.suggestion->find("\"");
auto e = diag.suggestion->find("\"", b + 1);  // Find SECOND quote
if (e > b + 1) {  // Changed from b + 3
    std::string suggested = diag.suggestion->substr(b + 1, e - (b + 1));
    // ...
}
```

#### 3. Add Windows UTF-8 Console Support

**For IAST Support (Sanskrit diacritics):**
```
#if defined(_WIN32)
#define NOMINMAX  // MUST be before windows.h!
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
}
#endif
```

**Note:** This helps with IAST characters (`Ā ṛ ṅ`) in CMD/PowerShell, but not in Git Bash.

#### 4. Fix NOMINMAX Conflict

**Problem:**
```
#include <windows.h>  // Defines: #define min(a,b) ((a)<(b)?(a):(b))

// Later:
cur[j] = std::min({prev[j] + 1, cur[j - 1] + 1, prev[j - 1] + cost});
// Error: Macro 'min' called with wrong syntax!
```

**Compiler Error:**
```
warning C4002: too many arguments for function-like macro invocation 'min'
error C2589: '(': illegal token on right side of '::'
```

**Solution:**
```
#define NOMINMAX      // Before windows.h
#include <windows.h>  // Now min/max macros are NOT defined
```

### Lessons Learned

#### Unicode Insights:
1. Unicode characters can be **visually identical** to ASCII in editors
2. Byte count matters: 1 byte (ASCII) vs 3 bytes (UTF-8 curly quotes)
3. `Format-Hex` in PowerShell is invaluable for debugging encoding
4. Always verify encoding when copying code between environments

#### Windows-Specific:
1. `SetConsoleOutputCP()` only works for native Windows Console
2. Git Bash/mintty ignores Windows Console API calls
3. `NOMINMAX` is essential when using `<windows.h>` + STL
4. `ENABLE_VIRTUAL_TERMINAL_PROCESSING` enables ANSI colors (Windows 10+)

#### C++ Best Practices:
1. Use ASCII for **user-facing text** (CLI messages)
2. Use UTF-8 for **data/content** (Sanskrit, multilingual)
3. Always test on actual deployment environment
4. Create backups before bulk find/replace operations

### Code Snippets

#### IAST Decomposition (Preserved Functionality):
```
std::string decompose_IAST(std::string_view in) {
    static const std::pair<const char*, const char*> map[] = {
        {"Ā","A"}, {"ā","a"}, {"Ī","I"}, {"ī","i"},
        {"Ṛ","R"}, {"ṛ","r"}, {"Ṅ","N"}, {"ṅ","n"},
        // ... more mappings
    };
    // Replace UTF-8 IAST chars with ASCII equivalents
}
```

**Note:** IAST characters are in Latin Extended range (U+0100-U+017F), completely separate from curly quotes (U+2018-U+201F). Fixing quotes didn't affect IAST! ✅

### Testing Results

**Before Fix (Git Bash):**
```
Error: Invalid Paksha. Use �Shukla� (Sukla) or �Krishna� (Krushna).
```

**After Fix (Git Bash):**
```
Error: Invalid Paksha. Use "Shukla" (Sukla) or "Krishna" (Krushna).
```

**IAST Still Works:**
```
./TithiNityasProj.exe śukla ekādaśī
# Correctly normalizes to: shukla ekadashi
```

### Files Modified

```
TithiNityasProj/TithiNityasProj.cpp:
- Line 45: Added #define NOMINMAX
- Line 46: Added #include <windows.h>
- Lines 325, 326, 335, 336: Replaced Unicode quotes
- Line 357: Replaced Unicode quotes
- Line 461: Replaced Unicode quotes
- Lines 470-472: Fixed substring offset (b+3 → b+1)
- Lines 874-889: Added Windows UTF-8 console init
```

### Commits

```
fix: Replace Unicode quotes with ASCII for Git Bash compatibility
feat: Add Windows UTF-8 console initialization with NOMINMAX
docs: Add comprehensive README, .gitignore, and learning logs
```

### Time Breakdown

- Problem identification: 15 min
- Root cause analysis: 30 min
- Solution research: 45 min
- Implementation & testing: 30 min
- **Total:** ~2 hours

### References

- [Unicode U+201C](https://unicode-table.com/en/201C/) - Left double quotation mark
- [Unicode U+201D](https://unicode-table.com/en/201D/) - Right double quotation mark
- [Windows Code Page 65001](https://docs.microsoft.com/en-us/windows/win32/intl/code-page-identifiers) - UTF-8
- [MinGW Terminal Info](https://mintty.github.io/) - About mintty
- [NOMINMAX Issue](https://stackoverflow.com/questions/5004858/why-is-stdmin-failing-when-windows-h-is-included) - Stack Overflow

### Next Steps

- [ ] Consider using a UTF-8 string library (e.g., ICU) for true character counting
- [ ] Add more comprehensive IAST input tests
- [ ] Profile Levenshtein performance with larger dictionaries
- [ ] Explore alternative fuzzy matching algorithms

---

**Log Updated:** January 25, 2025

