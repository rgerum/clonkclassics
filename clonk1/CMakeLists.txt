cmake_minimum_required(VERSION 3.16)
project(clonk1 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(SDL2 REQUIRED CONFIG)

add_library(dl STATIC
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
  target_compile_options(dl PRIVATE -Wall -Wextra)
endif()

# The game and setup code is the 1994 source; keep its warnings quiet.
set(ORIGINAL_CODE_FLAGS)
if(NOT MSVC)
  set(ORIGINAL_CODE_FLAGS -Wno-dangling-else -Wno-parentheses -Wno-misleading-indentation
      -Wno-format-overflow -Wno-deprecated-declarations -Wno-unknown-warning-option)
endif()

set(GAME_DATA
  ${CMAKE_CURRENT_SOURCE_DIR}/original/CLONK.DLG
  ${CMAKE_CURRENT_SOURCE_DIR}/original/CLONK.PAL
  ${CMAKE_CURRENT_SOURCE_DIR}/original/CLONK.SND
)

add_executable(clonk WIN32 src/clonk.cpp)
target_link_libraries(clonk PRIVATE dl)
target_compile_options(clonk PRIVATE ${ORIGINAL_CODE_FLAGS})

add_executable(clonk-setup WIN32 src/setup.cpp)
target_link_libraries(clonk-setup PRIVATE dl)
target_compile_options(clonk-setup PRIVATE ${ORIGINAL_CODE_FLAGS})

if(TARGET SDL2::SDL2main)
  target_link_libraries(clonk PRIVATE SDL2::SDL2main)
  target_link_libraries(clonk-setup PRIVATE SDL2::SDL2main)
endif()

# Put the game data next to the executable so it runs from the build tree.
add_custom_command(TARGET clonk POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${GAME_DATA} $<TARGET_FILE_DIR:clonk>
  VERBATIM)

# Smoke test: start a two player game without a display or sound card.
enable_testing()
add_test(NAME smoke COMMAND clonk)
set_tests_properties(smoke PROPERTIES TIMEOUT 60 ENVIRONMENT
  "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy;CLONK_TEST_SCRIPT=key:x wait:300 enter wait:300 enter wait:300 key:Ann enter wait:200 key:Bob enter wait:500 enter wait:3000 esc wait:300 quit")

include(GNUInstallDirs)
install(TARGETS clonk clonk-setup RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${GAME_DATA} DESTINATION ${CMAKE_INSTALL_DATADIR}/clonk1)
