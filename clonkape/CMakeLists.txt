cmake_minimum_required(VERSION 3.16)
project(clonkape VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(SDL2 REQUIRED CONFIG)

file(GLOB DL_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/dl/*.cpp)
add_library(dl STATIC ${DL_SOURCES})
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

# The game code is reconstructed 1995 code; keep its style warnings quiet.
set(ORIGINAL_CODE_FLAGS)
if(NOT MSVC)
  set(ORIGINAL_CODE_FLAGS -Wno-dangling-else -Wno-parentheses -Wno-misleading-indentation
      -Wno-format-overflow -Wno-deprecated-declarations -Wno-unknown-warning-option
      -Wno-writable-strings -Wno-write-strings -Wno-empty-body)
endif()

set(GAME_DATA
  ${CMAKE_CURRENT_SOURCE_DIR}/original/CLONK_BS.AGC
  ${CMAKE_CURRENT_SOURCE_DIR}/original/CLONKBSB.AGC
  ${CMAKE_CURRENT_SOURCE_DIR}/original/CUSTOM.AGC
  ${CMAKE_CURRENT_SOURCE_DIR}/original/REDWOLF.AGC
  ${CMAKE_CURRENT_SOURCE_DIR}/original/TITLE.AGC
  ${CMAKE_CURRENT_SOURCE_DIR}/original/CLONK_BS.PAL
  ${CMAKE_CURRENT_SOURCE_DIR}/original/CLONK_BS.SND
  ${CMAKE_CURRENT_SOURCE_DIR}/original/CLONK.HLP
  ${CMAKE_CURRENT_SOURCE_DIR}/original/TEST.VOC
)

add_executable(clonkape WIN32 src/clonk.cpp src/clonk_bs.cpp src/intro.cpp)
target_link_libraries(clonkape PRIVATE dl)
target_compile_options(clonkape PRIVATE ${ORIGINAL_CODE_FLAGS})
if(TARGET SDL2::SDL2main)
  target_link_libraries(clonkape PRIVATE SDL2::SDL2main)
endif()

# Put the game data next to the executable so it runs from the build tree.
add_custom_command(TARGET clonkape POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${GAME_DATA} $<TARGET_FILE_DIR:clonkape>
  VERBATIM)

include(GNUInstallDirs)
install(TARGETS clonkape RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${GAME_DATA} DESTINATION ${CMAKE_INSTALL_DATADIR}/clonkape)
