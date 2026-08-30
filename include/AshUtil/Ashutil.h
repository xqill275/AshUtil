#pragma once
#include "ArgParse.h"
#include "FileParse.h"
namespace AU {
    
    enum MessageType {
        Succsess,
        Error,
        Normal,
    };

    inline void logMessage(std::string message, AU::MessageType MT) {
        if (MT == AU::MessageType::Succsess) {
            std::cout << "\033[32m" << message << "\033[0m\n";
        } else if (MT == AU::MessageType::Error) {
            std::cout << "\033[31m" << message << "\033[0m\n";
        } else {
            std::cout << message << "\n";
        }
    }
}