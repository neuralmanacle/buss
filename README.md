<img src="buss_logo.png" alt="Buss Logo" width="100">

# Buss

**Embedded Audio Systems & Middleware Platform**

Buss is an independent C/C++ engineering project by Neural Manacle exploring DSP, real-time audio, embedded Linux, automotive audio and multimedia middleware.

## Status

Phase 1 foundation is complete; Phase 2 is the next development milestone. The current repository implements a C++20 core library, audio formats, interleaved Float32 buffers, CLI buffer demonstration, GoogleTest tests, sanitizer support and CI. Native C, DSP, real-time processing and hardware integration are planned, not implemented. Buss is not an OEM-certified product or a replacement for Android Automotive's audio stack.

## Target architecture

```mermaid
flowchart TD
    A[Applications and client SDK] --> B[Audio service and IPC]
    B --> C[Policy and routing]
    C --> D[Real-time engine]
    N[Network audio] --> D
    D --> E[DSP and native C]
    E --> F[Platform abstraction]
    F --> G[Linux ALSA]
    F --> H[Android audio]
    F --> I[Virtual devices]
    E --> J[Optional audio AI]
```

## Roadmap

| Phase | Scope | Status |
|---|---|---|
| 1 | Engineering foundation | Complete |
| 2 | DSP and native C | Next |
| 3 | Real-time audio systems | Planned |
| 4 | Embedded Linux | Planned |
| 5 | Audio middleware | Planned |
| 6 | Automotive audio | Planned |
| 7 | Android Automotive | Planned |
| 8 | Network audio and multimedia | Planned |
| 9 | Embedded DSP optimization | Planned |
| 10 | Edge audio intelligence | Planned |

## Build and test

Prerequisites: CMake 3.25+, Ninja and a C++20 compiler.

```bash
git clone https://github.com/neuralmanacle/buss.git
cd buss
cmake --preset debug
cmake --build --preset debug
./build/debug/apps/buss-cli/buss
ctest --test-dir build/debug --output-on-failure
```

Release build:

```bash
cmake --preset release
cmake --build --preset release
./build/release/apps/buss-cli/buss
```

## Engineering principles

Portable core, explicit ownership, bounded real-time work, automated tests, reproducible builds and measured performance. Avoid blocking I/O and steady-state allocations in real-time callbacks.

## Documentation

- [Foundation](docs/foundation.md)
- [Architecture](docs/architecture.md)
- [Roadmap](docs/roadmap.md)
- [Requirements](docs/requirements.md)
- [Learning path](docs/learning.md)
- [Testing](docs/testing.md)
- [Performance](docs/performance.md)
- [Platforms](docs/platforms.md)
- [Contributing](CONTRIBUTING.md)
- [Changelog](CHANGELOG.md)

## Engineering journal

[Neural Manacle](https://www.neuralmanacle.blog/) · [Contact](mailto:neuralmanacle@gmail.com)

License: not yet specified; do not assume open-source reuse permissions.
