#pragma once
#include "art.h"
#include <RmlUi/Core.h>
#include <SDL3/SDL.h>
#include <vector>

#include <psyz/overlay_sdl3.h>

// Match the pixel-art strip in controls.rml, excluding its bottom border.
constexpr int MarqueeHeightDp = 72;

#ifdef CONTROLS_GPU
#include <psyz/overlay_sdl3_gpu.h>
#include <RmlUi_Renderer_SDL_GPU.h>

// Draw directly into a reusable GPU panel, keeping the same pixel grid
// across resizes. PsyZ composites it over the paused game on the GPU.
class Renderer final : public RenderInterface_SDL_GPU {
    SDL_GPUDevice* gpu;

  public:
    PsyzOverlayPanel panel{nullptr, nullptr, 1440, 1320, {}, 2 * MarqueeHeightDp};
    explicit Renderer(SDL_Window* window)
        : RenderInterface_SDL_GPU(Psyz_OverlayDevice(), window), gpu(Psyz_OverlayDevice()) {
        SDL_GPUTextureCreateInfo info{};
        info.type = SDL_GPU_TEXTURETYPE_2D;
        info.format = SDL_GetGPUSwapchainTextureFormat(gpu, window);
        info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
        info.width = panel.width;
        info.height = panel.height;
        info.layer_count_or_depth = info.num_levels = 1;
        panel.texture = SDL_CreateGPUTexture(gpu, &info);
    }
    ~Renderer() override {
        Shutdown();
        if (panel.texture) SDL_ReleaseGPUTexture(gpu, panel.texture);
    }
    bool Ready() const { return panel.texture; }
    void Draw(Rml::Context* context) {
        auto* cmd = SDL_AcquireGPUCommandBuffer(gpu);
        if (!cmd) return;
        BeginFrame(cmd, panel.texture, panel.width, panel.height);
        context->Render();
        EndFrame();
        SDL_SubmitGPUCommandBuffer(cmd);
    }
#else
// The optional GL backend uses a smaller, software-rendered panel.
class Renderer final : public Rml::RenderInterface {
    struct Mesh {
        std::vector<SDL_Vertex> vertices;
        Rml::Span<const Rml::Vertex> source;
        Rml::Span<const int> indices;
        bool opaque = true;
    };
    SDL_Renderer* renderer;
    SDL_Rect clip{};
    bool clipping = false;

  public:
    PsyzOverlayPanel panel{nullptr, nullptr, 720, 660, {}, MarqueeHeightDp};
    explicit Renderer(SDL_Window*) {
        panel.surface = SDL_CreateSurface(panel.width, panel.height, SDL_PIXELFORMAT_RGBA32);
        renderer = panel.surface ? SDL_CreateSoftwareRenderer(panel.surface) : nullptr;
    }
    ~Renderer() override {
        if (renderer) SDL_DestroyRenderer(renderer);
        SDL_DestroySurface(panel.surface);
    }
    bool Ready() const { return renderer; }
    void Draw(Rml::Context* context) {
        SDL_SetRenderClipRect(renderer, nullptr);
        SDL_RenderClear(renderer);
        context->Render();
        SDL_FlushRenderer(renderer);
    }

    Rml::CompiledGeometryHandle CompileGeometry(Rml::Span<const Rml::Vertex> vertices,
                                                Rml::Span<const int> indices) override {
        auto* mesh = new Mesh{{}, vertices, indices};
        mesh->vertices.reserve(vertices.size());
        for (const auto& v : vertices) {
            auto c = v.colour;
            if (c.alpha != 255) mesh->opaque = false;
            mesh->vertices.push_back(
                {{v.position.x, v.position.y},
                 {c.red / 255.f, c.green / 255.f, c.blue / 255.f, c.alpha / 255.f},
                 {v.tex_coord.x, v.tex_coord.y}});
        }
        return reinterpret_cast<Rml::CompiledGeometryHandle>(mesh);
    }

    void RenderGeometry(Rml::CompiledGeometryHandle handle, Rml::Vector2f offset,
                        Rml::TextureHandle texture) override {
        auto& mesh = *reinterpret_cast<Mesh*>(handle);
        for (size_t i = 0; i < mesh.vertices.size(); ++i) {
            auto position = mesh.source[i].position + offset;
            mesh.vertices[i].position = {position.x, position.y};
        }
        SDL_SetRenderClipRect(renderer, clipping ? &clip : nullptr);
        // Blended software triangles allocate a temporary surface per triangle.
        // Opaque panels and gradients can write straight to the destination.
        if (!texture)
            SDL_SetRenderDrawBlendMode(renderer,
                                       mesh.opaque ? SDL_BLENDMODE_NONE : SDL_BLENDMODE_BLEND);
        SDL_RenderGeometry(renderer, reinterpret_cast<SDL_Texture*>(texture), mesh.vertices.data(),
                           int(mesh.vertices.size()), mesh.indices.data(),
                           int(mesh.indices.size()));
    }
    void ReleaseGeometry(Rml::CompiledGeometryHandle handle) override {
        delete reinterpret_cast<Mesh*>(handle);
    }
    Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte> bytes,
                                       Rml::Vector2i size) override {
        auto* atlas = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC,
                                        size.x, size.y);
        if (!atlas) return {};
        // The SDL software triangle rasterizer expects straight alpha.
        std::vector<Uint8> rgba(bytes.begin(), bytes.end());
        for (size_t i = 0; i < rgba.size(); i += 4) {
            int a = rgba[i + 3];
            if (a && a < 255) {
                for (int c = 0; c < 3; ++c)
                    rgba[i + c] = Uint8(rgba[i + c] * 255 / a);
            }
        }
        SDL_UpdateTexture(atlas, nullptr, rgba.data(), size.x * 4);
        SDL_SetTextureBlendMode(atlas, SDL_BLENDMODE_BLEND);
        return reinterpret_cast<Rml::TextureHandle>(atlas);
    }
    void ReleaseTexture(Rml::TextureHandle texture) override {
        SDL_DestroyTexture(reinterpret_cast<SDL_Texture*>(texture));
    }
    void EnableScissorRegion(bool enabled) override { clipping = enabled; }
    void SetScissorRegion(Rml::Rectanglei r) override {
        clip = {r.Left(), r.Top(), r.Width(), r.Height()};
    }
#endif
    Rml::TextureHandle LoadTexture(Rml::Vector2i& size, const Rml::String& source) override {
        if (source != "marquee" && !(source.size() == 5 && source.substr(0, 4) == "icon" &&
                                     source[4] >= '0' && source[4] <= '8'))
            return {};
        auto sprite = source == "marquee" ? Marquee() : ControlIcon(source[4] - '0');
        size = {sprite.width, sprite.height};
        auto handle = GenerateTexture({reinterpret_cast<const Rml::byte*>(sprite.pixels.data()),
                                       sprite.pixels.size() * sizeof(SDL_Color)},
                                      size);
#ifndef CONTROLS_GPU
        SDL_SetTextureScaleMode(reinterpret_cast<SDL_Texture*>(handle), SDL_SCALEMODE_NEAREST);
#endif
        return handle;
    }
};
