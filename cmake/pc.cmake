# The PC version: the same game with SDL3 in place of the phone.

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "The game keeps addresses in 32-bit numbers, so this has to be a 32-bit build. See the README.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
add_subdirectory(external/SDL EXCLUDE_FROM_ALL)

set(imgui "${CMAKE_SOURCE_DIR}/external/imgui")
add_library(imgui STATIC EXCLUDE_FROM_ALL
    ${imgui}/imgui.cpp ${imgui}/imgui_draw.cpp ${imgui}/imgui_tables.cpp ${imgui}/imgui_widgets.cpp
    ${imgui}/backends/imgui_impl_sdl3.cpp ${imgui}/backends/imgui_impl_sdlrenderer3.cpp)
target_include_directories(imgui PUBLIC ${imgui} ${imgui}/backends)
target_link_libraries(imgui PUBLIC SDL3::SDL3-static)

file(GLOB game_sources CONFIGURE_DEPENDS src/*.cpp)
file(GLOB pc_sources CONFIGURE_DEPENDS pc/*.cpp pc/*.h)
add_executable(bioshock WIN32 ${game_sources} ${pc_sources})
target_include_directories(bioshock PRIVATE include pc)
target_compile_definitions(bioshock PRIVATE PC)
target_link_libraries(bioshock PRIVATE imgui SDL3::SDL3-static)
set_target_properties(bioshock PROPERTIES OUTPUT_NAME "BioShock 3D")

if(MSVC)
    target_sources(bioshock PRIVATE pc/windows.manifest)
    # The phone had unsigned characters, let some buffers overflow unharmed, and allowed a few things that are errors today.
    target_compile_options(bioshock PRIVATE /J /MP8 /W0 /GS- /wd4716 /permissive /Zc:strictStrings- /utf-8)
    target_compile_definitions(bioshock PRIVATE _CRT_SECURE_NO_WARNINGS NOMINMAX WIN32_LEAN_AND_MEAN _WIN32_WINNT=0x0A00)
else()
    target_compile_options(bioshock PRIVATE -funsigned-char -fpermissive -w -fno-strict-aliasing -fwrapv
        -fno-delete-null-pointer-checks)
endif()
