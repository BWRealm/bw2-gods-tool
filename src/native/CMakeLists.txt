add_library(GameBridge SHARED dllmain.cpp runtime/creature.cpp runtime/loop.cpp
    runtime/memory.cpp runtime/player.cpp runtime/roads.cpp runtime/session.cpp
    runtime/shortcuts.cpp runtime/world.cpp)
set_target_properties(GameBridge PROPERTIES OUTPUT_NAME "Bw2.GodsTool.Native")
target_include_directories(GameBridge PRIVATE .)
target_compile_options(GameBridge PRIVATE /utf-8 /W3)
target_link_options(GameBridge PRIVATE /SUBSYSTEM:WINDOWS,6.01 /SECTION:.bw2,RWS)
target_link_libraries(GameBridge PRIVATE Detours version winmm shell32)
