/**
 * @file WordleText.h
 * @author Reese Delaney
 * @date December, 6 2026
 * @brief Header file for the WordleText class.
 */

//Includes
#pragma once
#include <cctype>
#include <string>

//Converts a string to uppercase and returns the result. The input string is not modified. Each character in the string is converted to uppercase using std::toupper, which is locale-independent and works for standard ASCII characters.
inline std::string ToUpperCopy(std::string s)
{
    for (char& c : s)
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return s;
}
