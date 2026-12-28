cmake_minimum_required(VERSION 3.21)
project(BioShock3D CXX)

# Without the phone's compiler, this builds the PC version.
if(NOT ADS_ROOT)
    enable_language(C)
    include(cmake/pc.cmake)
    return()
endif()

find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(ORIGINAL_MODULE "${CMAKE_SOURCE_DIR}/original/bio3d.mod" CACHE FILEPATH "The original game's module")
set(REPLAY_TOOL "${CMAKE_SOURCE_DIR}/original/brew-replay.exe" CACHE FILEPATH "The program that plays recordings back")
set(RECORDING "${CMAKE_SOURCE_DIR}/original/recording" CACHE PATH "The recorded game to play back")

# The flags the original was built with. Changing any of them changes the code.
# -Ono_callusedregs stops armcpp from using what it knows about other functions in the same file:
# the original's files were split differently from ours.
# -Wxv: no warnings about unused variables or functions that end without giving a result.
set(CMAKE_CXX_FLAGS "-O2 -Ospace -cpu ARM7TDMI -apcs /ropi/interwork -zo -zas4 -Ono_autoinline -Ono_callusedregs -Wxv")

file(GLOB sources CONFIGURE_DEPENDS src/*.cpp)
file(GLOB headers CONFIGURE_DEPENDS include/*.h)
add_library(objects OBJECT ${sources})
target_include_directories(objects PRIVATE include)
set_source_files_properties(${sources} PROPERTIES OBJECT_DEPENDS "${headers}")

# The lists are too long for a command line.
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/objects.txt" CONTENT "$<JOIN:$<TARGET_OBJECTS:objects>,\n>\n")
file(GLOB tools CONFIGURE_DEPENDS tools/*.py)
set(module "${CMAKE_BINARY_DIR}/bio3d.mod")

add_custom_command(OUTPUT "${module}"
    COMMAND Python3::Interpreter "${CMAKE_SOURCE_DIR}/tools/link.py" "${ORIGINAL_MODULE}" "${ADS_ROOT}/Lib/armlib/c_a__se.l" "${module}" "@${CMAKE_BINARY_DIR}/objects.txt"
    DEPENDS objects $<TARGET_OBJECTS:objects> ${tools} names.csv "${ORIGINAL_MODULE}"
    COMMENT "Putting the functions into the game" VERBATIM)
add_custom_target(game ALL DEPENDS "${module}")

# The other way to build it: with the compiler's own linker. It behaves the same, but nothing stays where it was.
set(plain "${CMAKE_BINARY_DIR}/plain")
file(GENERATE OUTPUT "${plain}/objects.txt" CONTENT "$<JOIN:$<TARGET_OBJECTS:objects>,\n>\n${plain}/leftovers.o\n")
foreach(base 0 0x10000000)
    list(APPEND link_commands COMMAND ${CMAKE_COMMAND} -E env ${ADS_ENVIRONMENT} "${ADS_ROOT}/Bin/armlink.exe"
        -via "${plain}/objects.txt" -first "leftovers.o(part_000000)" -entry game_start -ro-base ${base} -o "${plain}/at_${base}.axf")
endforeach()
add_custom_command(OUTPUT "${plain}/bio3d.mod"
    COMMAND Python3::Interpreter "${CMAKE_SOURCE_DIR}/tools/leftovers.py" "${ORIGINAL_MODULE}" "${plain}/leftovers.o" "@${CMAKE_BINARY_DIR}/objects.txt"
    ${link_commands}
    COMMAND Python3::Interpreter "${CMAKE_SOURCE_DIR}/tools/pack.py" "${ORIGINAL_MODULE}" "${plain}/at_0.axf" "${plain}/at_0x10000000.axf" "${plain}/bio3d.mod"
    DEPENDS objects $<TARGET_OBJECTS:objects> ${tools} names.csv "${ORIGINAL_MODULE}"
    COMMENT "Linking the game with armlink" VERBATIM)
add_custom_target(plain DEPENDS "${plain}/bio3d.mod")

add_custom_target(check
    COMMAND Python3::Interpreter "${CMAKE_SOURCE_DIR}/tools/check.py" "@${CMAKE_BINARY_DIR}/objects.txt"
    DEPENDS objects COMMENT "Comparing every function with its expected code" USES_TERMINAL VERBATIM)

add_custom_target(replay
    COMMAND Python3::Interpreter "${CMAKE_SOURCE_DIR}/tools/replay.py" "${REPLAY_TOOL}" "${RECORDING}" "${module}"
    DEPENDS game COMMENT "Playing the recorded game on the original and on ours" USES_TERMINAL VERBATIM)
add_custom_target(replay-plain
    COMMAND Python3::Interpreter "${CMAKE_SOURCE_DIR}/tools/replay.py" "${REPLAY_TOOL}" "${RECORDING}" "${plain}/bio3d.mod"
    DEPENDS plain COMMENT "Playing the recorded game on the original and on the plain build" USES_TERMINAL VERBATIM)

find_program(CLANG_FORMAT clang-format HINTS C:/msys64/mingw64/bin)
if(CLANG_FORMAT)
    file(GLOB pc_files CONFIGURE_DEPENDS pc/*.cpp pc/*.h)
    add_custom_target(format COMMAND "${CLANG_FORMAT}" -i ${sources} ${headers} ${pc_files} COMMAND_EXPAND_LISTS VERBATIM)
endif()
