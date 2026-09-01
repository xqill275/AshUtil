//Text.h
#pragma once
#include <iostream>
#include <sstream>
#include <string>

namespace AU {

    enum class Colours {
        Black,
        Red,
        Green,
        Yellow,
        Blue,
        Magenta,
        Cyan,
        White,
        Default
    };

    struct ColourCode {
        int foreground;
        int background;
    };

    inline ColourCode GetColourCodes(Colours colour) {
        switch (colour) {
            case Colours::Black:   return {30, 40};
            case Colours::Red:     return {31, 41};
            case Colours::Green:   return {32, 42};
            case Colours::Yellow:  return {33, 43};
            case Colours::Blue:    return {34, 44};
            case Colours::Magenta: return {35, 45};
            case Colours::Cyan:    return {36, 46};
            case Colours::White:   return {37, 47};
            case Colours::Default: return {39, 49};
        }
        return {39, 49}; // unreachable, satisfies -Wreturn-type
    }

    inline void CoutWithForegroundColor(const std::stringstream &message, Colours colour) {
        ColourCode code = GetColourCodes(colour);
        std::cout << "\033[" << code.foreground << "m" << message.str() << "\033[0m\n";
    }
}