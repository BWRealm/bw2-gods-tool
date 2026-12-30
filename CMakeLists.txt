cmake_minimum_required(VERSION 3.24)
project(GodsTool LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
include(CTest)

if(WIN32)
    if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
        message(FATAL_ERROR "The game uses the Win32 ABI. Configure with Visual Studio and -A Win32.")
    endif()
    add_compile_definitions(WINVER=0x0601 _WIN32_WINNT=0x0601 NOMINMAX WIN32_LEAN_AND_MEAN)
    include(FetchContent)
    FetchContent_Declare(detours
        URL https://codeload.github.com/microsoft/Detours/tar.gz/e4bfd6b03e50de46b47abfbd1e46b384f0c5f833
        URL_HASH SHA256=d24f5dd1f977c33301ebd9f3be064e938a7908954df15b31235c9ca6691cb356
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    FetchContent_MakeAvailable(detours)
    set(d "${detours_SOURCE_DIR}/src")
    add_library(Detours STATIC ${d}/detours.cpp ${d}/modules.cpp ${d}/disasm.cpp
        ${d}/image.cpp ${d}/creatwth.cpp ${d}/disolx86.cpp ${d}/disolx64.cpp
        ${d}/disolia64.cpp ${d}/disolarm.cpp ${d}/disolarm64.cpp)
    target_include_directories(Detours PUBLIC "${d}")
    configure_file("${detours_SOURCE_DIR}/LICENSE.md" Detours-LICENSE.txt COPYONLY)
    add_subdirectory(src/native)
endif()

if(BUILD_TESTING)
    function(add_suite name file)
        add_executable(${name} ${file})
        target_include_directories(${name} PRIVATE tests src/native)
        add_test(NAME ${name} COMMAND ${name})
    endfunction()
    add_suite(unit tests/unit/protocol.cpp)
    add_suite(integration tests/integration/session.cpp)
endif()
