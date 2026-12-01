
# Buss v0.1 — Foundation

## Overview

The foundation phase establishes a portable C++20 core library for automotive-inspired audio middleware.

## Core components

- **AudioTypes:** Fundamental audio data representations.
- **AudioFormat:** Audio configuration and sample format validation.
- **AudioBuffer:** RAII-based ownership of interleaved floating-point audio samples.
- **Version:** Product and version metadata.
- **CLI:** Demonstration of core audio buffer operations.

## Design decisions

- C++20 as the primary implementation language.
- Float32 as the internal audio sample representation.
- Interleaved multichannel memory layout.
- std::vector for owning sample memory.
- std::span for non-owning sample access.
- Explicitly disabled buffer copying and moving in the initial implementation.
- Bounds-checked sample access.
- GoogleTest for automated validation.
- AddressSanitizer and UndefinedBehaviorSanitizer for development-time safety checks.

## Real-time considerations

Audio memory allocation occurs during buffer construction. Buffer clearing and span creation reuse existing memory.

The checked sample access API can throw exceptions and is not intended to be used with unvalidated indices inside a real-time callback.

## Current limitations

- No real-time audio engine.
- No audio hardware integration.
- No DSP algorithms.
- No integer PCM conversion.
- No audio focus or routing.
- No operating-system-specific audio abstraction.

These capabilities will be introduced in subsequent development phases.
