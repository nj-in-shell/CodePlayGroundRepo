// types.h
// Core data structures and types for the Tithi-Paksha library
// 
// This header contains all fundamental types used throughout the library:
// - Paksha enum (Shukla/Krishna lunar fortnight)
// - TithiResult (parsed tithi with number and name)
// - NityaDeviInfo (Nitya Devi mapping information)
// - OneResult (complete computation result)
// - ParseDiag (parsing diagnostics and suggestions)
//
// Also includes application metadata constants.

#pragma once

#include <cstdint>
#include <optional>
#include <string>

namespace tithi {

// =================== Application Metadata ===================
inline constexpr auto APP_NAME = "tithi-paksha";
inline constexpr auto APP_VERSION = "2.0.0";  // Updated for modular architecture

// =================== Core Enums ===================

/// @brief Represents the lunar fortnight (Paksha)
/// Shukla = waxing moon (bright fortnight), Krishna = waning moon (dark fortnight)
enum class Paksha : std::uint8_t {
    Shukla,   ///< Waxing moon phase (bright fortnight)
    Krishna   ///< Waning moon phase (dark fortnight)
};

// =================== Result Structures ===================

/// @brief Represents a parsed tithi with its number and canonical name
struct TithiResult {
    int number;        ///< Tithi number (1-15)
    std::string canonicalName;   ///< Canonical name (e.g., "Ekadashi", "Purnima")
};

/// @brief Information about a Nitya Devi
/// Each Nitya Devi corresponds to a Shukla-Krishna tithi pair (e.g., Shukla 1 - Krishna 15)
struct NityaDeviInfo {
    int index;            ///< Nitya Devi index (1-15) according to the traditional table order
    std::string name;     ///< Full name (e.g., "Sri Kameswari Nityadevi")
    int shuklaTithi;      ///< Corresponding Shukla Paksha tithi number (equals index)
    int krishnaTithi;     ///< Corresponding Krishna Paksha tithi number (equals 16 - index)
};

/// @brief Diagnostic information from parsing (suggestions, hints)
struct ParseDiag {
    std::optional<std::string> suggestion;  ///< Suggested correction (e.g., "Did you mean 'Ekadashi'?")
    std::optional<std::string> hint;        ///< Additional hint for the user
};

/// @brief Complete result of a Paksha+Tithi computation
/// Contains parsed inputs, results, and any error/diagnostic information
struct OneResult {
    Paksha paksha;   ///< Parsed Paksha (Shukla/Krishna)
    std::string pakshaInput;    ///< Original Paksha input string
    std::string tithiInput;    ///< Original Tithi input string
    std::optional<TithiResult> tithi;       ///< Parsed tithi (if successful)
    std::optional<std::string> error;  ///< Error message (if parsing failed)
    ParseDiag diag;   ///< Diagnostic information (suggestions/hints)
    std::optional<NityaDeviInfo> nitya;  ///< Corresponding Nitya Devi (if successful)
};

} // namespace tithi
