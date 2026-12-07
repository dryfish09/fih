#define CATCH_CONFIG_MAIN
#include "../src/libs/catch.hpp"
#include "../src/libs/rang.hpp"
#include "../src/fih.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <typeinfo>
#include <utility>

using namespace fih;

// ============================================================
// Platform detection
// ============================================================
#if !defined(_WIN32)
#  define HAS_ANSI_ESCAPES 1
#else
#  define HAS_ANSI_ESCAPES 0
#endif

// ============================================================
// Stream capture helpers (RAII)
// ============================================================
struct CoutCapture {
    std::ostringstream oss;
    std::streambuf* old;
    CoutCapture() : old(std::cout.rdbuf(oss.rdbuf())) {}
    ~CoutCapture() { std::cout.rdbuf(old); }
    CoutCapture(const CoutCapture&)            = delete;
    CoutCapture& operator=(const CoutCapture&) = delete;

    std::string str() {
        std::cout.flush();
        return oss.str();
    }
};

struct CerrCapture {
    std::ostringstream oss;
    std::streambuf* old;
    CerrCapture() : old(std::cerr.rdbuf(oss.rdbuf())) {}
    ~CerrCapture() { std::cerr.rdbuf(old); }
    CerrCapture(const CerrCapture&)            = delete;
    CerrCapture& operator=(const CerrCapture&) = delete;

    std::string str() {
        std::cerr.flush();
        return oss.str();
    }
};

struct CinRedirect {
    std::istringstream iss;
    std::streambuf* old;
    explicit CinRedirect(const std::string& input)
        : iss(input), old(std::cin.rdbuf(iss.rdbuf())) {}
    ~CinRedirect() { std::cin.rdbuf(old); }
    CinRedirect(const CinRedirect&)            = delete;
    CinRedirect& operator=(const CinRedirect&) = delete;
};

// Gộp cả 3 stream vào một struct.
struct CaptureAll {
    CoutCapture out;
    CerrCapture err;
    CinRedirect in;

    explicit CaptureAll(const std::string& stdin_data = "")
        : in(stdin_data) {}
};

// ============================================================
// rang: force ANSI on non-Windows even when stdout is not a TTY.
// ============================================================
struct ForceColor {
    ForceColor()  { rang::setControlMode(rang::control::Force); }
    ~ForceColor() { rang::setControlMode(rang::control::Auto); }
    ForceColor(const ForceColor&)            = delete;
    ForceColor& operator=(const ForceColor&) = delete;
};

// ============================================================
// Assertion helpers
// ============================================================
inline void requireContains(const std::string& haystack, const std::string& needle) {
    INFO("haystack = [" << haystack << "]");
    INFO("needle   = [" << needle   << "]");
    REQUIRE(haystack.find(needle) != std::string::npos);
}

inline void requireNotContains(const std::string& haystack, const std::string& needle) {
    INFO("haystack = [" << haystack << "]");
    INFO("needle   = [" << needle   << "]");
    REQUIRE(haystack.find(needle) == std::string::npos);
}

inline void requireEndsWith(const std::string& s, char c) {
    INFO("string = [" << s << "]");
    REQUIRE_FALSE(s.empty());
    REQUIRE(s.back() == c);
}

inline void requireStartsWith(const std::string& s, const std::string& prefix) {
    INFO("string = [" << s << "]");
    INFO("prefix = [" << prefix << "]");
    REQUIRE(s.rfind(prefix, 0) == 0);
}

inline void requireHasAnsiEscape(const std::string& s) {
#if HAS_ANSI_ESCAPES
    INFO("string = [" << s << "]");
    REQUIRE(s.find("\033[") != std::string::npos);
#else
    (void)s;
#endif
}

template <typename Ex, typename Fn>
void requireThrowsWithMessage(Fn&& fn, const std::string& substr) {
    try {
        std::forward<Fn>(fn)();
        FAIL("expected " << typeid(Ex).name() << " but nothing was thrown");
    } catch (const Ex& e) {
        INFO("what() = [" << e.what() << "]");
        REQUIRE(std::string(e.what()).find(substr) != std::string::npos);
    } catch (...) {
        FAIL("wrong exception type thrown (expected " << typeid(Ex).name() << ")");
    }
}

// ============================================================
// log
// ============================================================
TEST_CASE("log routes by severity", "[log]") {
    SECTION("Info goes to stdout, not stderr") {
        CaptureAll cap;
        log(Info, "hello");
        requireContains(cap.out.str(), "INFO");
        requireContains(cap.out.str(), "hello");
        REQUIRE(cap.err.str().empty());
    }
    SECTION("Debug goes to stdout, not stderr") {
        CaptureAll cap;
        log(Debug, "dbg");
        requireContains(cap.out.str(), "DEBUG");
        requireContains(cap.out.str(), "dbg");
        REQUIRE(cap.err.str().empty());
    }
    SECTION("Warn goes to stdout, not stderr") {
        CaptureAll cap;
        log(Warn, "careful");
        requireContains(cap.out.str(), "WARN");
        requireContains(cap.out.str(), "careful");
        REQUIRE(cap.err.str().empty());
    }
    SECTION("Error goes to stderr, not stdout") {
        CaptureAll cap;
        log(Error, "oops");
        requireContains(cap.err.str(), "ERROR");
        requireContains(cap.err.str(), "oops");
        REQUIRE(cap.out.str().empty());
    }
    SECTION("Fatal goes to stderr, not stdout") {
        CaptureAll cap;
        log(Fatal, "dead");
        requireContains(cap.err.str(), "FATAL");
        requireContains(cap.err.str(), "dead");
        REQUIRE(cap.out.str().empty());
    }
}

TEST_CASE("log output ends with a newline", "[log]") {
    CaptureAll cap;
    log(Info, "x");
    requireEndsWith(cap.out.str(), '\n');
}

TEST_CASE("log with empty message still emits prefix and newline", "[log]") {
    CaptureAll cap;
    log(Info, "");
    requireContains(cap.out.str(), "INFO");
    requireEndsWith(cap.out.str(), '\n');
}

// ============================================================
// delay
// ============================================================
TEST_CASE("delayForMillisec throws on negative ms", "[delay]") {
    REQUIRE_THROWS_AS(delayForMillisec(-9), std::invalid_argument);
    REQUIRE_THROWS_AS(delayForMillisec(-1), std::invalid_argument);
}

TEST_CASE("delayForSec throws on negative sec", "[delay]") {
    REQUIRE_THROWS_AS(delayForSec(-9), std::invalid_argument);
    REQUIRE_THROWS_AS(delayForSec(-5), std::invalid_argument);
}

TEST_CASE("delayForMillisec accepts zero", "[delay]") {
    REQUIRE_NOTHROW(delayForMillisec(0));
}

TEST_CASE("delayForSec accepts zero", "[delay]") {
    REQUIRE_NOTHROW(delayForSec(0));
}

TEST_CASE("delayForMillisec does not throw when ms > 0", "[delay]") {
    REQUIRE_NOTHROW(delayForMillisec(1));
}

TEST_CASE("delayForSec exception message contains the invalid value", "[delay]") {
    requireThrowsWithMessage<std::invalid_argument>(
        [] { delayForSec(-7); }, "-7");
}

TEST_CASE("delayForMillisec exception message contains the invalid value", "[delay]") {
    requireThrowsWithMessage<std::invalid_argument>(
        [] { delayForMillisec(-42); }, "-42");
}

// ============================================================
// print colored
// ============================================================
TEST_CASE("printc writes text with no trailing newline", "[color]") {
    ForceColor fc;
    CaptureAll cap;
    printc("hi", Red);

    auto s = cap.out.str();
    requireContains(s, "hi");
    REQUIRE_FALSE(s.empty());
    REQUIRE(s.back() != '\n');
    requireHasAnsiEscape(s);
}

TEST_CASE("printcl writes text with a trailing newline", "[color]") {
    ForceColor fc;
    CaptureAll cap;
    printcl("hi", Blue);

    auto s = cap.out.str();
    requireContains(s, "hi");
    requireEndsWith(s, '\n');
    requireHasAnsiEscape(s);
}

TEST_CASE("printc/printcl handle empty strings", "[color]") {
    ForceColor fc;
    {
        CaptureAll cap;
        printc("", Red);
        REQUIRE(cap.out.str().find('\n') == std::string::npos);
    }
    {
        CaptureAll cap;
        printcl("", Red);
        requireEndsWith(cap.out.str(), '\n');
    }
}

TEST_CASE("printc with embedded newline does not append another", "[color]") {
    ForceColor fc;
    CaptureAll cap;
    printc("a\nb", Red);
    auto s = cap.out.str();
    REQUIRE_FALSE(s.empty());
    REQUIRE(s.back() != '\n');
}

TEST_CASE("setBg followed by resetBg emits ANSI", "[color]") {
    ForceColor fc;
    CaptureAll cap;
    setBg(Cyan);
    resetBg();
    requireHasAnsiEscape(cap.out.str());
}

TEST_CASE("resetAll emits ANSI", "[color]") {
    ForceColor fc;
    CaptureAll cap;
    resetAll();
    requireHasAnsiEscape(cap.out.str());
}

// ============================================================
// ask
// ============================================================
TEST_CASE("ask returns the user's input", "[ask]") {
    CaptureAll cap("Alice\n");
    REQUIRE(ask("Name?") == "Alice");
}

TEST_CASE("ask returns empty string on blank line", "[ask]") {
    CaptureAll cap("\n");
    REQUIRE(ask("Name?") == "");
}

TEST_CASE("ask returns empty string on EOF", "[ask]") {
    CaptureAll cap("");   // empty stream -> getline fails
    REQUIRE(ask("Name?") == "");
}

TEST_CASE("ask preserves surrounding spaces", "[ask]") {
    CaptureAll cap("  Alice Smith  \n");
    REQUIRE(ask("Name?") == "  Alice Smith  ");
}

TEST_CASE("ask prints the question to stdout, not stderr", "[ask]") {
    CaptureAll cap("x\n");
    ask("Name?");
    requireContains(cap.out.str(), "Name?");
    REQUIRE(cap.err.str().empty());
}

TEST_CASE("ask handles a long line without truncation", "[ask]") {
    std::string long_input(5000, 'a');
    CaptureAll cap(long_input + "\n");
    REQUIRE(ask("Name?") == long_input);
}

// ============================================================
// clearConsole
// ============================================================
TEST_CASE("clearConsole emits ANSI clear screen", "[console]") {
    CaptureAll cap;
    clearConsole();
#if HAS_ANSI_ESCAPES
    requireContains(cap.out.str(), "\033[2J");
    requireContains(cap.out.str(), "\033[1;1H");
#endif
}

// ============================================================
// printAnim
// ============================================================
TEST_CASE("printAnim with zero delay prints instantly and ends with newline", "[anim]") {
    CaptureAll cap;
    printAnim("abc", 0);
    REQUIRE(cap.out.str() == "abc\n");
}

TEST_CASE("printAnim with negative delay prints without sleeping", "[anim]") {
    // Contract: negative delay is treated as zero (no sleep).
    CaptureAll cap;
    printAnim("abc", -1);
    REQUIRE(cap.out.str() == "abc\n");
}

TEST_CASE("printAnim preserves message content", "[anim]") {
    CaptureAll cap;
    printAnim("hello", 0);
    requireContains(cap.out.str(), "hello");
}

TEST_CASE("printAnim with empty message prints only a newline", "[anim]") {
    CaptureAll cap;
    printAnim("", 0);
    REQUIRE(cap.out.str() == "\n");
}

TEST_CASE("printAnim preserves UTF-8 content", "[anim]") {
    CaptureAll cap;
    printAnim("héllo", 0);
    requireContains(cap.out.str(), "héllo");
    requireEndsWith(cap.out.str(), '\n');
}

// ============================================================
// time
// ============================================================
TEST_CASE("getCurrentTime returns a non-empty string", "[time]") {
    auto s = getCurrentTime();
    REQUIRE_FALSE(s.empty());
    // Contract: at least looks like a timestamp, not a random blob.
    REQUIRE(s.find(':') != std::string::npos);
}

// ============================================================
// fg & style
// ============================================================
TEST_CASE("setFg/resetFg and setStyle/resetStyle emit ANSI", "[color][style]") {
    ForceColor fc;
    CaptureAll cap;
    setFg(Red);
    resetFg();
    setStyle(Bold);
    resetStyle();
    requireHasAnsiEscape(cap.out.str());
}

TEST_CASE("resetFg and resetStyle are idempotent", "[color][style]") {
    ForceColor fc;
    CaptureAll cap;
    resetFg();
    resetFg();
    resetStyle();
    resetStyle();
    // Không crash là đủ; ANSI vẫn phải được emit.
    requireHasAnsiEscape(cap.out.str());
}
