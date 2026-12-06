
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

### Option A — Manual copy (no CMake required)

- [ ] Clone the repository
  ```bash
  # SSH
  git clone git@github.com:dryfish09/fih.git

  # or HTTPS
  git clone https://github.com/dryfish09/fih.git
  ```
- [ ] Copy the source into your project
  ```bash
  cd fih/src && cp -r * /path/to/your/project
  ```
- [ ] Start coding 🎉

### Option B — CMake + `FetchContent` (recommended)

`fih` is a CMake-friendly **header-only (INTERFACE) library**. It exposes the namespaced target `fih::fih`, so you can pull it in with `FetchContent` without touching your system.

- [ ] Add the following to your `CMakeLists.txt`:

  ```cmake
  cmake_minimum_required(VERSION 3.16)
  project(my_app LANGUAGES CXX)

  include(FetchContent)

  set(FIH_BUILD_TESTS OFF CACHE BOOL "" FORCE)   # don't build fih's tests
  set(FIH_INSTALL     OFF CACHE BOOL "" FORCE)   # don't install fih with your app

  FetchContent_Declare(fih
      GIT_REPOSITORY https://github.com/dryfish09/fih.git
      GIT_TAG        v1.0.0        # pin to a tag/commit — don't track main
      GIT_SHALLOW    TRUE
  )
  FetchContent_MakeAvailable(fih)

  add_executable(my_app main.cpp)
  target_link_libraries(my_app PRIVATE fih::fih)
  ```

- [ ] Include the header as usual:

  ```cpp
  #include "fih.hpp"
  ```

- [ ] (Optional) Fetch a tarball instead of cloning:

  ```cmake
  FetchContent_Declare(fih
      URL      https://github.com/dryfish09/fih/archive/refs/tags/v1.0.0.tar.gz
      URL_HASH SHA256=<sha256>
  )
  FetchContent_MakeAvailable(fih)
  ```

- [ ] (Optional) Use the "find_package first, fallback to fetch" pattern:

  ```cmake
  find_package(fih 1.0 QUIET)
  if (NOT fih_FOUND)
      include(FetchContent)
      FetchContent_Declare(fih
          GIT_REPOSITORY https://github.com/dryfish09/fih.git
          GIT_TAG        v1.0.0
      )
      FetchContent_MakeAvailable(fih)
  endif()

  target_link_libraries(my_app PRIVATE fih::fih)
  ```

#### Options exposed by `fih`

| Option            | Default | Meaning                                              |
|-------------------|---------|------------------------------------------------------|
| `FIH_BUILD_TESTS` | `OFF`   | Build fih's own test suite (Catch2).                 |
| `FIH_INSTALL`     | `OFF`   | Generate `install()`/`export()` rules for packaging. |

> [!TIP]
> When consuming `fih` via `FetchContent`, leave both options `OFF` — you almost never want a dependency to build its tests or install itself as part of *your* project.

> [!NOTE]
> If you want to consume `fih` via `find_package(fih CONFIG)`, build/install it once with `-DFIH_INSTALL=ON`. That produces `fihConfig.cmake` + `fihTargets.cmake` under `${CMAKE_INSTALL_LIBDIR}/cmake/fih`, so downstream projects can just `find_package(fih 1.0 REQUIRED)` and `target_link_libraries(... fih::fih)`.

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
- [x] CMake integration
  - [x] Namespaced `fih::fih` INTERFACE target
  - [x] `FetchContent` support
  - [x] `install()` / `find_package()` export
- [ ] Advanced utilities
  - [ ] Random helpers
  - [ ] Sorting helpers
- [ ] Migrate away from header-only when the codebase grows
- [ ] More to come

---

## 📄 License

This library is free to use under the **MIT License**. See the [LICENSE](./LICENSE) file for details.

### Credits

- [`rang`](https://github.com/agauniyal/rang) — a simple, lightweight console color library (The Unlicense). Bundled and adapted with thanks.
- [Catch2](https://github.com/catchorg/Catch2) — used for testing. Thanks, Catch2 team!
- Thanks to C++ for being a great language with an awesome standard library — and to all library authors out there.

---

*Made with 🐟 by [@dryfish09](https://github.com/dryfish09). Thanks for visiting!*
