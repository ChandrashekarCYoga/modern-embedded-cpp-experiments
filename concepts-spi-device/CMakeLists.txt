add_library(spi_concepts_lib INTERFACE)

target_include_directories(spi_concepts_lib
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(spi_concepts_lib
    INTERFACE
        cxx_std_20
)

add_executable(concepts_spi_device src/behavior_test.cpp)
target_link_libraries(concepts_spi_device PRIVATE spi_concepts_lib)

add_executable(unconstrained_spi_example src/unconstrained.cpp)
target_link_libraries(unconstrained_spi_example PRIVATE spi_concepts_lib)

add_executable(constrained_spi_example src/constrained.cpp)
target_link_libraries(constrained_spi_example PRIVATE spi_concepts_lib)

foreach(target
    concepts_spi_device
    unconstrained_spi_example
    constrained_spi_example
)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endforeach()

add_test(
    NAME concepts_spi_device_runs
    COMMAND concepts_spi_device
)

add_test(
    NAME unconstrained_spi_example_runs
    COMMAND unconstrained_spi_example
)

add_test(
    NAME constrained_spi_example_runs
    COMMAND constrained_spi_example
)