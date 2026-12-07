
# Import CMake's dependency management functionality.
include(FetchContent)

# Declare GoogleTest as an external dependency.
FetchContent_Declare(
    googletest

    # Specify the official GoogleTest repository.
    GIT_REPOSITORY https://github.com/google/googletest.git

    # Pin a specific version for reproducible builds.
    GIT_TAG v1.15.2

    # Download only the necessary Git history.
    GIT_SHALLOW TRUE
)

# Prevent GoogleTest from installing its own files
# when Buss is installed.
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

# Download and configure the GoogleTest dependency.
FetchContent_MakeAvailable(googletest)

# Create an executable containing our unit tests.
add_executable(buss_tests

    # Tests for audio format metadata.
    AudioFormatTests.cpp

    # Tests for audio buffer behaviour.
    AudioBufferTests.cpp
    OscillatorTests.cpp
    ProcessingTests.cpp
)

# Link the test executable with its dependencies.
target_link_libraries(buss_tests
    PRIVATE

        # Library containing the code being tested.
        Buss::Core
        Buss::DSP

        # GoogleTest library with a predefined main().
        GTest::gtest_main
)

# Import CMake's GoogleTest integration functions.
include(GoogleTest)

# Automatically discover and register individual tests.
# Discover them at test time rather than immediately
# executing the test binary during the build.
gtest_discover_tests(
    buss_tests
    DISCOVERY_MODE PRE_TEST
)
