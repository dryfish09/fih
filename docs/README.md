# `fih` API Reference

> **Note:** This library is in development. APIs may change.

* **Header:** `#include "fih.hpp"`
* **Namespace:** `fih`
* **Standard:** C++17+
* **Platform:** Linux/MacOS/Windows

---

## Table of Contents

* [Enums](#enums)
  * [`logType`](#logtype)
  * [`color`](#color)
  * [`style`](#style)
* [Logging](#logging)
  * [`log`](#log)
  * [`FIH_ENABLE_TIMESTAMP`](#fih_enable_timestamp)
* [Program Control](#program-control)
  * [`quit`](#quit)
* [Input](#input)
  * [`ask`](#ask)
  * [`waitForEnter`][#waitForEnter]
  * [`clearInput`](#clearInput)
* [Color Output](#color-output)
  * [`printc`](#printc)
  * [`printcl`](#printcl)
  * [`setFg`](#setfg)
  * [`resetFg`](#resetfg)
  * [`setBg`](#setbg)
  * [`resetBg`](#resetbg)
  * [`setStyle`](#setstyle)
  * [`resetStyle`](#resetstyle)
  * [`resetAll`](#resetall)
* [Timing](#timing)
  * [`delayForMillisec`](#delayformillisec)
  * [`delayForSec`](#delayforsec)
  * [`printAnim`](#printanim)
* [Console Control](#console-control)
  * [`clearConsole`](#clearconsole)
  * [`enableANSI`](#enableansi)
* [Time](#time)
  * [`getCurrentTime`](#getcurrenttime)
* [Notes](#notes)

---

## Enums

### `logType`

Log severity levels used by [`log`](#log).

```cpp
enum logType {
    Info,
    Debug,
    Warn,
    Error,
    Fatal
};
```

| Value | Output Stream | Color |
| :--- | :--- | :--- |
| `Info` | `stdout` | Cyan |
| `Debug` | `stdout` | Gray |
| `Warn` | `stdout` | Yellow |
| `Error` | `stderr` | Red |
| `Fatal` | `stderr` | Red |

---

### `color`

Terminal foreground/background colors.

```cpp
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
```

Used by `printc`, `printcl`, `setFg`, and `setBg`.

---

### `style`

Terminal text styles.

```cpp
enum style {
    Bold,
    Dim,
    Italic,
    Underline,
    Blink,
    Rblink,     // rapid blink
    Reversed,
    Conceal,
    Crossed
};
```

Used by `setStyle`.

---

## Logging

### `log`

```cpp
void log(logType typ, std::string_view text);
```

Prints a formatted log message: `[TYPE: text]`.

* `Info`, `Debug`, `Warn` → `stdout`
* `Error`, `Fatal` → `stderr`

If [`FIH_ENABLE_TIMESTAMP`](#fih_enable_timestamp) is defined **before** including `fih.hpp`, a timestamp prefix is prepended: `[YYYY-MM-DD HH:MM:SS] [TYPE]: text`.

**Example:**

```cpp
fih::log(fih::Info, "Initializing");
fih::log(fih::Warn, "Additional deps not found");
fih::log(fih::Error, "Failed to open file");

// With FIH_ENABLE_TIMESTAMP defined:
// [2026-12-18 14:30:05] [INFO]: Initializing
```

---

### `FIH_ENABLE_TIMESTAMP`

Compile-time macro that enables timestamp prefixes in [`log`](#log) output.

**Definition:** Must be defined **before** `#include "fih.hpp"` — the check is done at compile time inside `log()`.

```cpp
#define FIH_ENABLE_TIMESTAMP
#include "fih.hpp"

fih::log(fih::Info, "Hello");
// → [2026-12-18 14:30:05] [INFO]: Hello
```

If **not** defined, `log()` behaves as before (no timestamp).

**Notes:**

* Uses [`getCurrentTime`](#getcurrenttime) with its default format (`"%Y-%m-%d %H:%M:%S"`).
* Timestamp string is built per-call (small overhead). Timestamp is **not** cached between calls.
* Timestamp is printed in the same color as the log line (cyan/yellow/gray/red), not separately styled.
* The `Debug` level currently falls into the `else` branch (gray) and also receives the timestamp.

---

## Program Control

### `quit`

```cpp
[[noreturn]] void quit(int code);
```

Flushes `stdout` and `stderr`, then calls `std::exit(code)`.

> **Warning:** Destructors of local (automatic storage) objects are not run. Destructors of static/global objects are run, and `std::atexit` handlers are called. If your cleanup relies on RAII, prefer returning from `main()` instead of calling `quit()`.

**Example:**

```cpp
fih::quit(0);
fih::quit(1); // error exit
```

---

## Input

### `ask`

```cpp
std::string ask(std::string_view question);
```

Prints `question` (green) and reads one line from `stdin`.

* Returns the user's input without trailing newline.
* Returns `""` on input failure (EOF).

**Example:**

```cpp
std::string name = fih::ask("What's your name?");
```

### `waitForEnter`
```cpp
void waitForEnter(std::string_view prompt);
```

Waits for enter or something else.
* Call `std::cin.get` — only gets one character (include Enter)

**Example:**
```cpp
fih::waitForEnter("Press any key to continue...");
```

### `clearInput`
```cpp
void clearInput();
```

Reset all input stuff (cache, etc.) by calling `cin.ignore` and `cin.clear`

**Example:**
```cpp
std::string x;
std::cin >> x;
// then you want to clear it, call:
fih::clearInput();
```
---

## Color Output

### `printc`

```cpp
void printc(std::string_view msg, color col);
```

Prints `msg` in the given foreground color, then resets color.

**Example:**

```cpp
fih::printc("Hello", fih::Red);
```

---

### `printcl`

```cpp
void printcl(std::string_view msg, color col);
```

Same as `printc`, but appends a newline.

**Example:**

```cpp
fih::printcl("Hello", fih::Red);
```

---

### `setFg`

```cpp
void setFg(color col);
```

Sets the foreground color persistently (until `resetFg` or `resetAll`).

---

### `resetFg`

```cpp
void resetFg();
```

Resets foreground color to default.

---

### `setBg`

```cpp
void setBg(color col);
```

Sets the background color persistently.

**Example:**

```cpp
fih::setBg(fih::Blue);
std::cout << "Blue background\n";
fih::resetBg();
```

---

### `resetBg`

```cpp
void resetBg();
```

Resets background color to default.

---

### `setStyle`

```cpp
void setStyle(style s);
```

Sets a text style (bold, italic, underline, etc.).

> **Warning:** May not work correctly on old terminals/devices.

**Example:**

```cpp
fih::setStyle(fih::Bold);
std::cout << "Bold text\n";
fih::resetStyle();
```

---

### `resetStyle`

```cpp
void resetStyle();
```

Resets text style to default.

---

### `resetAll`

```cpp
void resetAll();
```

Resets foreground, background, and style at once.

---

## Timing

### `delayForMillisec`

```cpp
void delayForMillisec(int ms);
```

Sleeps for `ms` milliseconds.

* Throws `std::invalid_argument` if `ms` is less than 0.

---

### `delayForSec`

```cpp
void delayForSec(int sec);
```

Sleeps for `sec` seconds.

* Throws `std::invalid_argument` if `sec` is less than 0.

---

### `printAnim`

```cpp
void printAnim(std::string_view msg, int mspc);
```

Prints `msg` with a typing animation, pausing `mspc` milliseconds between characters.

* If `mspc` is less than or equal to 0, prints instantly (no delay).
* Appends a newline at the end.

**Example:**

```cpp
fih::printAnim("Hello, world!", 50); // 50ms per char
```

---

## Console Control

### `clearConsole`

```cpp
void clearConsole();
```

Clears the terminal screen and moves cursor to top-left.

* Calls `enableANSI` first.
* Uses ANSI escape sequence `\033[2J\033[1;1H`.
* May not work on very old devices.

---

### `enableANSI`

```cpp
void enableANSI();
```

Enables ANSI escape sequence processing on Windows 10+.

* No-op on non-Windows platforms.
* Called automatically by `clearConsole`.

---

## Time

### `getCurrentTime`

```cpp
std::string getCurrentTime(const char* fmt = "%Y-%m-%d %H:%M:%S");
```

Returns the current local time as a formatted string.

* Uses `std::strftime` format specifiers.
* Returns `""` if formatting fails (e.g., buffer too small).

**Example:**

```cpp
std::cout << fih::getCurrentTime() << '\n';
// → "2026-12-04 14:30:00"

std::cout << fih::getCurrentTime("%H:%M") << '\n';
// → "14:30"
```

---

## Notes

### Internal Functions

Functions prefixed with `_` (e.g., `_enumToString`, `_setFg`) are internal. Do not call them directly — they may change or be removed.

### Portability

* Requires C++17 or later.
* On Windows, `NOMINMAX` and `_WIN32_WINNT >= 0x0600` are defined automatically.
* Color output relies on ANSI escape sequences (enabled on Windows via `enableANSI`).

### Thread Safety

`fih` is not thread-safe — all output goes through `std::cout` / `std::cerr` without locking. Do not call from multiple threads simultaneously without external synchronization.

### Dependencies

* `rang` — console color library (Unlicense), bundled in `libs/rang.hpp`.
* `Catch2` — used only for tests.

### License

MIT
