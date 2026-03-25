// data.cpp
// Implementation of canonical data tables and lookup functions
//
// This file contains the actual data definitions for tithi names, synonyms,
// and Nitya Devi mappings. All functions use Meyer's singleton pattern
// (function-local static) to ensure thread-safe initialization and efficient access.

#include "tithi/data.h"
#include <algorithm>

namespace tithi {

// =================== Canonical Tithi Names (1-14) ===================

const std::vector<std::string>& canonicalTithiNames1to14() {
    // Static local variable ensures single initialization (thread-safe in C++11+)
    static const std::vector<std::string> names = {
        "Pratipada",   // 1st tithi
        "Dwitiya",     // 2nd tithi
        "Tritiya",     // 3rd tithi
  "Chaturthi",   // 4th tithi
 "Panchami",    // 5th tithi
   "Shashthi",    // 6th tithi
      "Saptami",     // 7th tithi
        "Ashtami",     // 8th tithi
    "Navami",      // 9th tithi
        "Dashami", // 10th tithi
    "Ekadashi",    // 11th tithi
        "Dwadashi",    // 12th tithi
        "Trayodashi",  // 13th tithi
        "Chaturdashi"  // 14th tithi
    };
  return names;
}

// =================== Tithi Synonyms (1-14) ===================

const std::unordered_map<std::string, int>& tithiBaseSynonyms() {
  // Comprehensive synonym map including regional variations and common misspellings
    // All keys are normalized (lowercase, alphanumeric only)
    static const std::unordered_map<std::string, int> map = {
        // Tithi 1: Pratipada
        {"pratipada", 1}, {"prathama", 1}, {"pratham", 1}, {"prathamai", 1},
        
  // Tithi 2: Dwitiya
        {"dwitiya", 2}, {"dvitiya", 2}, {"dwithiya", 2}, {"dooj", 2}, 
        {"dutiya", 2}, {"dwiteeya", 2},
        
        // Tithi 3: Tritiya
        {"tritiya", 3}, {"trutya", 3}, {"teej", 3},
        
        // Tithi 4: Chaturthi
        {"chaturthi", 4}, {"chauth", 4}, {"ganeshchaturthi", 4},
      
        // Tithi 5: Panchami
        {"panchami", 5}, {"panchmi", 5},
   
        // Tithi 6: Shashthi
   {"shashthi", 6}, {"shashti", 6}, {"sashti", 6}, {"shasti", 6},
        
 // Tithi 7: Saptami
        {"saptami", 7},
        
   // Tithi 8: Ashtami
        {"ashtami", 8}, {"ashtmi", 8},
        
        // Tithi 9: Navami
        {"navami", 9},
        
        // Tithi 10: Dashami
        {"dashami", 10}, {"dasami", 10}, {"vijayadashami", 10}, {"dussehra", 10},
      
      // Tithi 11: Ekadashi
        {"ekadashi", 11}, {"ekadasi", 11}, {"ekadashee", 11},
        
        // Tithi 12: Dwadashi
        {"dwadashi", 12}, {"dvadashi", 12}, {"dwadasi", 12}, {"dvadasi", 12},
    
    // Tithi 13: Trayodashi
        {"trayodashi", 13}, {"tryodashi", 13}, {"trayodasi", 13}, {"dhanteras", 13},
        
        // Tithi 14: Chaturdashi
      {"chaturdashi", 14}, {"chaturdasi", 14}, {"narakachaturdashi", 14}, 
        {"kali-chaudash", 14}
    };
    return map;
}

// =================== 15th Tithi Synonyms ===================

const std::vector<std::string>& shukla15Synonyms() {
    // Purnima (Full Moon) - Shukla Paksha 15th tithi synonyms
    static const std::vector<std::string> synonyms = {
 "purnima", "poornima", "pournami", "pournima", 
        "pornima", "pouranmi", "pournmi"
    };
    return synonyms;
}

const std::vector<std::string>& krishna15Synonyms() {
 // Amavasya (New Moon) - Krishna Paksha 15th tithi synonyms
    static const std::vector<std::string> synonyms = {
     "amavasya", "amavas", "amavasai", "amavasi", "amabasya"
    };
    return synonyms;
}

// =================== All Tithi Tokens (for Fuzzy Matching) ===================

std::vector<std::pair<std::string, int>> allTithiTokens() {
// Aggregate all tithi synonyms for comprehensive fuzzy matching
    std::vector<std::pair<std::string, int>> tokens;
    
    // Reserve space to avoid reallocations
    tokens.reserve(50);  // Approximate total count
    
    // Add base synonyms (1-14)
    for (const auto& [synonym, number] : tithiBaseSynonyms()) {
        tokens.emplace_back(synonym, number);
    }
    
    // Add Shukla 15 (Purnima) synonyms
for (const auto& synonym : shukla15Synonyms()) {
        tokens.emplace_back(synonym, 15);
    }
    
    // Add Krishna 15 (Amavasya) synonyms
    for (const auto& synonym : krishna15Synonyms()) {
        tokens.emplace_back(synonym, 15);
    }
    
    // Add normalized canonical names (1-14)
    // Note: Normalization removes IAST diacritics and converts to lowercase
    const auto& canonical = canonicalTithiNames1to14();
    for (int i = 1; i <= 14; ++i) {
        // Simplified normalization: lowercase + alphanumeric only
        std::string normalized;
        for (unsigned char ch : canonical[i - 1]) {
   if (std::isalnum(ch)) {
             normalized.push_back(static_cast<char>(std::tolower(ch)));
         }
        }
  if (!normalized.empty()) {
   tokens.emplace_back(normalized, i);
        }
    }
    
    return tokens;
}

// =================== Nitya Devi Names ===================

const std::vector<std::string>& nityaDeviNames() {
    // The 15 Nitya Devis in traditional order
    // Index 0 = Nitya 1 (Shukla 1 - Krishna 15 pair)
    // Index 14 = Nitya 15 (Shukla 15 - Krishna 1 pair)
    static const std::vector<std::string> names = {
        "Sri Kameswari Nityadevi",  // Nitya 1:  Shukla 1  – Krishna 15
        "Sri Bhagamalinee Nityadevi",      // Nitya 2:  Shukla 2  – Krishna 14
        "Sri Nityaklinna Nityadevi",         // Nitya 3:  Shukla 3  – Krishna 13
        "Sri Bherunda Nityadevi",   // Nitya 4:  Shukla 4  – Krishna 12
    "Sri Vahnivasinee Nityadevi",        // Nitya 5:  Shukla 5  – Krishna 11
        "Sri Vajreshwaree Nityadevi",    // Nitya 6:  Shukla 6  – Krishna 10
        "Sri Shivadootee (Shiva Dooti) Nityadevi",  // Nitya 7:  Shukla 7  – Krishna 9
        "Sri Twarita Nityadevi",     // Nitya 8:  Shukla 8  – Krishna 8
    "Sri Kulasundaree Nityadevi",        // Nitya 9:  Shukla 9  – Krishna 7
        "Sri Nitya Nityadevi",        // Nitya 10: Shukla 10 – Krishna 6
    "Sri Neelapataka Nityadevi",         // Nitya 11: Shukla 11 – Krishna 5
     "Sri Vijaya Nitya Nityadevi",     // Nitya 12: Shukla 12 – Krishna 4
        "Sri Sarvamangala Nityadevi", // Nitya 13: Shukla 13 – Krishna 3
        "Sri Jvalamalini Nityadevi",         // Nitya 14: Shukla 14 – Krishna 2
        "Sri Chitra Nityadevi"    // Nitya 15: Shukla 15 – Krishna 1
    };
    return names;
}

} // namespace tithi
