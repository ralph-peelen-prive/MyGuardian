# MyGuardian App – Native Core

Thread-safe C++ core library for a personal safety Android application.
This repository contains the platform-independent logic, persistence,
and unit tests.

## Features

- Safety state tracking (SAFE / LESS_SAFE / UNSAFE)
- Persistent storage using SQLite
- Thread-safe design
- Unit tested with GoogleTest
- Sanitizer-enabled (ASAN / TSAN / UBSAN)
- Designed for Android NDK + JNI integration

## Project Structure

native-core/
├── .cmakecommon / # CMake helper files
├── .devcontainer/ # devcontainer configuration file
├── src/ # Core C++ logic
├── tests/ # Unit tests
├── CMakeLists.txt
└── Dockerfile

## Build & Test (Docker)

```bash
mkdir build
cd build
cmake ..
cmake --build .
ctest
```

## Sanitizers
cmake .. -DENABLE_ASAN=ON -DENABLE_UBSAN=ON

## Documentation

Generate API docs using Doxygen:
```bash
doxygen Doxyfile
```

## Roadmap
- JNI bindings
- Android integration
- Encrypted storage
- Live sharing & emergency alerts

# 5️⃣ Architectuurdocument + PlantUML 🏗️

## `../../../docs/architecture.md`
```markdown
# Architecture Overview

This document describes the native C++ core architecture of the Safety App.

## High-level Architecture
```mermaid
classDiagram
    namespace MyGuardianCore {
        class GuardianStateManager
        class GuardianRepository
        class SQLite
    }

    GuardianStateManager --> GuardianRepository
    GuardianRepository --> SQLite
``` 

### Threading Model
```mermaid
sequenceDiagram
    participant UI
    participant LocationService
    participant GuardianStateManager
    participant GuardianRepository

    UI->>GuardianStateManager: updateState()
    LocationService->>GuardianStateManager: updateState()
    
    GuardianStateManager->>GuardianRepository: insert()
```

## Design Principles
- Platform-independent core
- Thin JNI layer
- Explicit ownership
- Thread safety by design
- Test-first development