cmake_minimum_required(VERSION 3.16)

project(LRU_and_LFU_Cache_Visualizer
    VERSION 0.1.0
    DESCRIPTION "LRU and LFU cache visualizer"
    LANGUAGES CXX
)

if(POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
        "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>"
    )
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cache_visualizer_core
    src/app/Application.cpp
    src/cache/ICache.cpp
    src/cli/CommandParser.cpp
    src/trace/TraceRunner.cpp
    src/visualization/TerminalRenderer.cpp
)

target_include_directories(cache_visualizer_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

add_executable(LRU_and_LFU_Cache_Visualizer
    src/app/main.cpp
)

target_link_libraries(LRU_and_LFU_Cache_Visualizer
    PRIVATE
        cache_visualizer_core
)

include(CTest)

if(BUILD_TESTING)
    add_executable(cache_visualizer_tests
        tests/smoke_test.cpp
    )

    target_link_libraries(cache_visualizer_tests
        PRIVATE
            cache_visualizer_core
    )

    add_test(NAME cache_visualizer_smoke COMMAND cache_visualizer_tests)
endif()
