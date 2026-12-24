#pragma once
#include "extern/dtl/algorithm.hpp"
#include "extern/dtl/runtime_array.hpp"
#include "extern/dw1.hpp"
#include "extern/libgs.hpp"

extern "C"
{
    using GetWidthFn     = uint8_t (*)(uint16_t);
    using GetRowFn       = uint16_t (*)(uint16_t, uint8_t);
    using GetCodePointFn = uint16_t (*)(const uint8_t*, uint32_t);
    using GetGlyphWidth  = uint8_t (*)(int32_t);
    using GetGlyphRow    = uint16_t (*)(int32_t, int32_t);
    using GetGlyphIndex  = int32_t (*)(uint16_t);

    struct CustomFont
    {
        uint8_t height;
        bool isWide;
        uint16_t mappingCount;
    };

    struct GlyphMapping
    {
        uint16_t codepoint;
        uint16_t index;
    };

    struct Glyph5PX
    {
        uint8_t width;
        uint8_t rows[6]; // height
    };

    struct Glyph7PX
    {
        uint8_t width;
        uint8_t rows[8]; // height
    };

    struct Font
    {
        uint8_t height;
        uint8_t glyph_count;
        GetGlyphWidth getGlyphWidth;
        GetGlyphRow getGlyphRow;
        GetGlyphIndex getGlyphIndex;
        GetWidthFn getWidth;
        GetRowFn getRow;
        GetCodePointFn getCodePoint;
    };

    struct FixedGlyph
    {
        uint8_t width;
        uint8_t rows[12]; // height
    };

    extern Font vanillaFont;
    extern Font myFont5px;
    extern Font myFont7px;
    extern Font fixedNumbersFont;

    uint16_t drawStringNew2(Font* font, const char* string, int16_t start_x, int16_t start_y);
    uint16_t drawStringNew(Font* font, const uint8_t* string, int16_t start_x, int16_t start_y);

    void renderStringNew(int32_t colorId,
                         int16_t posX,
                         int16_t posY,
                         int16_t uvWidth,
                         int16_t uvHeight,
                         int16_t uvX,
                         int16_t uvY,
                         int32_t offset,
                         int32_t hasShadow);

    void setTextColor(int32_t color);
    int16_t drawGlyph(uint16_t codepoint, uint32_t posX, uint32_t posY);
}
