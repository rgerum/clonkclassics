cmake_minimum_required(VERSION 3.16)
project(Clonk4 C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(ZLIB REQUIRED)
find_package(SDL2 REQUIRED)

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

# The engine: RedWolf's Standard library (src/standard), the C4* engine
# (src/engine, including the globals in C4Globals.cpp) and the SDL2 platform
# layer (src/platform, without main.cpp). The 4.07 code is one program and
# these parts call each other in a cycle, so they form one library. The game
# and the tools all link it.
file(GLOB STANDARD_SOURCES CONFIGURE_DEPENDS src/standard/*.cpp)
file(GLOB ENGINE_SOURCES CONFIGURE_DEPENDS src/engine/*.cpp)
file(GLOB PLATFORM_SOURCES CONFIGURE_DEPENDS src/platform/*.cpp)
list(REMOVE_ITEM PLATFORM_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/main.cpp)
add_library(c4engine STATIC ${STANDARD_SOURCES} ${ENGINE_SOURCES} ${PLATFORM_SOURCES})
target_include_directories(c4engine PUBLIC src/platform src/standard src/engine)
target_link_libraries(c4engine PUBLIC ZLIB::ZLIB SDL2::SDL2)
# Guards of the early core loaders (C4InfoCore.cpp) from before the whole
# engine existed.
target_compile_definitions(c4engine PRIVATE C4_HAVE_GROUP C4_HAVE_DEFLIST
  C4_HAVE_RANKSYSTEM C4_HAVE_REGISTRATION)

# Header check: every engine header (C4Include.h) must compile on its own.
# An object library, so nothing is linked.
add_library(c4headers OBJECT tests/headers_compile.cpp)
target_include_directories(c4headers PRIVATE src/platform src/standard src/engine)
target_link_libraries(c4headers PRIVATE SDL2::SDL2)

# Command line tools.
file(GLOB TOOL_SOURCES CONFIGURE_DEPENDS src/tools/*.cpp)
foreach(src ${TOOL_SOURCES})
  get_filename_component(name ${src} NAME_WE)
  add_executable(${name} ${src})
  target_link_libraries(${name} PRIVATE c4engine)
endforeach()

# The game: main.cpp replaces WinMain.
if(TRUE)
  add_executable(clonk4 src/platform/main.cpp)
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
