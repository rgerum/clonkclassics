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

# The engine (Clonk.c4x in 1998): main.cpp replaces WinMain. The frontend
# starts it as a child process.
if(TRUE)
  add_executable(clonk4-engine src/platform/main.cpp)
  target_link_libraries(clonk4-engine PRIVATE c4engine)
  if(TARGET SDL2::SDL2main)
    target_link_libraries(clonk4-engine PRIVATE SDL2::SDL2main)
  endif()
  target_link_libraries(clonk4-engine PRIVATE SDL2::SDL2)
  # The engine reads its data from next to the executable, as 4.07 did
  # from its install directory.
  file(GLOB GAME_DATA ${CMAKE_CURRENT_SOURCE_DIR}/original/*)
  foreach(f ${GAME_DATA})
    get_filename_component(n ${f} NAME)
    add_custom_command(TARGET clonk4-engine POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different ${f} $<TARGET_FILE_DIR:clonk4-engine>/${n})
  endforeach()
endif()

# The frontend (Clonk4.exe in 1998, docs/frontend/PORT.md): the app code in
# src/frontend and the mini MFC in src/frontend/afx (docs/frontend/AFX.md).
# MFC code compares `this` with NULL (GetSafeHwnd on a NULL CWnd*), so
# the compiler must not drop those checks.
set(FRONTEND_INCLUDES src/frontend src/frontend/afx)
if(MSVC)
  set(FRONTEND_OPTIONS)
else()
  set(FRONTEND_OPTIONS -fno-delete-null-pointer-checks
    -Wno-tautological-undefined-compare -Wno-undefined-bool-conversion
    -Wno-inconsistent-missing-override -Wno-nonnull-compare)
endif()
# The frontend's sources compile in every build (clonk4fe, so that broken
# code shows at once). The executable links them; while the six work
# packages (docs/frontend/PACKAGES.md) are not all in, it does not link yet
# and is built only on request (cmake --build <dir> --target clonk4) unless
# CLONK4_FRONTEND_IN_ALL is ON.
option(CLONK4_FRONTEND_IN_ALL "Build the clonk4 frontend executable by default" OFF)
file(GLOB_RECURSE FRONTEND_SOURCES CONFIGURE_DEPENDS src/frontend/*.cpp)
if(FRONTEND_SOURCES)
  add_library(clonk4fe OBJECT ${FRONTEND_SOURCES})
  target_include_directories(clonk4fe PRIVATE ${FRONTEND_INCLUDES}
    src/platform src/standard src/engine)
  target_compile_options(clonk4fe PRIVATE ${FRONTEND_OPTIONS})
  target_link_libraries(clonk4fe PRIVATE SDL2::SDL2)
  if(CLONK4_FRONTEND_IN_ALL)
    add_executable(clonk4 $<TARGET_OBJECTS:clonk4fe>)
  else()
    add_executable(clonk4 EXCLUDE_FROM_ALL $<TARGET_OBJECTS:clonk4fe>)
  endif()
  target_link_libraries(clonk4 PRIVATE c4engine)
  if(TARGET SDL2::SDL2main)
    target_link_libraries(clonk4 PRIVATE SDL2::SDL2main)
  endif()
  target_link_libraries(clonk4 PRIVATE SDL2::SDL2)
  # The frontend starts clonk4-engine from its own directory
  add_dependencies(clonk4 clonk4-engine)
else()
  message(STATUS "No frontend sources yet (src/frontend/**/*.cpp): clonk4 is not built")
endif()

# Header check for the frontend: stdafx.h and every app header must
# compile together (an object library, nothing is linked).
add_library(clonk4fe-headers OBJECT tests/frontend_headers_compile.cpp)
target_include_directories(clonk4fe-headers PRIVATE ${FRONTEND_INCLUDES}
  src/platform src/standard src/engine)
target_compile_options(clonk4fe-headers PRIVATE ${FRONTEND_OPTIONS})
target_link_libraries(clonk4fe-headers PRIVATE SDL2::SDL2)
