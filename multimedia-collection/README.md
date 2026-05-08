# Multimedia Collection

A C++ multimedia management application that loads books, movies, and TV shows from CSV files, manages them in a generic collection with observer callbacks, and performs operations using STL algorithms with no manual loops. Features a spell checker functor, factory methods for object creation, and exception-based error handling.

## Demo

> _Demo video coming soon_

## Learning Outcomes

- Using **STL algorithms exclusively** (no raw loops) for searching, sorting, filtering, transforming, and accumulating — `std::find_if`, `std::sort`, `std::for_each`, `std::accumulate`, `std::copy_if`
- Writing **lambda expressions** with value captures (no reference captures per requirement)
- Implementing the **Factory Method pattern** — static `createItem()` functions that parse strings and return dynamically allocated objects
- Implementing the **Observer pattern** — callback function triggered when items are added to the collection
- Implementing a **Functor** (`SpellChecker`) — callable object that performs find-and-replace across strings while tracking replacement statistics
- Designing **generic collection classes** that have no knowledge of concrete types (`Book`, `Movie`, `TvShow`)
- Managing **ownership of dynamically allocated objects** through smart collection semantics (collection takes ownership, deletes on destruction or duplicate)
- **Exception handling** with `std::out_of_range` and custom error messages for invalid data

## Technologies

- C++17
- STL containers (`std::vector`, `std::list`)
- STL algorithms (no manual loops for tagged tasks)
- Lambda expressions
- Functors
- Exceptions
- File I/O / CSV parsing

## My Responsibilities

### `Book` Class
- Inherits from `MediaItem`, adds author, country, price
- Implemented static **`createItem()`** factory method — parses CSV line (`AUTHOR,TITLE,COUNTRY,PRICE,YEAR,SUMMARY`), trims whitespace, validates input, throws exception on invalid data
- No public constructors — objects only created via factory method

### `Movie` Class
- Inherits from `MediaItem`, stores title, year, and summary
- Implemented static **`createItem()`** factory method — parses `TITLE,YEAR,SUMMARY` format

### `TvShow` Class
- Inherits from `MediaItem`, adds show ID and episode list (`std::list<TvEpisode>`)
- Implemented static **`createItem()`** and **`addEpisode()`** — episode parser handles missing season info (defaults to season 1)
- **`getEpisodeAverageLength()`** — calculates average episode length using STL algorithms only (no loops)
- **`getLongEpisodes()`** — returns list of episode names ≥ 60 minutes using STL algorithms only (no loops)

### `Collection` Class (Generic, Type-Agnostic)
- STL container of `MediaItem*` with full ownership semantics
- **Observer callback** — stores a function pointer, calls it when items are added
- **`operator+=(MediaItem*)`** — adds item if no duplicate title exists, deletes parameter if duplicate, triggers observer
- **`operator[](size_t)`** — bounds-checked access, throws `std::out_of_range`
- **`operator[](string)`** — title-based search using STL algorithm (no loops)
- **`removeQuotes()`** — strips quotation marks from all titles and summaries using STL algorithm (no loops)
- **`sort()`** — sorts collection by specified field using STL algorithm (no loops)
- Deleted copy/move operations, proper destructor for owned pointers

### `SpellChecker` Functor
- Loads 6 misspelled/correct word pairs from file
- **`operator()(string&)`** — searches and replaces all occurrences, tracks per-word replacement counts
- **`showStatistics()`** — displays replacement counts with formatted output

### `Settings` Struct
- Global configuration: `m_maxSummaryWidth` for display truncation, `m_tableView` for table-formatted output

## Provided Code

- `tester_1` module (test driver)
- `mediaItem` module — `MediaItem` abstract base class
- `display()` function implementations for `Book`, `Movie`, and `TvShow` (provided in spec, display logic only)
- CSV data files: `books.csv`, `movies.csv`, `tvShows.csv`, `episodes.csv`
- Sample output for validation

---

*Built as part of coursework at Seneca Polytechnic — Computer Programming & Analysis*
