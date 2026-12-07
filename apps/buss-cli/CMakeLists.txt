
add_executable(buss_cli
    src/main.cpp
)

target_link_libraries(buss_cli
    PRIVATE Buss::Core
)

set_target_properties(buss_cli
    PROPERTIES OUTPUT_NAME buss
)

add_executable(buss_dsp_demo src/dsp_demo.cpp)
target_link_libraries(buss_dsp_demo PRIVATE Buss::DSP)
