if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
find_package(Freetype QUIET)
if(NOT TARGET Freetype::Freetype)
    foreach(dep ZLIB BZIP2 PNG HARFBUZZ BROTLI)
        set(FT_DISABLE_${dep} ON CACHE BOOL "Build FreeType without ${dep}")
    endforeach()
    FetchContent_Declare(freetype
        URL https://codeload.github.com/freetype/freetype/tar.gz/refs/tags/VER-2-13-3
        URL_HASH SHA256=bc5c898e4756d373e0d991bab053036c5eb2aa7c0d5c67e8662ddc6da40c4103)
    FetchContent_MakeAvailable(freetype)
    add_library(Freetype::Freetype ALIAS freetype)
endif()

FetchContent_Declare(rmlui
    URL https://codeload.github.com/mikke89/RmlUi/tar.gz/refs/tags/6.2
    URL_HASH SHA256=814c3ff7b9666280338d8f0dda85979f5daf028d01c85fc8975431d1e2fd8e8b)
FetchContent_MakeAvailable(rmlui)

# Keep the executable relocatable and independent of the working directory.
foreach(weight Regular Bold)
    file(READ "${rmlui_SOURCE_DIR}/Samples/assets/LatoLatin-${weight}.ttf" font HEX)
    string(REGEX REPLACE "(..)" "0x\\1," font "${font}")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/${weight}.inc" "${font}")
endforeach()

# Embed the icons in player action order alongside the fonts.
set(icon_data "")
set(icon_table "")
foreach(icon up down left right button-a button-b button-c start coin-slot)
    set(path "${CMAKE_CURRENT_SOURCE_DIR}/icons/${icon}.png")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${path}")
    file(READ "${path}" png HEX)
    string(REGEX REPLACE "(..)" "0x\\1," png "${png}")
    string(MAKE_C_IDENTIFIER "${icon}" id)
    string(APPEND icon_data "static constexpr Uint8 ${id}[] = {${png}};\n")
    string(APPEND icon_table "    {${id}, sizeof(${id})},\n")
endforeach()
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/icons.inc"
    "${icon_data}static constexpr Icon icons[] = {\n${icon_table}};\n")

add_library(controls STATIC bindings.cpp dialog.cpp)
target_compile_features(controls PRIVATE cxx_std_17)
target_include_directories(controls PUBLIC . PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(controls PUBLIC psyz PRIVATE RmlUi::Core)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS controls.rml)
file(READ controls.rml markup)
configure_file(layout.h.in layout.h @ONLY)

if(PSYZ_RENDERER STREQUAL "sdl3_gpu")
    # The stock backend's file loader is the only use of SDL_image. Our
    # renderer supplies all images from memory, so compile without that loader.
    set(backends "${rmlui_SOURCE_DIR}/Backends")
    # 6.2 stores derived commands in unique_ptr<Command>.
    file(READ "${backends}/RmlUi_Renderer_SDL_GPU.h" gpu_header)
    string(REPLACE "struct Command {" "struct Command { virtual ~Command() = default;"
           gpu_header "${gpu_header}")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/RmlUi_Renderer_SDL_GPU.h" "${gpu_header}")
    file(READ "${backends}/RmlUi_Renderer_SDL_GPU.cpp" gpu)
    string(REPLACE "#include <SDL3_image/SDL_image.h>" "#include <cstring>" gpu "${gpu}")
    string(FIND "${gpu}" "TextureHandle RenderInterface_SDL_GPU::LoadTexture(" start)
    string(FIND "${gpu}" "TextureHandle RenderInterface_SDL_GPU::GenerateTexture(" finish)
    string(SUBSTRING "${gpu}" 0 ${start} prefix)
    string(SUBSTRING "${gpu}" ${finish} -1 suffix)
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/rml_gpu.cpp" "${prefix}
TextureHandle RenderInterface_SDL_GPU::LoadTexture(Vector2i&, const String&) { return {}; }
${suffix}")
    target_sources(controls PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/rml_gpu.cpp")
    target_include_directories(controls PRIVATE "${backends}")
    target_compile_definitions(controls PRIVATE CONTROLS_GPU)
endif()
