/*
 * Copyright (C) 2026 Dr. YFish
 * This file under MIT license, feel free to copy, modify
 * NOTE: If you find this code very messy, difficult to read, or disjointed, I'm sorry, I can't help you; that's all I can do.
*/
#ifndef FIH_HPP_INCLUDED
#define FIH_HPP_INCLUDED
// for colorful terminal stuff
#include "./libs/rang.hpp"
// c++ std stuff
#include <string>
#include <iostream>
#include <string_view>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <stdexcept>
#include <ctime>
#include <cstring>
#include <ios>
#include <limits>
// windows.h macros
#if defined(_WIN32)
  #ifndef NOMINMAX
    #define NOMINMAX
  #endif
  #ifndef WIN32_LEAN_AND_MEAN
     #define WIN32_LEAN_AND_MEAN
  #endif
  #ifndef _WIN32_WINNT
    #define _WIN32_WINNT 0x0A00
  #endif
  #include <windows.h>
#endif
// namespace to prevent conflict with other code
namespace fih {
// some important stuff
enum logType {
    Info,
    Debug,
    Warn,
    Error,
    Fatal
};
// color stuff
enum color {
    Green,
    Blue,
    Cyan,
    Gray,
    Red,
    Yellow,
    Magenta,
    Black
};
// style
enum style {
    Bold,
    Dim,
    Italic,
    Underline,
    Blink,
    Rblink,
    Reversed,
    Conceal,
    Crossed
};
// note: Do not call function that has '_' prefix because it's my own convention
inline const char* _enumToString(logType type) {
    switch(type) {
        case Info:
        return "INFO";
        case Debug:
        return "DEBUG";
        case Warn:
        return "WARN";
        case Error:
        return "ERROR";
        case Fatal:
        return "FATAL";
        default:
        return "UNKNOWN";
    }
}
// getCurrentTime like its name, it gets current time, default format is 2026-12-09 12:45:05 (maybe idk)
// you can custom that by call it like this: fih::getCurrentTime("%Y-%m-%d %H:%M");
inline std::string getCurrentTime(const char* fmt = "%Y-%m-%d %H:%M:%S") {
    std::time_t now = std::time(nullptr);
    std::tm tm_buf{};
    #if defined(_WIN32)
        localtime_s(&tm_buf, &now);
    #else
        localtime_r(&now, &tm_buf);
    #endif
    char buf[64];
    if (std::strftime(buf, sizeof(buf), fmt, &tm_buf) == 0) {
        return "";
    }
    return buf;
}
inline void _setFg(color col) {
    switch (col) {
        case Red:
        std::cout << rang::fg::red;
        break;
        case Green:
        std::cout << rang::fg::green;
        break;
        case Blue:
        std::cout << rang::fg::blue;
        break;
        case Gray:
        std::cout << rang::fg::gray;
        break;
        case Cyan:
        std::cout << rang::fg::cyan;
        break;
        case Yellow:
        std::cout << rang::fg::yellow;
        break;
        case Magenta:
        std::cout << rang::fg::magenta;
        break;
        case Black:
        std::cout << rang::fg::black;
        break;
    }
}

/*
    log(type, string text);
    example:
    - log(Info, "Initializing");
    - log(Warn, "Additional deps not found");
*/
inline void log(logType typ, std::string_view text) {
    const char* type = _enumToString(typ);

    #ifdef FIH_ENABLE_TIMESTAMP
        std::string ts = "[" + getCurrentTime() + "] ";
    #else
        std::string ts;
    #endif

    if (typ == Info) {
        std::cout << rang::fg::cyan << ts << "[" << type << "]: " << text << rang::fg::reset << '\n';

    }
    else if (typ == Error || typ == Fatal) {
        std::cerr << rang::fg::red << ts << "[" << type << "]: " << text << rang::fg::reset << '\n';
    }
    else if (typ == Warn) {
        std::cout << rang::fg::yellow << ts << "[" << type << "]: " << text << rang::fg::reset << '\n';
    }
    else {
        std::cout << rang::fg::gray << ts << "[" << type << "]: " << text << rang::fg::reset << '\n';
    }
}
/*
    quit(int code) will flushs stdout, stderr then call std::exit(code)
    it WON'T call destructor, prefer return value or exit in main() instead
    [[noreturn]] helps us prevent warnings, logic bugs, etc.
*/
[[noreturn]] inline void quit(int code) {
    std::cout << rang::fg::reset << rang::style::reset << rang::bg::reset;
    std::cout.flush();
    std::cerr.flush();
    std::exit(code);
}
inline void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
// ask()
// usage: std::string name = ask("What's your name");
inline std::string ask(std::string_view question) {
    std::cout << rang::fg::green << question << rang::fg::reset << "\n";
    std::cout << "> ";
    std::string answer;
    if (!std::getline(std::cin, answer)) {
        clearInput();
        return "";
    }
    return answer;
}
// print colorful
inline void printc(std::string_view msg, color col) {
    _setFg(col);
    std::cout << msg << rang::fg::reset;
}
// print colorful line, it calls printc and adds newline
// usage: printc("text", Red);
inline void printcl(std::string_view msg, color col) {
    printc(msg, col);
    std::cout <<'\n';
}
/*
    setBg(), make your console background coorful
    logic: you know, it's simple
*/
inline void setBg(color col) {
    switch (col) {
        case Red:
        std::cout << rang::bg::red;
        break;
        case Green:
        std::cout << rang::bg::green;
        break;
        case Blue:
        std::cout << rang::bg::blue;
        break;
        case Gray:
        std::cout << rang::bg::gray;
        break;
        case Cyan:
        std::cout << rang::bg::cyan;
        break;
        case Yellow:
        std::cout << rang::bg::yellow;
        break;
        case Magenta:
        std::cout << rang::bg::magenta;
        break;
        case Black:
        std::cout << rang::bg::black;
        break;
    }
}
inline void resetBg() {
    std::cout << rang::bg::reset;
}
inline void setFg(color col) {
    _setFg(col);
}
inline void resetAll() {
    std::cout << rang::bg::reset << rang::fg::reset << rang::style::reset;
    std::cerr << rang::bg::reset << rang::fg::reset << rang::style::reset;
}
/*
    delayFor* (millisec & sec)
    although < 0 just ok but i don't want it lol
*/
inline void delayForMillisec(int ms) {
    if (ms >= 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    } else {
        throw std::invalid_argument("Delay argument must be >= 0, got " + std::to_string(ms));
    }
}

inline void delayForSec(int sec) {
    if (sec >= 0) {
        std::this_thread::sleep_for(std::chrono::seconds(sec));
    } else {
        throw std::invalid_argument("Delay argument must be >= 0, got " + std::to_string(sec));
    }
}
/*
    printAnim()
    will prints the message out screen with typing animation
*/
inline void printAnim(std::string_view msg, int mspc) {
    for (char c : msg) {
        std::cout << c << std::flush;
        if (mspc > 0) {
            delayForMillisec(mspc);
        }
    }
    std::cout << '\n';
}
#if defined(_WIN32)
inline void enableANSI() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#endif
inline void clearConsole() {
    #if defined(_WIN32)
        enableANSI();
    #endif
    std::cout << "\033[2J\033[1;1H" << std::flush;
}
[[noreturn]] inline void abort() {
    std::cerr << rang::fg::red << "Aborted.\n";
    resetAll();
    std::cout.flush();
    std::cerr.flush();
    std::abort();
}
inline void resetFg() {
    std::cout << rang::fg::reset;
}
inline void setStyle(style s) {
    switch (s) {
        case Bold:
        std::cout << rang::style::bold;
        break;
        case Dim:
        std::cout << rang::style::dim;
        break;
        case Italic:
        std::cout << rang::style::italic;
        break;
        case Underline:
        std::cout << rang::style::underline;
        break;
        case Blink:
        std::cout << rang::style::blink;
        break;
        case Rblink:
        std::cout << rang::style::rblink;
        break;
        case Reversed:
        std::cout << rang::style::reversed;
        break;
        case Conceal:
        std::cout << rang::style::conceal;
        break;
        case Crossed:
        std::cout << rang::style::crossed;
        break;
    }
}
inline void resetStyle() {
    std::cout << rang::style::reset;
}
inline void waitForEnter(std::string_view prompt) {
    std::cout << rang::style::dim << prompt << rang::style::reset << std::flush;
    clearInput();
    std::cin.get();
}

} // namespace fih
#endif // FIH_HPP_INCLUDED
