#pragma once
#include <iostream>
#include <string>

namespace AU {

    enum class MessageType {
        Success,
        Error,
        Normal,
    };

    inline void LogMessage(const std::string &message, MessageType type) {
        if (type == MessageType::Success) {
            std::cout << "\033[32m" << message << "\033[0m\n";
        } else if (type == MessageType::Error) {
            std::cout << "\033[31m" << message << "\033[0m\n";
        } else {
            std::cout << message << "\n";
        }
    }
}