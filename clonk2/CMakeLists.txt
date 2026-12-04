cmake_minimum_required(VERSION 3.16)
project(clonk2 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(SDL2 REQUIRED CONFIG)

add_library(dl STATIC
  src/dl/agc.cpp
  src/dl/draw.cpp
  src/dl/sound.cpp
  src/dl/standard.cpp
  src/dl/ui.cpp
  src/dl/vga.cpp
)
target_include_directories(dl PUBLIC src)
if(TARGET SDL2::SDL2)
  target_link_libraries(dl PUBLIC SDL2::SDL2)
else()
  target_link_libraries(dl PUBLIC SDL2::SDL2-static)
endif()

if(MSVC)
  target_compile_definitions(dl PUBLIC _CRT_SECURE_NO_WARNINGS _USE_MATH_DEFINES)
  target_compile_options(dl PUBLIC /utf-8)
else()
  # Borland C++ had a signed char, which ARM Linux compilers do not default to.
  target_compile_options(dl PUBLIC -fsigned-char)
  target_compile_options(dl PRIVATE -Wall -Wextra)
endif()

# The game code is the 1994 source; keep its warnings quiet.
set(ORIGINAL_CODE_FLAGS)
if(NOT MSVC)
  set(ORIGINAL_CODE_FLAGS -Wno-dangling-else -Wno-parentheses -Wno-misleading-indentation
      -Wno-format-overflow -Wno-deprecated-declarations -Wno-unknown-warning-option
      -Wno-writable-strings -Wno-write-strings -Wno-empty-body)
endif()

file(GLOB GAME_DATA
  ${CMAKE_CURRENT_SOURCE_DIR}/original/*.AGC
  ${CMAKE_CURRENT_SOURCE_DIR}/original/*.SCN
  ${CMAKE_CURRENT_SOURCE_DIR}/original/*.SND
  ${CMAKE_CURRENT_SOURCE_DIR}/original/*.PAL
)

add_executable(debakel WIN32
  src/debakel.cpp src/dgamecon.cpp src/clonk2.cpp src/autobat.cpp src/intro.cpp src/mapmake.cpp)
target_link_libraries(debakel PRIVATE dl)
target_compile_options(debakel PRIVATE ${ORIGINAL_CODE_FLAGS})

add_executable(debakel-setup WIN32 src/setup.cpp)
target_link_libraries(debakel-setup PRIVATE dl)
target_compile_options(debakel-setup PRIVATE ${ORIGINAL_CODE_FLAGS})

add_executable(szenedit WIN32 src/szenedit.cpp src/dgamecon.cpp src/mapmake.cpp)
target_link_libraries(szenedit PRIVATE dl)
target_compile_options(szenedit PRIVATE ${ORIGINAL_CODE_FLAGS})

if(TARGET SDL2::SDL2main)
  foreach(tgt debakel debakel-setup szenedit)
    target_link_libraries(${tgt} PRIVATE SDL2::SDL2main)
  endforeach()
endif()

# Put the game data next to the executables so they run from the build tree.
add_custom_command(TARGET debakel POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${GAME_DATA} $<TARGET_FILE_DIR:debakel>
  VERBATIM)

include(GNUInstallDirs)
install(TARGETS debakel debakel-setup szenedit RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${GAME_DATA} DESTINATION ${CMAKE_INSTALL_DATADIR}/clonk2)
