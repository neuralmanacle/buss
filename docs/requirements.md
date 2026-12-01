# System requirements

| ID | Requirement | Phase |
|---|---|---|
| FR-001 | Audio types, formats, buffers, CLI, tests and sanitizers | 1 |
| FR-002 | Oscillators, WAV I/O, PCM conversion, gain, mixing, FIR/IIR, FFT, Q15/Q31 | 2 |
| FR-003 | SPSC queues, atomics, preallocated buffers, scheduling, underruns | 3 |
| FR-004 | POSIX, ALSA capture/playback, ARM64 cross-build, GDB | 4 |
| FR-005 | Daemon, Unix sockets, shared memory, C client API | 5 |
| FR-006 | Zones, focus, routing, ducking, SocketCAN simulation | 6 |
| FR-007 | AOSP, Binder/AIDL, Audio HAL and Audio Control HAL experiments | 7 |
| FR-008 | UDP, RTP/RTCP, jitter buffer, GStreamer | 8 |
| FR-009 | NEON, SIMD, profiling, fixed-point comparison, I2S hardware exploration | 9 |
| FR-010 | STFT, MFCC, VAD, noise suppression, ONNX inference | 10 |

## Non-functional requirements

- Explicit ownership and bounds checking at API boundaries.
- No steady-state allocations or blocking operations in the real-time callback.
- Portable C/C++ core; platform-specific adapters.
- Automated regression tests, sanitizer checks and reproducible builds.
- Report latency, CPU, memory and underruns with test conditions.

## Initial design targets

48 kHz, 256 frames per block (5.33 ms nominal interval), up to 16 streams and four zones. These are unvalidated targets, not measured latency or supported capacity.
