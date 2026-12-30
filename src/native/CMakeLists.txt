add_library(BW2EditorLib SHARED
    dllmain.cpp DebugConsole/debug.cpp FileSystem/fileSystem.cpp
    Game/Creature/creature.cpp Game/GameEntity/entity.cpp Game/Player/player.cpp
    Hotkeys/hotkeys.cpp Mods/mods.cpp Mods/streetFormat.cpp Shared/shared.cpp)
target_include_directories(BW2EditorLib PRIVATE .)
target_compile_options(BW2EditorLib PRIVATE /utf-8 /W3 /Zc:inline-)
target_link_options(BW2EditorLib PRIVATE /SUBSYSTEM:WINDOWS,6.01)
target_link_libraries(BW2EditorLib PRIVATE Detours version winmm shell32)
