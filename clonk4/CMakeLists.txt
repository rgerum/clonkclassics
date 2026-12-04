cmake_minimum_required(VERSION 3.16)
project(Clonk4 C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(ZLIB REQUIRED)
find_package(SDL2 QUIET)

# The 1998 code was written for MSVC 5: char is signed, string literals are
# passed as char*, and it leans on implicit conversions. Silence the style
# warnings, keep the ones that point at bugs.
if(MSVC)
  add_compile_options(/W1 /permissive /utf-8 /wd4244 /wd4996)
  add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
  add_compile_options(-fsigned-char -fno-strict-aliasing -fwrapv
    -Wno-write-strings -Wno-writable-strings -Wno-unknown-warning-option
    -Wno-parentheses -Wno-dangling-else -Wno-char-subscripts
    -Wno-format-security -Wno-deprecated-declarations)
endif()

# Standard library (RedWolf's "Standard": strings, files, groups).
file(GLOB STANDARD_SOURCES CONFIGURE_DEPENDS src/standard/*.cpp)
add_library(c4standard STATIC ${STANDARD_SOURCES})
target_include_directories(c4standard PUBLIC src/platform src/standard src/engine)
target_link_libraries(c4standard PUBLIC ZLIB::ZLIB)

# Engine code that does not need SDL (cores, groups, game logic).
file(GLOB ENGINE_SOURCES CONFIGURE_DEPENDS src/engine/*.cpp)
# The globals need the whole engine to link; until the engine .cpp files
# exist they are only compiled (see c4headers below).
list(REMOVE_ITEM ENGINE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/engine/C4Globals.cpp)
if(ENGINE_SOURCES)
  add_library(c4engine STATIC ${ENGINE_SOURCES})
  target_link_libraries(c4engine PUBLIC c4standard)
endif()

# Header check: every engine header (C4Include.h) and the global
# definitions must compile. An object library, so nothing is linked.
add_library(c4headers OBJECT tests/headers_compile.cpp src/engine/C4Globals.cpp)
target_include_directories(c4headers PRIVATE src/platform src/standard src/engine)

# Command line tools.
file(GLOB TOOL_SOURCES CONFIGURE_DEPENDS src/tools/*.cpp)
foreach(src ${TOOL_SOURCES})
  get_filename_component(name ${src} NAME_WE)
  add_executable(${name} ${src})
  if(TARGET c4engine)
    target_link_libraries(${name} PRIVATE c4engine)
  else()
    target_link_libraries(${name} PRIVATE c4standard)
  endif()
endforeach()

# The game: engine plus the SDL2 platform layer (src/platform).
file(GLOB PLATFORM_SOURCES CONFIGURE_DEPENDS src/platform/*.cpp)
if(SDL2_FOUND AND PLATFORM_SOURCES AND TARGET c4engine)
  add_executable(clonk4 ${PLATFORM_SOURCES})
  target_link_libraries(clonk4 PRIVATE c4engine)
  if(TARGET SDL2::SDL2main)
    target_link_libraries(clonk4 PRIVATE SDL2::SDL2main)
  endif()
  target_link_libraries(clonk4 PRIVATE SDL2::SDL2)
  # The engine reads its data from next to the executable, as 4.07 did
  # from its install directory.
  file(GLOB GAME_DATA ${CMAKE_CURRENT_SOURCE_DIR}/original/*)
  foreach(f ${GAME_DATA})
    get_filename_component(n ${f} NAME)
    add_custom_command(TARGET clonk4 POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different ${f} $<TARGET_FILE_DIR:clonk4>/${n})
  endforeach()
endif()
