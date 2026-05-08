# C++ Systems Projects

Four progressively complex C++ projects built throughout an Object-Oriented Software Development course at Seneca Polytechnic, covering advanced OOP, templates, STL, memory management, multi-threading, and systems-level design in C++17.

## Projects

| # | Project | Description |
|---|---------|-------------|
| 1 | [dictionary-app](./dictionary-app/) | Dictionary with dynamic arrays, move semantics, chrono event timing |
| 2 | [rpg-game-engine](./rpg-game-engine/) | Templated RPG character system with polymorphism, composition, and aggregation |
| 3 | [multimedia-collection](./multimedia-collection/) | Media manager using STL containers, algorithms, functors, and exceptions |
| 4 | [assembly-line-simulator](./assembly-line-simulator/) | Factory assembly line simulation with workstations, order queues, and a line manager |

> Each project folder has its own README with learning outcomes, technologies used, my responsibilities, and what was provided.

## Tech Stack

C++17 · STL · Valgrind · Make · GCC · Linux

## Skills Demonstrated

- **Dynamic memory management** — raw pointers, pointer arithmetic, manual allocation/deallocation, move semantics, Rule of 5, smart pointers, zero memory leaks (Valgrind-verified)
- **Templates and generics** — class templates with multiple type parameters, compile-time polymorphism, type assumptions for generic design
- **Inheritance and polymorphism** — abstract base classes, deep hierarchies, virtual functions, interfaces, clone pattern, composition vs. aggregation
- **STL containers and algorithms** — vectors, deques, lists, maps, iterators, `std::sort`, `std::find_if`, `std::accumulate`, `std::copy_if`, `std::for_each` with lambda expressions and closures
- **Function objects and closures** — functors with internal state, lambda captures, callback/observer patterns
- **File I/O** — CSV parsing with custom delimiters, tokenization, text and binary stream handling
- **Performance measurement** — `std::chrono` benchmarking, comparing copy vs. move operation speeds (orders of magnitude difference)
- **Error handling** — exception hierarchies, `std::out_of_range`, custom exceptions, defensive programming
- **Multi-module system design** — coordinating components across translation units with well-defined interfaces and global state management

## Project Progression

The four projects build in complexity: manual memory management and move semantics (1), templates and class hierarchies (2), STL algorithms with no raw loops (3), and a full multi-module simulation combining all prior concepts (4). By the final project, all skills converge into a system with real-world complexity — parsing configuration files, managing inventory, processing orders through a pipeline, and routing completed/incomplete results.

---

*Built as part of coursework at Seneca Polytechnic — Computer Programming & Analysis*
