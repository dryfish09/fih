# fih — DryFish's Console Utilities Library

A **simple, easy-to-use** console utilities library for command-line applications in C++.

> fih (from *fish*, from *dryfish* — its author). Also a meme.
>
> I built this because I'm too lazy to rewrite things that should just be a function.

---

## 🖱️ Requirements

- **C++17+** (required for future updates)
- Any C++ project
- All dependencies are bundled — just drop the source into your project and go.

---

## 📦 Installation

### 1. Clone the repository

```bash
# SSH
git clone git@github.com:dryfish09/fih.git

# or HTTPS
git clone https://github.com/dryfish09/fih.git
```

### 2. Copy the source into your project

```bash
cd fih/src && cp -r * /path/to/your/project
```

### 3. Start coding 🎉

---

## 🚀 Basic Usage

### 1. Logging

```cpp
#include "fih.hpp"

fih::log(fih::Info, "text");
```

### 2. Exit (with auto-flush before exit)

```cpp
#include "fih.hpp"

fih::quit(99);
```

### 3. Prompt the user

```cpp
fih::ask("Hi, how are you today?");
```

### 4. Colorful printing

```cpp
fih::printc("msg", fih::Blue);
```

> [!WARNING]
> `fih::quit(int code)` flushes `std::cout` and `std::cerr`, then calls `std::exit(code)`. This means:
> - Destructors of **automatic storage duration** objects (local/stack variables) are **not** run.
> - Destructors of **static storage duration** objects (globals, static locals) **are** run, and `std::atexit` handlers are invoked.
>
> If your cleanup relies on local destructors (RAII), prefer returning from `main()` instead of calling `quit()`.

📚 **More examples:** see [`docs/`](./docs/)

> [!CAUTION]
> `fih::setStyle(Style style)` may not work correctly on older devices. See the [original `rang` repository](https://github.com/agauniyal/rang) for details.

---

## 🧠 Advanced Usage

Contribute to the project — that's the advanced path. 😉

---

## 🗺️ Roadmap

- [x] Basic console/CLI quality-of-life helpers
- [ ] Advanced utilities (random, sorting, etc.)
- [ ] Migrate away from header-only when the codebase grows
- [ ] More to come

---

## 📄 License

This library is free to use under the **MIT License**. See the [LICENSE](./LICENSE) file for details.

### Credits

- [`rang`](https://github.com/agauniyal/rang) — a simple, lightweight console color library (The Unlicense).
- [Catch2](https://github.com/catchorg/Catch2) — used for testing. Thanks, Catch2 team!
- Thanks to C++ for being a great language with an awesome standard library — and to all library authors out there.

---

*Made with 🐟 by [@dryfish09](https://github.com/dryfish09). Thanks for visiting!*
