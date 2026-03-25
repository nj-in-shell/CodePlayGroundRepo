# Learning Log 📚

**Index of all learning projects and key discoveries.**

> For detailed solution-specific notes, see each solution's `DEVLOG.md` file.

---

## Solutions Overview

| Date | Solution | Topics | Status | Details |
|------|----------|--------|--------|---------|
| 2025-01-24 | [TithiNityasSoln](TithiNityasSoln/) | Unicode, UTF-8, C++20, CLI | ✅ Complete | [Log](TithiNityasSoln/DEVLOG.md) |
| TBD | WebAppSoln | Full-stack, REST API | 📋 Planned | - |
| TBD | AlgorithmsSoln | Data structures, Algorithms | 📋 Planned | - |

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

### Encoding Best Practices Discovered:
1. **Always use ASCII for error messages** in CLI tools (max compatibility)
2. **UTF-8 for data/content** (IAST, international text)
3. **Windows needs explicit UTF-8 setup** (`SetConsoleOutputCP`)
4. **Git Bash/mintty bypasses Windows Console API** (use ASCII for output)

### C++ Patterns:
- `std::optional` + structured error handling is cleaner than exceptions
- `std::string_view` for parsing avoids unnecessary copies
- Fuzzy matching greatly improves UX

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