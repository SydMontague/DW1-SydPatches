#pragma once

#include "libgs.hpp"
#include "stddef.hpp"

extern "C"
{
    struct RECT
    {
        int16_t x;
        int16_t y;
        int16_t width;
        int16_t height;
    };

    struct DISPENV
    {
        RECT display;
        RECT screen;
        uint8_t interlace;
        uint8_t rgb24;
        uint8_t padding[2];
    };

    struct DRAWENV
    {
        RECT clip;
        int16_t offset[2];
        RECT textureWindow;
        uint16_t texturePage;
        uint8_t dither;
        uint8_t drawOnDisplay;
        uint8_t clearBackground;
        uint8_t red;
        uint8_t green;
        uint8_t blue;
        uint32_t commands[16];
    };

    static_assert(sizeof(RECT) == 8 && sizeof(DISPENV) == 20 && sizeof(DRAWENV) == 92);

    DISPENV* libgpu_SetDefDispEnv(DISPENV* env, int32_t x, int32_t y, int32_t width, int32_t height);
    DRAWENV* libgpu_SetDefDrawEnv(DRAWENV* env, int32_t x, int32_t y, int32_t width, int32_t height);
    DISPENV* libgpu_PutDispEnv(DISPENV* env);
    DRAWENV* libgpu_PutDrawEnv(DRAWENV* env);

    struct POLY_FT4
    {
        uint8_t tag[4];
        uint8_t r0;
        uint8_t g0;
        uint8_t b0;
        uint8_t code;
        int16_t x0;
        int16_t y0;
        uint8_t u0;
        uint8_t v0;
        uint16_t clut;
        int16_t x1;
        int16_t y1;
        uint8_t u1;
        uint8_t v1;
        uint16_t tpage;
        int16_t x2;
        int16_t y2;
        uint8_t u2;
        uint8_t v2;
        uint16_t pad1;
        int16_t x3;
        int16_t y3;
        uint8_t u3;
        uint8_t v3;
        uint16_t pad2;
    };

    struct POLY_F4
    {
        uint8_t tag[4];
        uint8_t r0;
        uint8_t g0;
        uint8_t b0;
        uint8_t code;
        int16_t x0;
        int16_t y0;
        int16_t x1;
        int16_t y1;
        int16_t x2;
        int16_t y2;
        int16_t x3;
        int16_t y3;
    };

    struct POLY_FT3
    {
        uint8_t tag[4];
        uint8_t r0;
        uint8_t g0;
        uint8_t b0;
        uint8_t code;
        int16_t x0;
        int16_t y0;
        uint8_t u0;
        uint8_t v0;
        uint16_t clut;
        int16_t x1;
        int16_t y1;
        uint8_t u1;
        uint8_t v1;
        uint16_t tpage;
        int16_t x2;
        int16_t y2;
        uint8_t u2;
        uint8_t v2;
        uint16_t pad1;
    };

    struct POLY_GT3
    {
        uint8_t tag[4];
        uint8_t r0;
        uint8_t g0;
        uint8_t b0;
        uint8_t code;
        int16_t x0;
        int16_t y0;
        uint8_t u0;
        uint8_t v0;
        uint16_t clut;
        uint8_t r1;
        uint8_t g1;
        uint8_t b1;
        uint8_t pad1;
        int16_t x1;
        int16_t y1;
        uint8_t u1;
        uint8_t v1;
        uint16_t tpage;
        uint8_t r2;
        uint8_t g2;
        uint8_t b2;
        uint8_t pad2;
        int16_t x2;
        int16_t y2;
        uint8_t u2;
        uint8_t v2;
        uint16_t pad3;
    };

    struct POLY_GT4
    {
        uint8_t tag[4];
        uint8_t r0;
        uint8_t g0;
        uint8_t b0;
        uint8_t code;
        int16_t x0;
        int16_t y0;
        uint8_t u0;
        uint8_t v0;
        uint16_t clut;
        uint8_t r1;
        uint8_t g1;
        uint8_t b1;
        uint8_t pad1;
        int16_t x1;
        int16_t y1;
        uint8_t u1;
        uint8_t v1;
        uint16_t tpage;
        uint8_t r2;
        uint8_t g2;
        uint8_t b2;
        uint8_t pad2;
        int16_t x2;
        int16_t y2;
        uint8_t u2;
        uint8_t v2;
        uint16_t pad3;

        uint8_t r3;
        uint8_t g3;
        uint8_t b3;
        uint8_t pad4;
        int16_t x3;
        int16_t y3;
        uint8_t u3;
        uint8_t v3;
        uint16_t pad5;
    };

    struct POLY_G4
    {
        uint8_t tag[4];

        uint8_t r0;
        uint8_t g0;
        uint8_t b0;
        uint8_t code;
        int16_t x0;
        int16_t y0;

        uint8_t r1;
        uint8_t g1;
        uint8_t b1;
        uint8_t pad1;
        int16_t x1;
        int16_t y1;

        uint8_t r2;
        uint8_t g2;
        uint8_t b2;
        uint8_t pad2;
        int16_t x2;
        int16_t y2;

        uint8_t r3;
        uint8_t g3;
        uint8_t b3;
        uint8_t pad3;
        int16_t x3;
        int16_t y3;
    };

    struct LINE_F2
    {
        uint8_t tag[4];
        uint8_t r0;
        uint8_t g0;
        uint8_t b0;
        uint8_t code;
        int16_t x0;
        int16_t y0;
        int16_t x1;
        int16_t y1;
    };

    struct LINE_F3
    {
        uint8_t tag[4];
        uint8_t r0;
        uint8_t g0;
        uint8_t b0;
        uint8_t code;
        int16_t x0;
        int16_t y0;
        int16_t x1;
        int16_t y1;
        int16_t x2;
        int16_t y2;
        uint32_t pad;
    };

    struct LINE_F4
    {
        uint8_t tag[4];
        uint8_t r0;
        uint8_t g0;
        uint8_t b0;
        uint8_t code;
        int16_t x0;
        int16_t y0;
        int16_t x1;
        int16_t y1;
        int16_t x2;
        int16_t y2;
        int16_t x3;
        int16_t y3;
        uint32_t pad;
    };

    struct SPRT
    {
        GsOT_TAG tag;
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t code;
        int16_t x;
        int16_t y;
        uint8_t u;
        uint8_t v;
        uint16_t clut;
        int16_t width;
        int16_t height;
    };

    struct SPRT8
    {
        GsOT_TAG tag;
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t code;
        int16_t x;
        int16_t y;
        uint8_t u;
        uint8_t v;
        uint16_t clut;
    };

    struct TIM_IMAGE
    {
        uint32_t mode;
        RECT* clutRect;
        uint32_t* clutPtr;
        RECT* pixelRect;
        uint32_t* pixelPtr;
    };

    struct DR_OFFSET
    {
        uint32_t* tag;
        uint32_t code[2];
    };

    struct RGB5551
    {
        uint16_t red   : 5;
        uint16_t green : 5;
        uint16_t blue  : 5;
        uint16_t alpha : 1;
    };

    struct DR_LOAD
    {
        GsOT_TAG tag;
        uint32_t command;
        RECT destination;
        RGB5551 data[26]; // The SDK writes a cache-clear command immediately after the uploaded pixels.
    };

    struct DR_TPAGE
    {
        uint8_t tag[4];
        uint32_t code;
    };

    constexpr void libgpu_SetPolyGT3(POLY_GT3* prim)
    {
        prim->tag[3] = 9;
        prim->code   = 0x34;
    }

    constexpr void libgpu_SetPolyGT4(POLY_GT4* prim)
    {
        prim->tag[3] = 12;
        prim->code   = 0x3C;
    }

    void libgpu_SetPolyFT3(POLY_FT3* prim);
    void libgpu_SetPolyFT4(POLY_FT4* prim);
    void libgpu_SetPolyF4(POLY_F4* prim);
    void libgpu_SetPolyG4(POLY_G4* prim);
    void libgpu_SetLineF2(LINE_F2* prim);
    void libgpu_SetLineF3(LINE_F3* prim);
    void libgpu_SetLineF4(LINE_F4* prim);
    void libgpu_SetDrawLoad(DR_LOAD* packet, const RECT* rect);
    void libgpu_AddPrim(void* ot, void* prim);
    void libgpu_ClearImage(const RECT* rect, uint32_t red, uint32_t green, uint32_t blue);
    int32_t libgpu_LoadImage(const RECT* rect, const void* data);
    int32_t libgpu_LoadImage2(const RECT* rect, const void* data);
    uint16_t libgpu_GetClut(int32_t x, int32_t y);
    int32_t libgpu_DrawSync(int32_t mode);
    uint16_t libgpu_GetTPage(int32_t textureMode, int32_t transparency, int32_t x, int32_t y);
    void libgpu_SetSemiTrans(void* prim, int32_t abe);
    void libgpu_StoreImage(const RECT* rect, uint32_t* buffer);
    uint32_t libgpu_OpenTIM(uint8_t* buffer);
    TIM_IMAGE* libgpu_ReadTIM(TIM_IMAGE* image);
    int32_t libgpu_MoveImage(const RECT* rect, int32_t x, int32_t y);
    void libgpu_LoadClut(void* buffer, int32_t x, int32_t y);
    int32_t libgpu_ResetGraph(int32_t mode);
    void libgpu_SetGraphDebug(int32_t level);
    void libgpu_SetDispMask(int mask);
    void libgpu_SetDrawOffset(DR_OFFSET* p, const uint16_t* ofs);
}

// validation
static_assert(sizeof(RECT) == 8);
static_assert(sizeof(POLY_FT3) == 0x20);
static_assert(sizeof(POLY_FT4) == 0x28);
static_assert(sizeof(POLY_GT3) == 10 * 4);
static_assert(sizeof(POLY_GT4) == 13 * 4);
static_assert(sizeof(POLY_F4) == 24);
static_assert(sizeof(POLY_G4) == 36);
static_assert(sizeof(DR_OFFSET) == 12);
static_assert(sizeof(RGB5551) == 2);
static_assert(sizeof(DR_LOAD) == 0x44 && __builtin_offsetof(DR_LOAD, data) == 0x10);
