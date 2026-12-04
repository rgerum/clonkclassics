cmake_minimum_required(VERSION 3.16)
project(Clonk3 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(SDL2 REQUIRED)

# The 1996 code was written for Borland C++ 3.1: char is signed, string
# literals are passed as char*, and it leans on a lot of implicit
# conversions. Keep the compiler quiet about the style, not about bugs.
if(MSVC)
  add_compile_options(/W1 /J- /permissive /utf-8 /wd4244 /wd4996)
  add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
  add_compile_options(-fsigned-char -fno-strict-aliasing -fwrapv
    -Wno-write-strings -Wno-writable-strings -Wno-unknown-warning-option
    -Wno-parentheses -Wno-dangling-else -Wno-char-subscripts
    -Wno-format-security -Wno-deprecated-declarations)
endif()

set(LIB_SOURCES
  src/standard.cpp
  src/stdfile.cpp
  src/platform/compat.cpp)

set(GAME_SOURCES
  src/clonk.cpp src/clonkaux.cpp src/intro.cpp
  src/bsconsys.cpp src/bsexcsys.cpp src/bsgfxsys.cpp src/bsmansys.cpp
  src/bspxssys.cpp src/bsscrsys.cpp src/bsstrsys.cpp src/bsvhcsys.cpp
  src/bsweasys.cpp
  src/svi20.cpp src/std_gfx.cpp src/sprite.cpp src/gfx_load.cpp
  src/ct-voice.cpp src/dsp-dtss.cpp
  src/platform/platform.cpp src/platform/vga.cpp)

add_library(rwstd STATIC ${LIB_SOURCES})
target_include_directories(rwstd PUBLIC src)

add_executable(clonk3 ${GAME_SOURCES})
target_link_libraries(clonk3 PRIVATE rwstd)
if(TARGET SDL2::SDL2main)
  target_link_libraries(clonk3 PRIVATE SDL2::SDL2main)
endif()
target_link_libraries(clonk3 PRIVATE SDL2::SDL2)

# The original command line tools.
add_executable(c3group src/group.cpp)
target_link_libraries(c3group PRIVATE rwstd)
add_executable(tfcheck src/tfcheck.cpp)
target_link_libraries(tfcheck PRIVATE rwstd)

# Copy the game data next to the executable; the game writes CLONK.DAT
# into its data directory, so original/ stays untouched.
set(GAME_DATA
  C3RGRAFX.GRP C3RSOUND.GRP C3RTITLE.GRP
  C3BATSEQ.AGC C3DEFACE.AGC C3LTITLE.AGC C3MENU1.AGC C3MENU2.AGC C3REDWLF.AGC
  C3HTITLE.PCX CLONK3.HLP MISSIONS.SCR NAMES.TXT)
foreach(f ${GAME_DATA})
  add_custom_command(TARGET clonk3 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      ${CMAKE_CURRENT_SOURCE_DIR}/original/${f} $<TARGET_FILE_DIR:clonk3>/${f})
endforeach()
