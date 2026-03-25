# Learning Log 📚

**Index of all learning projects and key discoveries.**

> For detailed solution-specific notes, see each solution's `DEVLOG.md` file.

---

## Solutions Overview

| Date | Solution | Topics | Status | Details |
|------|----------|--------|--------|---------|
| 2025-01-25 | [TithiNityasSoln](TithiNityasSoln/) | C++20, Modular Architecture, Unicode | 🔄 v2.0.0 | [Log](TithiNityasSoln/DEVLOG.md) |
| TBD | WebAppSoln | Full-stack, REST API | 📋 Planned | - |
| TBD | AlgorithmsSoln | Data structures, Algorithms | 📋 Planned | - |

---

## 2025-01-25 - TithiNityas Modular Refactoring

### Quick Summary
**Learned:** C++ project organization, header/implementation separation, static libraries, namespace design

**Key Discovery:** Extracting pure data tables first (before logic) makes refactoring safer and easier to verify.

**Achievement:** Transformed 950-line monolithic file into modular architecture:
- `types.h` - Core data structures
- `data.h/.cpp` - Reference data tables
- Main file now 40% smaller, focused on CLI logic

**Preparation:** Foundation for future web API integration and library reuse

**Details:** See [TithiNityasSoln/DEVLOG.md - Phase 2](TithiNityasSoln/DEVLOG.md#2025-01-25---phase-2-modular-architecture-refactoring)

**Commits:**
- `refactor: Extract types and data tables into modular headers (v2.0.0 Phase 1)`

---

## 2025-01-24 - TithiNityas Unicode Journey

### Quick Summary
**Learned:** Unicode/UTF-8 encoding issues on Windows, Git Bash terminal behavior, Windows Console API

**Key Discovery:** Unicode curly quotes (`" "`) look identical to ASCII quotes (`"`) in editors but are 3-byte UTF-8 characters that display as `�` in non-UTF-8 terminals.

**Solution:** Replace with ASCII quotes + add Windows UTF-8 console initialization

**Details:** See [TithiNityasSoln/DEVLOG.md](TithiNityasSoln/DEVLOG.md)

**Commits:**
- `fix: Replace Unicode quotes with ASCII for Git Bash compatibility`
- `feat: Add Windows UTF-8 console initialization`

---

## Cross-Solution Insights

### C++ Project Organization Patterns:
1. **Start with data extraction** - Pure data (no dependencies) is safest to move first
2. **Header-only for simple types** - POD structs don't need .cpp files
3. **Separate .cpp for large data** - Reduces recompilation when data changes
4. **Use namespaces** - Essential when code will be used as library
5. **Meyer's singleton for tables** - Function-local static = thread-safe lazy init

### Encoding Best Practices Discovered:
1. **Always use ASCII for error messages** in CLI tools (max compatibility)
2. **UTF-8 for data/content** (IAST, international text)
3. **Windows needs explicit UTF-8 setup** (`SetConsoleOutputCP`)
4. **Git Bash/mintty bypasses Windows Console API** (use ASCII for output)

### C++ Patterns:
- `std::optional` + structured error handling is cleaner than exceptions
- `std::string_view` for parsing avoids unnecessary copies
- Fuzzy matching greatly improves UX
- `inline constexpr` for header-only constants (C++17)

---

## Quick Reference

### **Useful Git Commands:**
git status 
git add . 
git commit -m "type: message" 
git push 
git log --oneline -10

### **Visual Studio Shortcuts:**
- `Ctrl+Shift+B` - Build Solution
- `F7` - Build Project
- `Ctrl+F5` - Run without debugging
- `Ctrl+H` - Find & Replace

---

**Log Started:** January 24, 2025  
**Format:** Index + Links to detailed logs  
**Update Frequency:** After each solution milestone