# Dictionary App

A C++ dictionary application that loads word definitions from a CSV file (The Gutenberg Webster's Unabridged Dictionary), stores them in dynamically managed arrays, and performs search operations with configurable display settings. Includes performance measurement using `std::chrono` to compare copy vs. move operation speeds.

## Demo

> _Demo video coming soon_

## Learning Outcomes

- **Dynamic memory management** with raw arrays — allocation, resizing, deallocation with zero memory leaks (validated via Valgrind)
- Implementing the **Rule of 5** — copy constructor, copy assignment, move constructor, move assignment, destructor
- Demonstrating that **move operations are orders of magnitude faster** than copy operations through timed benchmarks
- Using **`std::chrono`** to measure operation durations at nanosecond precision with configurable time unit display
- **Parsing CSV files** with comma-separated fields into structured data objects
- Mapping string tokens to **enum values** (`PartOfSpeech`) for type-safe classification
- Using **global settings** to configure runtime behaviour (verbose mode, show all definitions, time units)
- Implementing **`operator<<` overloads** with persistent local counters (static variables)

## Technologies

- C++17
- `std::chrono`
- Dynamic arrays (manual memory management)
- Valgrind (memory leak detection)

## My Responsibilities

- Designed and implemented the **`Dictionary` class** — dynamically allocated array of `Word` objects, loads from CSV, exact-fit memory allocation (no over-allocation)
- Built the **CSV parser** in the constructor — extracts word, part of speech, and definition from each line, maps 12 different `pos` string values to the `PartOfSpeech` enum
- Implemented **`searchWord()`** — finds all definitions of a word, respects `m_show_all` and `m_verbose` global settings, formats output with aligned indentation for multiple definitions
- Designed and implemented the **`Event` class** — stores event name and `std::chrono::nanoseconds` duration, `operator<<` with a persistent call counter (static local variable) and configurable field widths based on time units
- Designed and implemented the **`Logger` class** — dynamically allocated array of `Event` objects with resize-on-add, disabled copy operations, implemented move operations
- Designed and implemented the **`TimeMonitor` class** — `startEvent()`/`stopEvent()` pattern using `std::chrono::steady_clock` to measure operation durations
- Implemented the **`Settings` struct** — global configuration for display mode (`m_show_all`, `m_verbose`) and time unit formatting (`m_time_units`)
- Ensured **zero memory leaks** across all operations, verified with Valgrind

## Provided Code

- `tester_1` module (test driver — not to be modified)
- `english_large.csv` and `english_small.csv` dictionary data files
- `Word` struct and `PartOfSpeech` enum definitions
- Assignment specification with output format requirements and sample output

---

*Built as part of coursework at Seneca Polytechnic — Computer Programming & Analysis*
