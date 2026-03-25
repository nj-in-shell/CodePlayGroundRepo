# CodePlayGroundRepo 🎮

**Personal coding playground for learning and experimentation.**

> **Disclaimer:** This repository contains personal learning projects developed in my spare time. All code here is original work created for educational purposes and is not affiliated with, endorsed by, or representative of any employer, organization, or company. Licensed under MIT for personal and educational use.

## 📚 Purpose

A collection of experimental projects, coding challenges, and learning exercises across multiple languages and technologies. Each solution represents a different learning topic or project domain.

## 🛠️ Technologies

- **C++** (C++20): System programming, algorithms, data structures
- **Python**: Scripting, automation, data analysis
- **Go**: CLI tools, microservices
- **Web**: HTML, CSS, JavaScript
- **Qt**: Cross-platform GUI applications

## 📁 Repository Structure

This repository follows Visual Studio's **Solution → Projects** model.
Each Solution can contain multiple projects in different languages.

CodePlayGroundRepo/
├── .gitignore              # Multi-language ignore rules
├── LICENSE                 # MIT License
├── README.md               # Repository overview
├── LEARNING_INDEX.md       # High-level learning index
│
└── TithiNityasSoln/        # ✅ Vedic Calendar Calculator
    ├── TithiNityasSoln.sln # Visual Studio solution
    ├── README.md           # Solution-specific usage guide
    ├── DEVLOG.md           # Detailed technical notes
    │
    └── TithiNityasProj/    # C++20 project
        ├── TithiNityasProj.cpp
        ├── TithiNityasProj.vcxproj
        └── TithiNityasProj.vcxproj.filters

### **Why This Structure?**
- Each **Solution** (.sln) = one learning topic/project domain
- Solutions can contain multiple **Projects** (mixed languages supported)
- Visual Studio Enterprise manages all project types
- Clean separation between different learning topics

---

## 🚀 Current Projects

### **TithiNityasSoln** - Vedic Calendar Calculator (C++20)

A command-line tool for Hindu lunar calendar calculations with Nitya Devi mapping.

**Features:**
- ✨ Multiple operating modes (Interactive, CLI, Batch, Fixed)
- 🌐 IAST (International Alphabet of Sanskrit Transliteration) support
- 🔍 Fuzzy matching with Levenshtein distance
- 🔧 Autocorrect capability
- 📋 JSON output mode for programmatic use
- 🎨 Colored terminal output
- ✅ Built-in test suite
- 🕉️ Nitya Devi mapping (Shukla-Krishna pairs → 15 deities)

**Build:**
```bash
# Visual Studio 2022:
Open TithiNityasSoln/TithiNityasSoln.sln 
Build → Build Solution (Ctrl+Shift+B)

# Command line:
msbuild TithiNityasSoln/TithiNityasSoln.sln /p:Configuration=Release /p:Platform=x64
```

**Usage Examples:**
```bash
cd TithiNityasSoln/x64/Release

# Basic usage:
./TithiNityasProj.exe shukla 11

# With additional info:
./TithiNityasProj.exe krishna ekadashi --show-prevnext

# Autocorrect typos:
./TithiNityasProj.exe shukla ekadshi --autocorrect

# List all tithis:
./TithiNityasProj.exe --list-tithis

# List Nitya Devis:
./TithiNityasProj.exe --list-nityadevis

# JSON output:
./TithiNityasProj.exe shukla 11 --json

# Help:
./TithiNityasProj.exe --help
```

**Technical Highlights:**
- C++20 features: `std::optional`, `std::string_view`, structured bindings
- Cross-platform I/O: TTY detection, Windows Console UTF-8 setup
- Unicode handling: IAST diacritics, proper encoding
- String algorithms: Levenshtein distance for fuzzy matching

---

## 🔧 Development Setup

### **Requirements:**
- Visual Studio 2022 Enterprise
- C++20 toolchain (MSVC 14.30+)
- Windows SDK 10.0+
- Git for Windows
- Python 3.8+ (for future Python projects)
- Go 1.19+ (for future Go projects)
- Qt 6.x (for future Qt projects)

### **Clone and Build:**
```bash
git clone https://github.com/YOUR_USERNAME/CodePlayGroundRepo.git
cd CodePlayGroundRepo
start TithiNityasSoln/TithiNityasSoln.sln
```


---

## 📖 Learning Topics Covered

### **Completed:**
- [x] **C++ Unicode/UTF-8 handling** - Windows console encoding, ASCII vs UTF-8
- [x] **String algorithms** - Levenshtein distance, fuzzy matching
- [x] **IAST transliteration** - Unicode normalization for Sanskrit
- [x] **Cross-platform terminal I/O** - TTY detection, Windows Console API
- [x] **C++20 features** - Optional, string_view, structured bindings
- [x] **CLI design** - Flags, modes, user-friendly error messages

### **Planned:**
- [ ] Data structures implementations (trees, graphs, heaps)
- [ ] Classic algorithms (sorting, searching, dynamic programming)
- [ ] Design patterns (singleton, factory, observer)
- [ ] Concurrency and threading
- [ ] Network programming (sockets, HTTP)
- [ ] GUI development with Qt
- [ ] Python automation scripts
- [ ] Go microservices and CLI tools
- [ ] Web development (full-stack)

---

## 📝 Git Workflow & Conventions

### **Commit Message Format:**
```
<type>: <subject>

[optional body]
```

### **Types:**
- `feat`: New feature or functionality
- `fix`: Bug fix
- `docs`: Documentation only
- `refactor`: Code restructuring (no behavior change)
- `test`: Adding or updating tests
- `chore`: Maintenance (build, configs, dependencies)
- `perf`: Performance improvements
- `learn`: Learning exercise or experiment
- `solve`: Coding challenge solution
- `init`: Initial project setup

### **Examples:**
```bash
git commit -m "feat: Add JSON output mode for programmatic access" 
git commit -m "fix: Resolve Unicode display issue in MinGW terminal" 
git commit -m "learn: Implement Levenshtein distance algorithm" 
git commit -m "solve: LeetCode #1 - Two Sum problem" 
git commit -m "docs: Add usage examples to README"
```

---

## 🤝 About This Repository

This is a **personal learning repository** where I explore programming concepts, practice coding, and experiment with new technologies. 

**Goals:**
- Build a reference library of implementations
- Track learning progress over time
- Practice Git workflow and version control
- Create portfolio pieces
- Experiment without production constraints

**Not Goals:**
- Production-ready code
- Following strict corporate standards
- Backward compatibility
- Comprehensive testing (beyond learning)

---

## 📄 License

MIT License - See [LICENSE](LICENSE) file for full text.

**Personal Project Disclaimer:**  
All code in this repository is personal work created for educational purposes during personal time. This repository and its contents are not affiliated with, endorsed by, or representative of any employer, organization, or company.

---

## 📬 Notes

- **IDE:** Visual Studio 2022 Enterprise
- **OS:** Windows 11
- **Git Account:** Company GitHub account (for Copilot access)
- **Repository Visibility:** Public (educational content only)

---

**Last Updated:** January 24, 2025  
**Languages:** C++, Python, Go, HTML/CSS, Qt  
**Status:** Active learning