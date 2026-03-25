# TithiNityasSoln - Development Log 🔧

Detailed technical notes, decisions, and learning for the Vedic Calendar Calculator project.

---

## Project Info

**Created:** January 2025  
**Status:** ✅ v1.5.0 - Feature Complete  
**Language:** C++20  
**Platform:** Windows (cross-platform compatible)  
**Type:** Command-line application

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

**Log Updated:** January 24, 2025

