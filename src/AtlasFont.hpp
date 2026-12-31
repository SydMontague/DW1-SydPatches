#pragma once

#include "Font.hpp"
#include "UIElements.hpp"
#include "extern/dtl/runtime_array.hpp"
#include "extern/dw1.hpp"
#include "extern/libgpu.hpp"

constexpr auto COLORCODE_NONE       = "\xE0\x00";
constexpr auto COLORCODE_WHITE      = "\xE0\x01";
constexpr auto COLORCODE_BLUE       = "\xE0\x02";
constexpr auto COLORCODE_RED        = "\xE0\x03";
constexpr auto COLORCODE_PINK       = "\xE0\x04";
constexpr auto COLORCODE_GREEN      = "\xE0\x05";
constexpr auto COLORCODE_LIGHT_BLUE = "\xE0\x06";
constexpr auto COLORCODE_YELLOW     = "\xE0\x07";
constexpr auto COLORCODE_BLACK      = "\xE0\x08";
constexpr auto COLORCODE_GREY       = "\xE0\x09";
constexpr auto COLORCODE_ORANGE     = "\xE0\x0A";

// Vanilla Text Colors, converted from the FONT_CLUT
constexpr RGB8 TEXTBOX_COLOR_NONE       = {.red = 0x00, .green = 0x00, .blue = 0x00};
constexpr RGB8 TEXTBOX_COLOR_WHITE      = {.red = 0xd6, .green = 0xd6, .blue = 0xd6};
constexpr RGB8 TEXTBOX_COLOR_BLUE       = {.red = 0x00, .green = 0x00, .blue = 0xff};
constexpr RGB8 TEXTBOX_COLOR_RED        = {.red = 0xE7, .green = 0x31, .blue = 0x29};
constexpr RGB8 TEXTBOX_COLOR_PINK       = {.red = 0xFF, .green = 0x32, .blue = 0x86};
constexpr RGB8 TEXTBOX_COLOR_GREEN      = {.red = 0x9C, .green = 0xDE, .blue = 0x94};
constexpr RGB8 TEXTBOX_COLOR_LIGHT_BLUE = {.red = 0x94, .green = 0xAD, .blue = 0xFF};
constexpr RGB8 TEXTBOX_COLOR_YELLOW     = {.red = 0xFF, .green = 0xFF, .blue = 0x00};
constexpr RGB8 TEXTBOX_COLOR_BLACK      = {.red = 0x00, .green = 0x00, .blue = 0x08};
constexpr RGB8 TEXTBOX_COLOR_GREY       = {.red = 0x84, .green = 0x84, .blue = 0x84};
constexpr RGB8 TEXTBOX_COLOR_ORANGE     = {.red = 0xE7, .green = 0x8C, .blue = 0x5A};

constexpr RGB8 TEXT_COLOR_WHITE        = TEXTBOX_COLOR_WHITE;
constexpr RGB8 TEXT_COLOR_PURE_WHITE   = {.red = 0xff, .green = 0xff, .blue = 0xff};
constexpr RGB8 TEXT_COLOR_BLUE         = {.red = 0x29, .green = 0x8e, .blue = 0xd6};
constexpr RGB8 TEXT_COLOR_YELLOW       = {.red = 0xFF, .green = 0xFF, .blue = 0x53};
constexpr RGB8 TEXT_COLOR_LIGHT_YELLOW = {.red = 0xFF, .green = 0xFA, .blue = 0x75};
constexpr RGB8 TEXT_COLOR_LIGHT_BLUE   = {.red = 0xAF, .green = 0xFF, .blue = 0xFF};
constexpr RGB8 TEXT_COLOR_GREY         = TEXTBOX_COLOR_GREY;
constexpr RGB8 TEXT_COLOR_LIGHT_GREY   = {.red = 0xb7, .green = 0xb7, .blue = 0xb7};
constexpr RGB8 TEXT_COLOR_PINK         = TEXTBOX_COLOR_PINK;
constexpr RGB8 TEXT_COLOR_GREEN        = {.red = 0x32, .green = 0xFF, .blue = 0x32};
constexpr RGB8 TEXT_COLOR_X_BLUE       = {.red = 0x78, .green = 0x7c, .blue = 0xcf}; // PS1 X Button

struct AtlasString
{
    dtl::runtime_array<SPRT> data{};
    int16_t width{};
    int16_t height{};
    uint8_t tpage{};

    AtlasString() {};
    AtlasString(dtl::runtime_array<SPRT> data, uint8_t tpage, int16_t width, int16_t height)
        : data(dtl::move(data))
        , tpage(tpage)
        , width(width)
        , height(height)
    {
    }

    void render(int32_t depth) const;
    int32_t getWidth() const;
    void enableShadow(bool enabled);
    void setColor(RGB8 color);
    void setColor(uint8_t r, uint8_t g, uint8_t b);
    void setPosition(int32_t x, int32_t y);
    void setAlignment(RECT rect, AlignmentX alignX, AlignmentY alignY);
};

struct AtlasGlyph
{
    RECT rect;
    uint8_t width;
};

struct RenderSettings
{
    int16_t x;
    int16_t y;
    uint8_t baseClut  = 0;
    RGB8 color        = TEXT_COLOR_WHITE;
    int16_t width     = 0;
    int16_t height    = 0;
    AlignmentX alignX = AlignmentX::LEFT;
    AlignmentY alignY = AlignmentY::TOP;
};

struct AtlasFont
{
public:
    AtlasFont();
    void init(Font* font, int32_t x, int32_t y, int32_t maxWidth = 64);

    AtlasString render(const char* string, const RenderSettings& settings) const;
    AtlasString render(const uint8_t* string, const RenderSettings& settings) const;
    void renderSlow(const char* string, int32_t depth, const RenderSettings& settings) const;
    void renderSlow(const uint8_t* string, int32_t depth, const RenderSettings& settings) const;
    int32_t getWidth(const uint8_t* string) const;
    int32_t getLineWidth(const uint8_t* string) const;
    int32_t getHeight(const uint8_t* string) const;

private:
    struct FillResult
    {
        int32_t count;
        int32_t areaWidth;
        int32_t areaHeight;
    };

    FillResult fillSPRT(SPRT* dst, const uint8_t* string, const RenderSettings& settings) const;
    int32_t getLineStartX(const uint8_t* string, const RenderSettings& settings) const;
    int32_t getStartY(int32_t areaHeight, const RenderSettings& settings) const;

    Font* font;
    dtl::runtime_array<AtlasGlyph> glyphs;
    uint8_t tpage;
};

const AtlasFont& getAtlas5px();
const AtlasFont& getAtlas7px();
const AtlasFont& getAtlasVanilla();
const AtlasFont& getAtlasNumbers();
void initFonts();
