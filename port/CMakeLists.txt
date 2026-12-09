cmake_minimum_required(VERSION 3.21..3.31)

project(tgmj C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS ON)

add_subdirectory(psyz/psyz psyz)

# The game source is shared with the matching build. Files that only exist
# for the arcade board's development hardware are left out.
file(GLOB GAME_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/../src/*.c)
list(FILTER GAME_SOURCES EXCLUDE REGEX "/(flash_rom|rom_writer|cd_test)\\.c$")

file(GLOB PORT_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c)

add_executable(tgmj ${GAME_SOURCES} ${PORT_SOURCES})
target_include_directories(tgmj PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)
target_link_libraries(tgmj PRIVATE psyz)

if(MSVC)
    message(FATAL_ERROR "Build with clang-cl or MinGW; the game source uses GNU C.")
endif()
target_compile_options(tgmj PRIVATE
    -fno-strict-aliasing -fwrapv -fsigned-char -fno-common -fgnu89-inline
    -Wno-everything
    -Werror=implicit-function-declaration)
