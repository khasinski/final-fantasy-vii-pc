#include "window_picture.h"
#include "menu_art.h"
#include <SDL3/SDL.h>
#include <psyz/overlay.h>
#include <psyz/overlay_sdl3_gpu.h>

#include <tri_texture.vert.spv.h>
#include <tri_texture.vert.msl.h>
#include <tri_texture.vert.dxil.h>
#include <texture_rgba.frag.spv.h>
#include <texture_rgba.frag.msl.h>
#include <texture_rgba.frag.dxil.h>

#define PICTURE_ROWS (MENU_HEIGHT + MENU_DIM_ROWS)
#define NUM_VERTICES 12
#define MAX_FACTOR 8

typedef struct {
    float x, y;
    float r, g, b, a;
    float u, v;
} Vertex;

static SDL_Window* s_Window;
static SDL_GPUDevice* s_Device;
static SDL_GPUGraphicsPipeline* s_Pipeline;
static SDL_GPUSampler* s_Sampler;
static SDL_GPUTexture* s_Texture;
static SDL_GPUBuffer* s_Vertices;
static int s_Factor; // texels for a pixel of the menu
static int s_WindowW, s_WindowH;
static int s_Shown;

#define SHADER(name, stageName, numSamplers)                                                                           \
    CreateShader(stageName, numSamplers, name##_spv, sizeof(name##_spv), name##_msl, sizeof(name##_msl), name##_dxil,  \
                 sizeof(name##_dxil))

static SDL_GPUShader* CreateShader(SDL_GPUShaderStage stage, int samplers, const Uint8* spv, size_t spvSize,
                                   const Uint8* msl, size_t mslSize, const Uint8* dxil, size_t dxilSize) {
    SDL_GPUShaderFormat formats = SDL_GetGPUShaderFormats(s_Device);
    SDL_GPUShaderCreateInfo info = {.stage = stage, .num_samplers = samplers, .num_uniform_buffers = 1};

    info.entrypoint = "main";
    if (formats & SDL_GPU_SHADERFORMAT_SPIRV) {
        info.format = SDL_GPU_SHADERFORMAT_SPIRV;
        info.code = spv;
        info.code_size = spvSize;
    } else if (formats & SDL_GPU_SHADERFORMAT_MSL) {
        info.format = SDL_GPU_SHADERFORMAT_MSL;
        info.code = msl;
        info.code_size = mslSize;
        info.entrypoint = "main0";
    } else {
        info.format = SDL_GPU_SHADERFORMAT_DXIL;
        info.code = dxil;
        info.code_size = dxilSize;
    }
    return SDL_CreateGPUShader(s_Device, &info);
}

static void Release(void) {
    if (s_Device != NULL) {
        SDL_ReleaseGPUTexture(s_Device, s_Texture);
        SDL_ReleaseGPUBuffer(s_Device, s_Vertices);
        SDL_ReleaseGPUSampler(s_Device, s_Sampler);
        SDL_ReleaseGPUGraphicsPipeline(s_Device, s_Pipeline);
    }
    s_Texture = NULL;
    s_Vertices = NULL;
    s_Sampler = NULL;
    s_Pipeline = NULL;
    s_Factor = 0;
    s_Shown = 0;
}

static bool CreatePipeline(void) {
    SDL_GPUShader* vertex;
    SDL_GPUShader* fragment;
    SDL_GPUVertexBufferDescription buffer = {.pitch = sizeof(Vertex), .input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX};
    SDL_GPUVertexAttribute attributes[] = {
        {.location = 0, .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset = offsetof(Vertex, x)},
        {.location = 1, .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset = offsetof(Vertex, r)},
        {.location = 2, .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset = offsetof(Vertex, u)},
    };
    SDL_GPUColorTargetDescription target = {
        .format = SDL_GetGPUSwapchainTextureFormat(s_Device, s_Window),
        .blend_state =
            {
                .enable_blend = true,
                .src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE,
                .dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
                .color_blend_op = SDL_GPU_BLENDOP_ADD,
                .src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE,
                .dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
                .alpha_blend_op = SDL_GPU_BLENDOP_ADD,
            },
    };
    SDL_GPUGraphicsPipelineCreateInfo info = {
        .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
        .vertex_input_state = {&buffer, 1, attributes, SDL_arraysize(attributes)},
        .rasterizer_state = {.enable_depth_clip = true}, // PsyZ asks for a device without depth clamping
        .target_info = {.color_target_descriptions = &target, .num_color_targets = 1},
    };
    SDL_GPUSamplerCreateInfo sampler = {
        .min_filter = SDL_GPU_FILTER_LINEAR,
        .mag_filter = SDL_GPU_FILTER_LINEAR,
        .address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
        .address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
        .address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
    };
    SDL_GPUBufferCreateInfo vertices = {.usage = SDL_GPU_BUFFERUSAGE_VERTEX, .size = NUM_VERTICES * sizeof(Vertex)};

    if (s_Pipeline != NULL) {
        return true;
    }
    vertex = SHADER(tri_texture_vert, SDL_GPU_SHADERSTAGE_VERTEX, 0);
    fragment = SHADER(texture_rgba_frag, SDL_GPU_SHADERSTAGE_FRAGMENT, 1);
    if (vertex != NULL && fragment != NULL) {
        info.vertex_shader = vertex;
        info.fragment_shader = fragment;
        s_Pipeline = SDL_CreateGPUGraphicsPipeline(s_Device, &info);
        s_Sampler = SDL_CreateGPUSampler(s_Device, &sampler);
        s_Vertices = SDL_CreateGPUBuffer(s_Device, &vertices);
    }
    SDL_ReleaseGPUShader(s_Device, vertex);
    SDL_ReleaseGPUShader(s_Device, fragment);
    if (s_Pipeline == NULL || s_Sampler == NULL || s_Vertices == NULL) {
        SDL_Log("options menu: %s", SDL_GetError());
        Release();
        return false;
    }
    return true;
}

static void WriteQuad(Vertex* out, float x, float y, float w, float h, float v0, float v1, float u0, float u1) {
    static const float corners[6][2] = {{0, 0}, {1, 0}, {0, 1}, {0, 1}, {1, 0}, {1, 1}};
    int i;

    for (i = 0; i < 6; i++) {
        float cx = corners[i][0], cy = corners[i][1];

        out[i] = (Vertex){(x + w * cx) / s_WindowW * 2 - 1, 1 - (y + h * cy) / s_WindowH * 2, 1, 1, 1, 1,
                          u0 + (u1 - u0) * cx, v0 + (v1 - v0) * cy};
    }
}

static bool Upload(int factor) {
    int w = MENU_WIDTH * factor;
    int h = PICTURE_ROWS * factor;
    Uint32 pictureSize = w * h * 4;
    SDL_GPUTransferBufferCreateInfo info = {.size = pictureSize + NUM_VERTICES * sizeof(Vertex)};
    SDL_GPUTransferBuffer* transfer = SDL_CreateGPUTransferBuffer(s_Device, &info);
    SDL_GPUCommandBuffer* commands;
    SDL_GPUCopyPass* pass;
    Uint32* pixels = transfer != NULL ? SDL_MapGPUTransferBuffer(s_Device, transfer, false) : NULL;
    float shade = (PICTURE_ROWS - 1.0f) / PICTURE_ROWS;
    float screenH = s_WindowH, screenW = s_WindowW;
    bool sent = false;
    int x;
    int y;

    if (pixels != NULL) {
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                pixels[y * w + x] = g_MenuPicture[y / factor * MENU_WIDTH + x / factor];
            }
        }
        // The menu has the 4:3 of the game's screen, the shade covers the whole window.
        if (screenW * 3 > screenH * 4) {
            screenW = screenH * 4 / 3;
        } else {
            screenH = screenW * 3 / 4;
        }
        WriteQuad((Vertex*)(pixels + w * h), 0, 0, s_WindowW, s_WindowH, shade, shade, 0.5f, 0.5f);
        WriteQuad((Vertex*)(pixels + w * h) + 6, (int)(s_WindowW - screenW) / 2, (int)(s_WindowH - screenH) / 2, screenW,
                  screenH, 0, (float)MENU_HEIGHT / PICTURE_ROWS, 0, 1);
        SDL_UnmapGPUTransferBuffer(s_Device, transfer);
        commands = SDL_AcquireGPUCommandBuffer(s_Device);
        if (commands != NULL) {
            SDL_GPUTextureTransferInfo from = {.transfer_buffer = transfer};
            SDL_GPUTextureRegion to = {.texture = s_Texture, .w = w, .h = h, .d = 1};
            SDL_GPUTransferBufferLocation fromVertices = {transfer, pictureSize};
            SDL_GPUBufferRegion toVertices = {s_Vertices, 0, NUM_VERTICES * sizeof(Vertex)};

            pass = SDL_BeginGPUCopyPass(commands);
            SDL_UploadToGPUTexture(pass, &from, &to, true);
            SDL_UploadToGPUBuffer(pass, &fromVertices, &toVertices, true);
            SDL_EndGPUCopyPass(pass);
            sent = SDL_SubmitGPUCommandBuffer(commands);
        }
    }
    SDL_ReleaseGPUTransferBuffer(s_Device, transfer);
    return sent;
}

void WindowPictureUpdate(void) {
    int factor;

    if (s_Device == NULL || !SDL_GetWindowSizeInPixels(s_Window, &s_WindowW, &s_WindowH) || s_WindowW <= 0 ||
        s_WindowH <= 0 || !CreatePipeline()) {
        return;
    }
    // Whole texels for every pixel and a smooth last step: no uneven letters at any size.
    factor = SDL_clamp((s_WindowH + MENU_HEIGHT - 1) / MENU_HEIGHT, 1, MAX_FACTOR);
    if (factor != s_Factor) {
        SDL_GPUTextureCreateInfo info = {
            .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
            .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER,
            .width = MENU_WIDTH * factor,
            .height = PICTURE_ROWS * factor,
            .layer_count_or_depth = 1,
            .num_levels = 1,
        };

        SDL_ReleaseGPUTexture(s_Device, s_Texture);
        s_Texture = SDL_CreateGPUTexture(s_Device, &info);
        s_Factor = s_Texture != NULL ? factor : 0;
    }
    s_Shown = s_Factor != 0 && Upload(factor);
}

void WindowPictureHide(void) { s_Shown = 0; }

static void Render(SDL_GPUCommandBuffer* commands, SDL_GPURenderPass* pass) {
    static const float identity[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    static const float colorScale[4] = {1, 0, 0, 0};
    SDL_GPUViewport viewport = {0, 0, s_WindowW, s_WindowH, 0, 1};
    SDL_Rect scissor = {0, 0, s_WindowW, s_WindowH};
    SDL_GPUTextureSamplerBinding texture = {s_Texture, s_Sampler};
    SDL_GPUBufferBinding vertices = {s_Vertices, 0};

    if (!s_Shown) {
        return;
    }
    SDL_SetGPUViewport(pass, &viewport);
    SDL_SetGPUScissor(pass, &scissor);
    SDL_BindGPUGraphicsPipeline(pass, s_Pipeline);
    SDL_BindGPUFragmentSamplers(pass, 0, &texture, 1);
    SDL_BindGPUVertexBuffers(pass, 0, &vertices, 1);
    SDL_PushGPUVertexUniformData(commands, 0, identity, sizeof(identity));
    SDL_PushGPUFragmentUniformData(commands, 0, colorScale, sizeof(colorScale));
    SDL_DrawGPUPrimitives(pass, NUM_VERTICES, 1, 0, 0);
}

static void Created(SDL_Window* window, SDL_GPUDevice* device) {
    if (device != s_Device) {
        Release();
    }
    s_Window = window;
    s_Device = device;
}

static void Destroyed(void) {
    Release();
    s_Device = NULL;
    s_Window = NULL;
}

void WindowPictureInit(void) {
    Psyz_OverlayInit_SDL3GPU(Created);
    Psyz_OverlayRender_SDL3GPU(Render);
    Psyz_OverlayDestroyCB(Destroyed);
}
