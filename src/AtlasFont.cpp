#include "AtlasFont.hpp"

#include "Font.hpp"
#include "Helper.hpp"
#include "Math.hpp"
#include "Timestamp.hpp"
#include "UIElements.hpp"
#include "Utils.hpp"
#include "extern/dtl/runtime_array.hpp"

namespace
{
    constexpr auto CLUT_X = 208;
    constexpr auto CLUT_Y = 489;

    AtlasFont fontAtlas5px;
    AtlasFont fontAtlas7px;
    AtlasFont fontAtlasNumbers;
    AtlasFont fontAtlasVanilla;

    struct JISIterator
    {
        const uint8_t* string;

        uint16_t operator*()
        {
            auto val1 = string[0];
            if ((val1 & 0x80) == 0) return val1;

            return val1 << 8 | string[1];
        }

        JISIterator& operator++()
        {
            auto val1 = string[0];
            string += ((val1 & 0x80) != 0) + 1;
            return *this;
        }

        JISIterator operator++(int)
        {
            JISIterator old = *this;
            auto val1       = string[0];
            string += ((val1 & 0x80) != 0) + 1;
            return old;
        }
    };

    AtlasGlyph predrawGlyph(Font* font, int32_t index, int16_t x, int16_t y)
    {
        dtl::array<uint8_t, 16 * 16> area{};

        uint8_t font_height   = font->height;
        uint8_t glyph_width   = font->getGlyphWidth(index);
        auto vram_width       = ((glyph_width + 3) / 4) * 4;
        uint8_t* render_start = area.data();

        for (int i = 0; i < font->height; i++) {
            uint16_t row_data = font->getGlyphRow(index, i);
            uint8_t* draw_row = render_start + (vram_width * i) / 2;

            for (int j = 0; j < glyph_width; j += 2) {
                uint8_t tmp = 0;
                if ((row_data & 0x8000) == 0) tmp = 1;
                if ((row_data & 0x4000) == 0) tmp = tmp | 0x10;
                *draw_row = tmp;
                draw_row++;
                row_data = row_data << 2;
            }
        }

        for (int32_t i = 1; i < font->height; i++) {
            uint8_t* src_row = render_start + (vram_width * (i - 1)) / 2;
            uint8_t* dst_row = render_start + (vram_width * i) / 2;
            for (int32_t j = 1; j < glyph_width; j++) {
                auto y_dst = i / 2;
                auto x_dst = j / 2;
                auto y_src = (i - 1) / 2;
                auto x_src = (j - 1) / 2;

                auto src        = src_row[x_src];
                auto& dst       = dst_row[x_dst];
                auto dst_offset = 4 * (j % 2);
                auto src_offset = 4 * ((j % 2) ^ 1);

                if ((src & (0x1 << src_offset)) != 0 && (dst & (0x1 << dst_offset)) == 0) dst |= 2 << dst_offset;
            }
        }

        const RECT rect{
            .x      = x,
            .y      = y,
            .width  = static_cast<int16_t>((glyph_width + 3) / 4),
            .height = font_height,
        };
        libgpu_LoadImage(&rect, reinterpret_cast<uint32_t*>(render_start));
        libgpu_DrawSync(0);

        return {rect, glyph_width};
    }

    constexpr SPRT getSPRT(const RECT& data, int32_t x, int32_t y, RGB8 color, uint8_t baseClut)
    {
        SPRT prim;
        prim.tag.num = 4;
        prim.code    = 0x64;
        prim.r       = (color.red + 1) / 2;
        prim.g       = (color.green + 1) / 2;
        prim.b       = (color.blue + 1) / 2;
        prim.clut    = getClut(CLUT_X, CLUT_Y + baseClut);
        prim.x       = x;
        prim.y       = y;
        prim.u       = 4 * (data.x % 64);
        prim.v       = data.y % 256;
        prim.width   = data.width * 4;
        prim.height  = data.height;

        return prim;
    }

    constexpr bool isControlChar(uint16_t codepoint)
    {
        if (codepoint == '\n') return true;
        if (codepoint >= 0xE000 && codepoint < 0xE040) return true;

        return false;
    }

    constexpr int32_t countGlyphs(const uint8_t* string)
    {

        auto count = 0;
        JISIterator itr{string};
        while (auto codepoint = *itr++) {
            if (!isControlChar(codepoint)) count++;
        }
        return count;
    }

    // mapped to 0xE000-0xE03F, as that area is unused in ShiftJIS and a private use area in Unicode
    constexpr dtl::array<RGB8, 0x40> COLOR_MAPPING{{
        // vanilla colors from CLUT
        TEXTBOX_COLOR_NONE,
        TEXTBOX_COLOR_WHITE,
        TEXTBOX_COLOR_BLUE,
        TEXTBOX_COLOR_RED,
        TEXTBOX_COLOR_PINK,
        TEXTBOX_COLOR_GREEN,
        TEXTBOX_COLOR_LIGHT_BLUE,
        TEXTBOX_COLOR_YELLOW,
        TEXTBOX_COLOR_BLACK,
        TEXTBOX_COLOR_GREY,
        TEXTBOX_COLOR_ORANGE,
        TEXTBOX_COLOR_NONE, // UNUSED/FREE
        TEXTBOX_COLOR_NONE, // UNUSED/FREE
        TEXTBOX_COLOR_NONE, // UNUSED/FREE
        TEXTBOX_COLOR_NONE, // UNUSED/FREE
        TEXTBOX_COLOR_NONE, // UNUSED/FREE
        // other custom colors
    }};

} // namespace

const AtlasFont& getAtlas5px()
{
    return fontAtlas5px;
}

const AtlasFont& getAtlas7px()
{
    return fontAtlas7px;
}

const AtlasFont& getAtlasNumbers()
{
    return fontAtlasNumbers;
}

const AtlasFont& getAtlasVanilla()
{
    return fontAtlasVanilla;
}

void initFonts()
{
    // move stat icons to new space, so that we have enough space for the vanilla font
    RECT src{
        .x      = 356,
        .y      = 186,
        .width  = 68 / 4,
        .height = 11,
    };
    libgpu_MoveImage(&src, 334, 225);

    // use space in ETCTIM8
    fontAtlasVanilla.init(&vanillaFont, 351, 176);
    // use space in ETCTIM1
    fontAtlas5px.init(&myFont5px, 997, 480);
    // use space in ETCTIM5
    fontAtlas7px.init(&myFont7px, 768, 432);
    // use space below ETCTIM2
    fontAtlasNumbers.init(&fixedNumbersFont, 530, 418);
}

AtlasFont::AtlasFont() {}

void AtlasFont::init(Font* f, int32_t x, int32_t y, int32_t maxWidth)
{
    glyphs = dtl::runtime_array<AtlasGlyph>(f->glyph_count);
    font   = f;
    tpage  = (y / 256) * 16 + (x / 64);

    const auto end_x = min(((x / 64) + 1) * 64, x + maxWidth);
    auto current_x   = x;

    for (int32_t i = 0; i < f->glyph_count; i++) {
        auto width = f->getGlyphWidth(i);

        if (current_x + ((width + 3) / 4) > end_x) {
            current_x = x;
            y += f->height;
        }

        glyphs[i] = predrawGlyph(f, i, current_x, y);
        current_x += (width + 3) / 4;
    }
}

int32_t AtlasFont::getWidth(const uint8_t* string) const
{
    JISIterator itr{string};
    auto width    = 0;
    auto maxWidth = 0;

    while (auto codepoint = *itr++) {
        if (codepoint == '\n') {
            maxWidth = dtl::max(maxWidth, width);
            width    = 0;
        }
        if (!isControlChar(codepoint)) {
            auto index = font->getGlyphIndex(codepoint);
            width += glyphs[index].width;
        }
    }

    return dtl::max(maxWidth, width);
}

int32_t AtlasFont::getLineWidth(const uint8_t* string) const
{
    JISIterator itr{string};
    auto width = 0;

    while (auto codepoint = *itr++) {
        if (codepoint == '\n') return width;

        if (!isControlChar(codepoint)) {
            auto index = font->getGlyphIndex(codepoint);
            width += glyphs[index].width;
        }
    }

    return width;
}

int32_t AtlasFont::getHeight(const uint8_t* string) const
{
    JISIterator itr{string};
    auto height = font->height;

    while (auto codepoint = *itr++) {
        if (codepoint == '\n') height += font->height + 1;
    }

    return height;
}

void AtlasFont::renderSlow(const char* string, int32_t depth, const RenderSettings& settings) const
{
    renderSlow(reinterpret_cast<const uint8_t*>(string), depth, settings);
}

int32_t AtlasFont::getLineStartX(const uint8_t* string, const RenderSettings& settings) const
{
    auto x = settings.x;

    if (settings.width <= 0) return x;
    if (settings.alignX == AlignmentX::LEFT) return x;

    const auto lineWidth = getLineWidth(string);
    switch (settings.alignX) {
        case AlignmentX::LEFT: x += 0; break;
        case AlignmentX::CENTER: x += (settings.width - lineWidth) / 2; break;
        case AlignmentX::RIGHT: x += (settings.width - lineWidth); break;
    }

    return x;
}

int32_t AtlasFont::getStartY(int32_t areaHeight, const RenderSettings& settings) const
{
    auto y = settings.y;

    if (settings.height <= 0) return y;
    if (settings.alignY == AlignmentY::TOP) return y;

    switch (settings.alignY) {
        case AlignmentY::TOP: y += 0; break;
        case AlignmentY::CENTER: y += (settings.height - areaHeight) / 2; break;
        case AlignmentY::BOTTOM: y += (settings.height - areaHeight); break;
    }

    return y;
}

AtlasFont::FillResult AtlasFont::fillSPRT(SPRT* prim, const uint8_t* string, const RenderSettings& settings) const
{
    const auto stringHeight = getHeight(string);
    auto startX             = getLineStartX(string, settings);
    auto currentY           = getStartY(stringHeight, settings);
    auto color              = settings.color;
    auto maxWidth           = 0;
    auto currentWidth       = 0;
    auto count              = 0;
    JISIterator itr{string};

    while (auto codepoint = *itr++) {
        if (codepoint == '\n') {
            maxWidth     = dtl::max(currentWidth, maxWidth);
            currentWidth = 0;
            startX       = getLineStartX(itr.string, settings);
            currentY += font->height + 1;
        }
        else if (codepoint >= 0xE000 && codepoint < 0xE040) {
            color = COLOR_MAPPING[codepoint & 0x3F];
        }
        else {
            auto index        = font->getGlyphIndex(codepoint);
            const auto& glyph = glyphs[index];
            *prim++           = getSPRT(glyph.rect, startX + currentWidth, currentY, color, settings.baseClut);
            currentWidth += glyph.width;
            count++;
        }
    }

    return {count, dtl::max(currentWidth, maxWidth), stringHeight};
}

void AtlasFont::renderSlow(const uint8_t* string, int32_t depth, const RenderSettings& settings) const
{
    auto* sprtPrims = reinterpret_cast<SPRT*>(libgs_GsGetWorkBase());
    auto result     = fillSPRT(sprtPrims, string, settings);
    for (auto i = 0; i < result.count; i++)
        addPrim(ACTIVE_ORDERING_TABLE->origin + depth, reinterpret_cast<GsOT_TAG*>(sprtPrims + i));

    auto* tpagePrim   = reinterpret_cast<DR_TPAGE*>(sprtPrims + result.count);
    tpagePrim->tag[3] = 1;
    tpagePrim->code   = 0xe1000400 | tpage;
    addPrim(ACTIVE_ORDERING_TABLE->origin + depth, reinterpret_cast<GsOT_TAG*>(&tpagePrim->tag));
    libgs_GsSetWorkBase(tpagePrim + 1);
}

AtlasString AtlasFont::render(const char* string, const RenderSettings& settings) const
{
    return render(reinterpret_cast<const uint8_t*>(string), settings);
}

AtlasString AtlasFont::render(const uint8_t* string, const RenderSettings& settings) const
{
    dtl::runtime_array<SPRT> data(countGlyphs(string));
    auto result = fillSPRT(data.data(), string, settings);
    return AtlasString(dtl::move(data), tpage, result.areaWidth, result.areaHeight);
}

void AtlasString::enableShadow(bool enabled)
{
    for (auto& entry : data)
        entry.clut = getClut(CLUT_X, CLUT_Y + enabled);
}

void AtlasString::setColor(uint8_t r, uint8_t g, uint8_t b)
{
    for (auto& entry : data) {
        entry.r = (r + 1) / 2;
        entry.g = (g + 1) / 2;
        entry.b = (b + 1) / 2;
    }
}

void AtlasString::setColor(RGB8 color)
{
    setColor(color.red, color.green, color.blue);
}

void AtlasString::setAlignment(RECT rect, AlignmentX alignX, AlignmentY alignY)
{
    auto x = rect.x;
    auto y = rect.y;

    switch (alignX) {
        case AlignmentX::LEFT: x += 0; break;
        case AlignmentX::CENTER: x += (rect.width - width) / 2; break;
        case AlignmentX::RIGHT: x += (rect.width - width); break;
    }

    switch (alignY) {
        case AlignmentY::TOP: y += 0; break;
        case AlignmentY::CENTER: y += (rect.height - height) / 2; break;
        case AlignmentY::BOTTOM: y += (rect.height - height); break;
    }

    setPosition(x, y);
}

void AtlasString::setPosition(int32_t x, int32_t y)
{
    const auto old_x = data[0].x;

    for (auto& entry : data) {
        entry.x = x + (entry.x - old_x);
        entry.y = y;
    }
}

void AtlasString::render(int32_t depth) const
{
    if (data.size() == 0) return;

    auto* sprites = reinterpret_cast<SPRT*>(libgs_GsGetWorkBase());
    dtl::copy(data.begin(), data.end(), sprites);
    for (int32_t i = 0; i < data.size(); i++)
        addPrim(ACTIVE_ORDERING_TABLE->origin + depth, &sprites[i].tag);

    auto* tpagePrim   = reinterpret_cast<DR_TPAGE*>(sprites + data.size());
    tpagePrim->tag[3] = 1;
    tpagePrim->code   = 0xe1000400 | tpage;
    addPrim(ACTIVE_ORDERING_TABLE->origin + depth, reinterpret_cast<GsOT_TAG*>(&tpagePrim->tag));
    libgs_GsSetWorkBase(tpagePrim + 1);
}

int32_t AtlasString::getWidth() const
{
    return width;
}
