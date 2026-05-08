# Assembly Line Simulator

A C++ simulation of a factory assembly line with configurable workstations, customer order processing, and a line manager that moves orders through stations until all are completed or marked incomplete due to insufficient inventory. The most complex project in the course, combining all prior concepts into a multi-module system.

## Demo

> _Demo video coming soon_

## Learning Outcomes

- Building a **multi-module simulation system** where components interact through well-defined interfaces
- Using **`std::deque`** for double-ended queues to manage order flow through the assembly line
- Implementing a **token parser** (`Utilities`) with shared class-level delimiters and dynamic field width tracking
- Managing **serial number generation** with class-level ID generators
- Processing **customer orders** with dynamically allocated arrays of pointers (`Item**`) and proper move-only semantics
- Configuring an **assembly line from a file** — parsing station linkages, determining start station, reordering workstations
- Using **STL algorithms** throughout the `LineManager` (no manual loops except file reading) for station configuration and order processing
- Implementing **move-only types** — `CustomerOrder` throws on copy, supports `noexcept` move operations
- Coordinating **global state** (`g_pending`, `g_completed`, `g_incomplete` queues) across modules

## Technologies

- C++17
- STL (`std::vector`, `std::deque`, `std::string`)
- STL algorithms
- Move semantics (`noexcept`)
- File I/O / Token parsing
- Valgrind (memory leak detection)

## My Responsibilities

### `Utilities` Module (Token Parser)
- Instance-level `m_widthField` tracking, class-level shared `m_delimiter`
- **`extractToken()`** — extracts next token from string at given position, trims whitespace, updates field width, reports exceptions on empty tokens
- Static `setDelimiter()` / `getDelimiter()` for system-wide configuration

### `Station` Module
- Parses a single record from input file using `Utilities` to extract name, serial number, quantity, and description
- Class-level **`id_generator`** — auto-incrementing station IDs
- Class-level **`m_widthField`** — tracks maximum item name width across all stations for aligned display
- `getNextSerialNumber()` returns and increments, `updateQuantity()` decrements stock (floor of 0)
- Formatted `display()` with ID, name, serial, quantity, and description columns

### `CustomerOrder` Module
- Manages a dynamically allocated array of `Item**` — each element points to a dynamically allocated `Item`
- **Copy disabled** — copy constructor throws exception, copy assignment deleted
- **Move operations** marked `noexcept` — move constructor and move assignment transfer ownership
- **`fillItem()`** — fills one item from a station if the station handles that item and has inventory, updates serial number, prints fill/unable-to-fill messages
- `isOrderFilled()` and `isItemFilled()` query completion status

### `Workstation` Module
- Inherits from `Station`, adds a `std::deque<CustomerOrder>` for order processing
- **`fill()`** — fills the front order in the queue
- **`attemptToMoveOrder()`** — moves front order to next station if no more service needed or inventory empty; if no next station, routes to `g_completed` or `g_incomplete`
- Manages three **global deques**: `g_pending`, `g_completed`, `g_incomplete`
- Copy and move operations deleted (workstation represents a fixed physical location)

### `LineManager` Module
- **Constructor** — reads station linkage file (`STATION|NEXT_STATION`), configures `m_activeLine`, identifies the first station (the one that never appears as a "next"), stores total order count
- **`reorderStations()`** — reorders `m_activeLine` from first station to last, following the `next` chain
- **`run()`** — performs one iteration: moves one pending order to first station, fills at all stations, attempts to move orders down the line, returns `true` when all orders are processed
- Used **STL algorithms throughout** (no manual loops except file reading per requirement)

## Provided Code

- `tester_1`, `tester_2`, `tester_3` modules (progressive test drivers)
- `Item` struct definition
- Input data files: station definitions, customer orders, assembly line configuration
- Sample output for each tester
- Assembly line diagram

---

*Built as part of coursework at Seneca Polytechnic — Computer Programming & Analysis*
