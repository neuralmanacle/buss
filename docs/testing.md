# Testing strategy

Run `ctest --test-dir build/debug --output-on-failure` after a debug build. Use the sanitize preset for ASan/UBSan. Add reference DSP vectors, boundary tests, integration tests, concurrency stress tests and TSan where supported as modules mature. Record failures and platform limitations; CI success is not proof of real-time safety.
