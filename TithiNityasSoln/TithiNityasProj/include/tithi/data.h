// data.h
// Canonical data tables and lookup functions for Tithi-Paksha library
//
// This module contains all reference data:
// - Canonical tithi names (Pratipada, Dwitiya, ..., Chaturdashi)
// - Tithi synonyms and alternate spellings (for fuzzy matching)
// - Purnima/Amavasya synonyms (15th tithi names)
// - Nitya Devi names (15 goddesses mapped to Shukla-Krishna pairs)
//
// All data is returned as const references to static storage for efficiency.
// Uses Meyer's singleton pattern (function-local static) for thread-safe initialization.

#pragma once

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace tithi {

// =================== Canonical Tithi Names ===================

/// @brief Returns canonical names for tithis 1-14
/// @return Vector of 14 canonical tithi names (Pratipada, Dwitiya, ..., Chaturdashi)
/// @note Names follow IAST transliteration conventions
const std::vector<std::string>& canonicalTithiNames1to14();

// =================== Tithi Synonyms (for Parsing) ===================

/// @brief Returns synonym map for tithis 1-14 (normalized lowercase)
/// @return Map of normalized synonym → tithi number (1-14)
/// @details Includes common alternate spellings and regional variations
///          Example: "ekadasi" → 11, "dooj" → 2, "teej" → 3
const std::unordered_map<std::string, int>& tithiBaseSynonyms();

/// @brief Returns synonyms for Shukla Paksha 15th tithi (Purnima/Full Moon)
/// @return Vector of normalized Purnima synonyms (purnima, poornima, pournami, etc.)
const std::vector<std::string>& shukla15Synonyms();

/// @brief Returns synonyms for Krishna Paksha 15th tithi (Amavasya/New Moon)
/// @return Vector of normalized Amavasya synonyms (amavasya, amavas, amavasai, etc.)
const std::vector<std::string>& krishna15Synonyms();

/// @brief Returns all tithi tokens (base + 15th synonyms) for fuzzy matching
/// @return Vector of (normalized_token, tithi_number) pairs
/// @details Aggregates all synonyms including canonical names for comprehensive search
std::vector<std::pair<std::string, int>> allTithiTokens();

// =================== Nitya Devi Names ===================

/// @brief Returns the 15 Nitya Devi names in traditional order
/// @return Vector of 15 Nitya Devi full names (e.g., "Sri Kameswari Nityadevi")
/// @details Index 0 = Nitya 1 (Shukla 1 - Krishna 15), ..., Index 14 = Nitya 15 (Shukla 15 - Krishna 1)
const std::vector<std::string>& nityaDeviNames();

} // namespace tithi
