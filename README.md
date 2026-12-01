<img src="buss_logo_inv.png" alt="Buss Logo" width="100">

# Buss

**Embedded Audio Systems & Middleware Platform**

![Language](https://img.shields.io/badge/C%2B%2B-20-blue)
![Stage](https://img.shields.io/badge/stage-early%20development-orange)
![License](https://img.shields.io/badge/license-MIT-green)

Buss is an independent engineering project by **Neural Manacle** exploring how audio travels from applications to hardware: how PCM samples are represented, processed, scheduled, routed and delivered across operating systems and embedded devices.

The long-term goal is to build a modular C/C++ audio platform that brings together digital signal processing (DSP), real-time systems programming, embedded Linux, automotive audio, multimedia middleware and edge audio intelligence. Automotive audio remains a primary reference use case, rather than the sole application of the platform.

> **Development status:** Phase 1 foundation is complete. Phase 2 (DSP and native C) is the next milestone. All higher-level subsystems described below are planned. Buss is an independent learning and research project, not an OEM-certified product or a replacement for Android Automotive's audio stack.

## Motivation

An audio system is more than a DSP algorithm. It must manage memory, coordinate concurrent streams, meet processing deadlines, communicate with devices, handle errors and expose reliable interfaces to applications.

Buss explores these problems incrementally, beginning with portable audio primitives and progressing toward a complete experimental audio service. Each phase pairs a demonstrable implementation with technical study, automated validation and engineering documentation.

## Engineering objectives

- Build a portable audio core with explicit ownership and predictable memory behavior.
- Implement and validate signal-processing algorithms in modern C++ and native C.
- Explore deadline-sensitive processing, bounded queues, atomics and multithreaded audio pipelines.
- Connect portable processing to Linux audio devices and embedded ARM targets.
- Develop middleware with process isolation, IPC and a C-compatible client interface.
- Model automotive audio focus, ducking, routing, volume groups and vehicle events.
- Explore Android Automotive, network audio and optimized on-device inference through scoped integration experiments.

## Current implementation

| Component | Status | Description |
|---|---|---|
| AudioTypes | Implemented | Fundamental sample, channel and frame types |
| AudioFormat | Implemented | Format validation and sample/frame byte sizes |
| AudioBuffer | Implemented | Interleaved Float32 storage, RAII ownership, checked access and non-owning views |
| Version metadata | Implemented | Project identity and version information |
| CLI | Implemented | Foundation and buffer demonstration |
| Build system | Implemented | CMake and Ninja presets |
| Validation | Implemented | GoogleTest, ASan/UBSan support and macOS/Linux CI configuration |
| Native C and DSP | Planned | PCM conversion, signal generation, filtering and frequency analysis |
| Real-time engine and device I/O | Planned | Scheduling, streaming and platform adapters |

The current CLI demonstrates core primitives; it does not yet play or capture audio.

## Target architecture

```mermaid
flowchart TD
    A["Applications / CLI / Client SDK"] --> B["Audio service / IPC"]
    B --> C["Audio policy / Focus / Zones"]
    V["Vehicle events / SocketCAN"] --> C
    C --> D["Real-time engine / Mixer / Queues"]
    N["Network audio / RTP"] --> D
    D --> E["DSP / Native C kernels"]
    E --> F["Platform abstraction"]
    F --> G["Linux / ALSA"]
    F --> H["Android / Audio HAL"]
    F --> I["Virtual audio devices"]
    E --> J["Optional speech and audio inference"]
    B --> K["Diagnostics / Metrics"]
    D -.-> K
```

This is a design destination, not a diagram of currently running components.

| Subsystem | Planned responsibilities | Engineering concepts |
|---|---|---|
| Core | Audio types, formats and buffers | RAII, memory layout, API design |
| Native C | PCM conversion and reusable DSP kernels | Pointers, binary representation, C ABI |
| DSP | Signal generation, mixing, filters, FFT and resampling | Sampling, convolution, numerical accuracy |
| Real-time engine | Block processing, stream lifecycle and scheduling | Atomics, SPSC queues, preallocation |
| Platform abstraction | Device discovery, playback and capture | ALSA, POSIX, hardware boundaries |
| Middleware | Audio daemon, client API and control messages | Unix sockets, shared memory, state machines |
| Automotive policy | Focus, priority, ducking and multi-zone routing | Audio attributes, routing policy, SocketCAN |
| Android integration | Experimental platform audio interfaces | Binder, AIDL, Audio HAL, CarAudioService |
| Network audio | Packet transport and buffering | UDP, RTP/RTCP, jitter and packet loss |
| Optimization | Efficient processing on ARM | SIMD, NEON, fixed-point DSP, profiling |
| Edge intelligence | Audio features and inference | STFT, MFCC, VAD, noise suppression |

### Control plane and audio data plane

The control plane handles configuration, stream requests, policy decisions and device selection. The data plane processes PCM buffers under timing constraints. Blocking I/O, dynamic allocation and ordinary logging belong outside the real-time callback. Bounded communication between the two planes is a design requirement to validate through tests and measurements.

### Example target scenario

In a simulated vehicle, media plays in multiple zones while a navigation prompt requests focus. Policy determines which streams should be ducked and where the prompt should be routed. The engine mixes the appropriate streams, applies DSP and delivers PCM to a platform adapter. Diagnostics record processing time and underruns. This scenario is a future integration milestone, not current functionality.

## Development roadmap

| Phase | Scope | Deliverable | Status |
|---|---|---|---|
| 1 | Engineering foundation | Tested audio primitives and CLI | Complete |
| 2 | DSP and native C | Offline audio processing library | Next |
| 3 | Real-time audio systems | Bounded processing engine and timing measurements | Planned |
| 4 | Embedded Linux | ALSA playback/capture and ARM64 cross-build | Planned |
| 5 | Audio middleware | Daemon, IPC and client SDK | Planned |
| 6 | Automotive audio | Multi-zone routing and vehicle simulation | Planned |
| 7 | Android Automotive | Defined-target AOSP integration experiment | Planned |
| 8 | Network audio and multimedia | RTP streaming and jitter handling | Planned |
| 9 | Embedded DSP optimization | ARM benchmarks and optimized kernels | Planned |
| 10 | Edge audio intelligence | Measured on-device inference demo | Planned |

### Next milestone: Phase 2

- Signal generators and WAV reading/writing.
- Native C PCM conversion with explicit buffer lengths and error handling.
- Gain, clipping and mixing.
- FIR/IIR filters and FFT-based frequency analysis.
- Q15/Q31 fixed-point arithmetic.
- Reference-vector tests, offline render examples and benchmarks.

See the [detailed roadmap](docs/roadmap.md) for milestones and completion evidence. Hardware-dependent work is subject to target availability.

## Repository layout

```text
buss/
├── .github/workflows/     # CI configuration
├── apps/buss-cli/         # Command-line demonstration
├── modules/core/          # Portable audio primitives
├── tests/                 # Foundation unit tests
├── docs/                  # Engineering documentation
├── CMakeLists.txt
├── CMakePresets.json
├── CHANGELOG.md
├── CONTRIBUTING.md
└── LICENSE
```

New DSP, real-time, platform and middleware modules will be introduced as their corresponding milestones are implemented.

## Build and test

### Prerequisites

- CMake 3.25 or newer
- Ninja
- C++20-compatible compiler (Apple Clang, Clang or GCC)

### Debug build

```bash
git clone https://github.com/neuralmanacle/buss.git
cd buss
cmake --preset debug
cmake --build --preset debug
./build/debug/apps/buss-cli/buss
ctest --test-dir build/debug --output-on-failure
```

### Release build

```bash
cmake --preset release
cmake --build --preset release
./build/release/apps/buss-cli/buss
```

### Sanitizer validation

```bash
cmake --preset sanitize
cmake --build --preset sanitize
ctest --test-dir build/sanitize --output-on-failure
```

## Engineering targets

| Parameter | Initial target |
|---|---|
| Nominal sample rate | 48 kHz |
| Processing block size | 256 frames |
| Nominal block interval | 5.33 ms |
| Concurrent streams | Up to 16 |
| Independent audio zones | Up to 4 |
| Steady-state callback allocations | Zero |

These are proposed targets, not measured results or guaranteed supported capacity. The block interval is not end-to-end latency. Future benchmarks will report execution-time percentiles, jitter, CPU usage, memory and underruns with reproducible test conditions.

## Engineering principles

- **Portable core first:** isolate operating-system and hardware dependencies.
- **Explicit ownership:** document lifetime, buffer bounds and error contracts.
- **Predictable real-time behavior:** avoid blocking operations and unbounded work in callbacks.
- **Correctness before optimization:** validate algorithms against reference inputs.
- **Measure before claiming:** publish benchmark conditions and actual results.
- **Incremental delivery:** keep each milestone runnable, tested and documented.

## Platform direction

macOS and Linux are foundation build/CI targets. Native Linux audio I/O, ARM64 deployment and Android Automotive integration are future milestones. I2S, DMA, RTOS and Bluetooth are optional hardware extensions rather than current support commitments.

## Documentation

| Document | Purpose |
|---|---|
| [Foundation](docs/foundation.md) | Phase 1 implementation and design |
| [Architecture](docs/architecture.md) | Subsystem boundaries and data flow |
| [Roadmap](docs/roadmap.md) | Development milestones and deliverables |
| [Requirements](docs/requirements.md) | Functional and non-functional targets |
| [Learning path](docs/learning.md) | Technical study and reference resources |
| [Testing](docs/testing.md) | Validation strategy |
| [Performance](docs/performance.md) | Benchmark methodology |
| [Platforms](docs/platforms.md) | Platform scope and limitations |
| [Contributing](CONTRIBUTING.md) | Contribution and engineering workflow |
| [Changelog](CHANGELOG.md) | Release history |

## Engineering journal

Buss is developed as a learning-driven engineering project. Technical articles explore the theory, implementation decisions, experiments, debugging and limitations behind each milestone.

**Maintainer:** Neural Manacle  
**Blog:** [neuralmanacle.blog](https://www.neuralmanacle.blog/)  
**Contact:** [neuralmanacle@gmail.com](mailto:neuralmanacle@gmail.com)

Technical feedback, issues and focused contributions are welcome.

## License

Buss is licensed under the [MIT License](LICENSE).
