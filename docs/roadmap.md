# Development roadmap

Phase 1 is the foundation; Phase 2 is the next implementation milestone. Later phases are planned, not implemented.

| Phase | Scope | Milestones | Completion evidence |
|---|---|---|---|
| 1 | Engineering foundation | Audio types, formats, buffers, CLI, tests and sanitizers | Passing core tests |
| 2 | DSP and native C | Oscillators, WAV I/O, PCM conversion, gain, mixing, FIR/IIR, FFT, Q15/Q31 | Reference-vector tests and offline render |
| 3 | Real-time systems | SPSC queues, atomics, preallocated buffers, scheduling, underruns | Measured block timing and stress tests |
| 4 | Embedded Linux | POSIX, ALSA capture/playback, ARM64 cross-build, GDB | Linux playback/capture demo |
| 5 | Audio middleware | Daemon, Unix sockets, shared memory, C client API | Multiple clients controlling service |
| 6 | Automotive audio | Zones, focus, routing, ducking, SocketCAN simulation | Reproducible vehicle scenarios |
| 7 | Android Automotive | AOSP, Binder/AIDL, Audio HAL and Audio Control HAL experiments | Defined-target integration demo |
| 8 | Network audio | UDP, RTP/RTCP, jitter buffer, GStreamer | Streaming and packet-loss tests |
| 9 | Embedded optimization | NEON, SIMD, profiling, fixed-point comparison, I2S hardware exploration | ARM benchmark report |
| 10 | Edge audio AI | STFT, MFCC, VAD, noise suppression, ONNX inference | Measured inference demo |

## Phase 2 checklist

- [ ] Signal generator
- [ ] WAV reader/writer
- [ ] Native C PCM conversion and C++ interoperability
- [ ] Gain and mixing
- [ ] FIR/IIR filters
- [ ] FFT and frequency estimation
- [ ] Fixed-point arithmetic
- [ ] Reference tests and benchmarks

Each phase requires reproducible builds, relevant tests, documented limitations and a tagged milestone. Hardware and Android work depend on target availability.
