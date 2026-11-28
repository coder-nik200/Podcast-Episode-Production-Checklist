# Prodcast Episode Production Checklist

A menu-driven C++ application for managing podcast episodes. This project is developed for **CAP455 – Object-Oriented Programming using C++ (MCA), Session 2026–27**.

The project is built in four phases. Each phase extends the same application instead of starting a new project. The current version includes the CA1, CA2 and CA3 features.

## Project information

| Detail           | Information                                    |
| ---------------- | ---------------------------------------------- |
| Project title    | Prodcast Episode Production Checklist          |
| Course           | CAP455 – Object-Oriented Programming using C++ |
| Programme        | MCA                                            |
| Current phase    | CA3 – Reuse & Delete                           |
| Covered units    | Units I–V                                      |
| Language         | C++                                            |
| Maximum episodes | 30                                             |

## Project objective

The purpose of this project is to manage podcast episode information through a simple console application. A user can add, view, search, update and delete episodes. The program stores episode data in binary files, so records remain available after the application is closed and opened again.

The application supports two episode formats:

- **Audio Episode:** stores an audio bitrate.
- **Video Episode:** stores a video resolution.

Both formats share common episode details such as ID, title, host, guest, duration and production status.

## Features implemented

### CA1 – Design and Create (Units I–II)

- `Episode` entity class with data members for episode details.
- Encapsulation using class access specifiers.
- Static data member to track the number of episodes.
- Inline getter functions.
- Friend functions for stream input and output.
- Array of object pointers and pointer-based access.
- Use of the `this` pointer through class member operations where applicable.
- String handling with `std::string`.
- Input validation for IDs, names, duration and status.
- Duplicate episode ID prevention.
- In-memory Create and Read operations.

### CA2 – Persist and Search (Unit III)

- Default constructor.
- Parameterized constructor with default arguments.
- Copy constructor and copy assignment operator.
- Constructor initializer lists.
- Destructor.
- File opening and closing using C++ file streams.
- Binary file reading and writing.
- Fixed-size records stored using a structure.
- Sequential loading of saved records.
- Random-access searching with `seekg()`.
- Random-access updating with `seekp()`.
- File-position functions `tellg()` and `tellp()`.
- Data persistence between program runs.

### CA3 – Reuse and Delete (Units IV–V)

- Abstract base class named `Episode`.
- Two derived classes: `AudioEpisode` and `VideoEpisode`.
- Inheritance and function overriding.
- Runtime polymorphism through base-class pointers and virtual functions.
- Pure virtual functions and an abstract class.
- Virtual destructor for safe deletion through a base pointer.
- Overloaded stream operators `<<` and `>>`.
- Overloaded comparison operators `==` and `<`.
- Additional overloaded operators `+` and unary `!`.
- Basic-to-class conversion through the `AudioEpisode` constructor.
- Class-to-basic conversion through `operator int()`.
- Dynamic object creation using `new` and memory release using `delete`.
- Allocation failure checks using `new (nothrow)`.
- Safe Update and Delete operations with user confirmation.
- Derived-class data for audio bitrate and video resolution.

## Menu options

When the program runs, it displays the following menu:

```text
===== PRODCAST EPISODE PRODUCTION CHECKLIST =====
1. Add Episode
2. Display All Episodes
3. Search Episode
4. Update Episode
5. Delete Episode
6. Demonstrate Operators and Type Conversion
7. File Pointer Information
8. Exit
```

### How the operations work

1. **Add Episode:** Enter a unique ID, select Audio or Video, and provide the episode details. The program validates the input and saves the record.
2. **Display All Episodes:** Displays all stored episodes, including their format-specific information.
3. **Search Episode:** Searches for an ID in the binary file using random file access.
4. **Update Episode:** Finds an episode, asks for confirmation, accepts updated details and writes the updated record to the file.
5. **Delete Episode:** Finds an episode, asks for confirmation, removes it and saves the remaining records.
6. **Demonstrate Operators and Type Conversion:** Demonstrates the overloaded operators and the two conversion examples.
7. **File Pointer Information:** Displays file positions using `tellg()`, `tellp()`, `seekg()` and `seekp()`.
8. **Exit:** Closes the application and releases dynamically allocated objects.

## Class structure

```text
                  Episode (Abstract Base Class)
                         /          \
                        /            \
               AudioEpisode        VideoEpisode
                - bitrate           - resolution
```

The `Episode` class stores the common details. `AudioEpisode` and `VideoEpisode` inherit those details and add their own format-specific data. The program stores pointers to the base class, allowing it to work with both derived types through runtime polymorphism.

## File handling and data storage

The application uses binary files to preserve records.

- `src/episodes.dat` is the original CA2 data file.
- `episodes_ca3.dat` is the file used by the CA3 version.
- The CA3 file contains a header with a format marker, version and record count, followed by fixed-size episode records.
- The original CA2 file is not overwritten.

### Importing existing CA2 records

When the CA3 data file does not exist, the program attempts to read the existing CA2 file at `src/episodes.dat`. Since the CA2 record format does not store whether an episode is audio or video, imported records are treated as audio episodes and assigned a default bitrate of 128 kbps. The imported records are then saved in the CA3 data file.

Run the program from the **project root folder** so the relative data-file paths work correctly.

## Technologies and C++ concepts

- C++ and object-oriented programming
- Classes and objects
- Constructors and destructors
- Encapsulation and inheritance
- Operator overloading
- Type conversion
- Dynamic memory management
- Virtual functions and polymorphism
- File handling with `fstream`
- Binary structures and file positioning

## Project folder structure

```text
Podcast-Episode-Production-Checklist/
├── .vscode/
│   └── tasks.json
├── data/
│   └── README.md
├── docs/
│   ├── CA3-implementation.md
│   └── CA3-viva-notes.md
├── src/
│   ├── main.cpp
│   └── episodes.dat
├── tests/
│   └── CA3-edge-case-table.md
├── .gitignore
└── README.md
```

The program creates `episodes_ca3.dat` in the project root when it first saves CA3 data. This generated file is ignored by Git in the supplied `.gitignore`.

## How to compile and run

Open a terminal in the project root folder.

### macOS or Linux

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o prodcast
./prodcast
```

### Using Clang

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o prodcast
./prodcast
```

### Windows with MinGW

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o prodcast.exe
prodcast.exe
```

## Validation and testing

The program checks important inputs before accepting a record:

- Episode ID must be positive and unique.
- Title, host and guest names cannot be empty.
- Duration must be greater than zero and no more than 1440 minutes.
- Status must be `P` (Pending) or `C` (Completed).
- Audio bitrate must be between 64 and 320 kbps.
- Video resolution must be `720p`, `1080p` or `4K`.
- The application can store up to 30 episodes.
- Update and Delete require confirmation before changing stored data.

Additional test cases are documented in `tests/CA3-edge-case-table.md`.

## CA3 syllabus coverage note

The CA3 project demonstrates the main implementation requirements for inheritance, operator overloading, type conversion, dynamic memory, virtual functions and safe Update/Delete operations. The complete Unit IV–V theory syllabus also includes other inheritance forms and access modes, virtual base classes, ambiguity resolution, constructor/destructor order, early and late binding, self-referential classes, dynamic constructors, memory leaks and allocation failures. These additional concepts should be prepared for the individual viva even when they are not all represented as separate features in the application.

## Future phase – CA4

CA4 will extend this same codebase with the Unit VI requirements:

- Full CRUD integration.
- Exception handling using `try`, `catch` and `throw`.
- A custom exception class.
- Function templates and class templates.
- STL containers such as `vector` and `list`.
- STL algorithms such as `sort`, `find_if` and `count_if`.
- At least one advanced feature, such as backup, CSV export or an undo stack.

These are planned CA4 additions and are not claimed as implemented in the current CA3 version.

## Academic integrity

This is an individual academic project. The student should understand the purpose of each class, function and C++ concept, test the application, and be able to explain and modify the submitted code during the demonstration and viva. Any external material or assistance should be acknowledged according to the faculty's instructions.

## Author

**Nitish Kumar Bharti**  
MCA – CAP455  
Session 2026–27
