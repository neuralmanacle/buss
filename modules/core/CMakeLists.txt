# Create the core static library.
add_library(buss_core STATIC
    src/Version.cpp
    src/AudioBuffer.cpp
)

# Provide a namespaced alias for the core library.
add_library(Buss::Core ALIAS buss_core)

# Expose public headers to dependent targets.
target_include_directories(buss_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Require the C++20 standard.
target_compile_features(buss_core
    PUBLIC cxx_std_20
)

# Provide the project version during compilation.
target_compile_definitions(buss_core
    PRIVATE BUSS_VERSION="${PROJECT_VERSION}"
)

# Enable compiler warnings.
target_compile_options(buss_core
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

# Disable compiler-specific C++ extensions.
set_target_properties(buss_core PROPERTIES
    CXX_EXTENSIONS OFF
)
