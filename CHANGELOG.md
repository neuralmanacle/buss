
# Changelog

## [Unreleased]

### Documentation

- Expanded planned scope to embedded audio systems and middleware.
- Added ten-phase roadmap, architecture, requirements, learning, testing, performance and platform documentation.
- Updated foundation status; no source changes.


## [0.1.0] - Foundation

### Added

- Fundamental audio types.
- Audio format representation and validation.
- Interleaved Float32 audio buffers.
- RAII-based memory management.
- Bounds-checked sample access.
- Non-owning audio sample views.
- CLI buffer demonstration.
- GoogleTest unit testing.
- ASan and UBSan support.
- macOS and Linux CI.
- Foundation architecture documentation.

### Limitations

- No real-time audio processing.
- No DSP algorithms.
- No audio hardware integration.
- No audio routing or policy management.
