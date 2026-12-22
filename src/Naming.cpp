
#include "AtlasFont.hpp"
#include "GameObjects.hpp"
#include "Helper.hpp"
#include "Input.hpp"
#include "Sound.hpp"
#include "UIBox.hpp"
#include "UIElements.hpp"
#include "Utils.hpp"
#include "VanillaTextbox.hpp"
#include "extern/dtl/array.hpp"
#include "extern/dtl/unique_ptr.hpp"
#include "extern/dw1.hpp"

namespace
{
    constexpr dtl::array<const char*, 9> left{{
        "ABCDE",
        "FGHIJ",
        "KLMNO",
        "PQRST",
        "UVWXY",
        "Z   \x81\x7e",
        ".,:;?",
        "!\\\x81\x75\x81\x76+",
        "-=\x81\x9b\x81\xa0\x81\xa2",
    }};

    constexpr dtl::array<const char*, 9> right{{
        "abcde",
        "fghij",
        "klmno",
        "pqrst",
        "uvwxy",
        "z    ",
        "01234",
        "56789",
        "     ",
    }};

    constexpr bool isNameFull(Pair<int32_t, int32_t> length)
    {
        return length.first >= 12 || length.second >= (NAMING_BUFFER.size() - 2);
    }

    class NameSelctorBox
    {
        static constexpr RECT final{.x = -145, .y = -91, .width = 290, .height = 138};

    public:
        NameSelctorBox(int16_t originX, int16_t originY, bool isTransparent)
            : box(final,
                  isTransparent ? RGB8{} : UIBox::DEFAULT_COLOR,
                  isTransparent,
                  RECT{.x = originX, .y = originY, .width = 10, .height = 10})
        {
        }

        void tick()
        {
            box.tick();
            if (box.getState() != UIBox::State::OPENED) return;

            if (isKeyDown(InputButtons::BUTTON_DOWN)) moveCursor(0, 1);
            if (isKeyDown(InputButtons::BUTTON_UP)) moveCursor(0, -1);
            if (isKeyDown(InputButtons::BUTTON_LEFT)) moveCursor(-1, 0);
            if (isKeyDown(InputButtons::BUTTON_RIGHT)) moveCursor(1, 0);
            if (isKeyDownPolled(InputButtons::BUTTON_L1 | InputButtons::BUTTON_R1) && selected_col != -1) {
                selected_col = ring(selected_col + 5, 0, 10);
                playSound(0, 2);
            }
            if (isKeyDownPolled(InputButtons::BUTTON_START)) {
                selected_col = -1;
                selected_row = 8;
                playSound(0, 2);
            }
            if (isKeyDownPolled(InputButtons::BUTTON_CIRCLE)) {
                selected_col = -1;
                selected_row = 4;
                playSound(0, 2);
            }
            if (isKeyDownPolled(InputButtons::BUTTON_SQUARE)) clearName();
            if (isKeyDownPolled(InputButtons::BUTTON_TRIANGLE)) removeLastGlyph();
            if (isKeyDownPolled(InputButtons::BUTTON_CROSS)) {
                if (selected_col != -1)
                    addSelectedGlyph();
                else {
                    if (selected_row == 4)
                        removeLastGlyph();
                    else if (selected_row == 6)
                        clearName();
                    else if (selected_row == 8) {
                        if (jis_len(NAMING_BUFFER.data()).first == 0)
                            playSound(0, 11);
                        else {
                            playSound(0, 3);
                            SCRIPT_STATE_2 = 21;
                        }
                    }
                }
            }
        }

        void render(int32_t layer)
        {
            if (box.getState() == UIBox::State::OPENED) {
                renderSelectionBox();
                renderText();
                renderVerticalSeperator(final.x + 64, final.y + 2, final.height - 4, layer);
                drawLine2P(0x6a6150, final.x + 175, final.y + 5, final.x + 175, final.y + final.height - 6, layer, 0);
            }
            box.render(5);
        }
        void close() { box.close(); }
        bool isClosed() { return box.getState() == UIBox::State::CLOSED; }

    private:
        void moveCursor(int16_t x, int16_t y)
        {
            selected_row = ring(selected_row + y, 0, 9);
            selected_col = ring(selected_col + x, -1, 10);

            if (selected_col == -1) {
                if (y == 0) y = 1;
                while (selected_row != 4 && selected_row != 6 && selected_row != 8)
                    selected_row = ring(selected_row + y, 0, 9);
            }
            playSound(0, 2);
        }

        void clearName()
        {
            NAMING_BUFFER = {};
            playSound(0, 3);
        }

        void removeLastGlyph()
        {
            auto length = jis_len(NAMING_BUFFER.data());
            if (length.first != 0) {
                auto end                = jis_at_index(NAMING_BUFFER.data(), length.first - 1);
                auto diff               = end - NAMING_BUFFER.data();
                NAMING_BUFFER[diff]     = 0;
                NAMING_BUFFER[diff + 1] = 0;
                playSound(0, 3);
            }
        }

        void addSelectedGlyph()
        {
            auto glyphRow = selected_col < 5 ? left[selected_row] : right[selected_row];
            auto glyph    = jis_at_index(reinterpret_cast<const uint8_t*>(glyphRow), selected_col % 5);
            auto length   = jis_len(NAMING_BUFFER.data());

            if (isNameFull(length) || (length.first == 0 && *glyph == ' ')) {
                playSound(0, 11);
            }
            else {
                jis_concat_glyph(NAMING_BUFFER.data(), glyph);

                playSound(0, 3);
                auto newLength = jis_len(NAMING_BUFFER.data());
                if (isNameFull(newLength)) {
                    selected_col = -1;
                    selected_row = 8;
                }
            }
        }

        int16_t getSelectorPosX()
        {
            if (selected_col < 0) return final.x + 14;
            if (selected_col < 5) return final.x + selected_col * 18 + 78;

            return final.x + selected_col * 18 + 100;
        }

        int16_t getSelectorPosY() { return final.y + selected_row * 14 + 6; }

        void renderSelectionBox()
        {
            auto width = selected_col < 0 ? 42 : 14;
            auto posX  = getSelectorPosX() - 4;
            auto posY  = getSelectorPosY() - 4;
            renderSelectorBox(posX, posY, width, 14, 5);
        }

        void renderText()
        {
            const auto& font = getAtlasVanilla();
            RenderSettings settings{
                .x        = 0,
                .y        = 0,
                .baseClut = 1,
                .color    = TEXT_COLOR_WHITE,
                .width    = 12,
                .height   = 12,
                .alignX   = AlignmentX::LEFT,
                .alignY   = AlignmentY::BOTTOM,
            };

            for (auto row = 0; row < left.size(); row++) {
                const auto& glyphRow = left[row];
                for (auto i = 0; i < 5; i++) {
                    dtl::array<uint8_t, 4> buffer{};
                    jis_concat_glyph(buffer.data(), jis_at_index(reinterpret_cast<const uint8_t*>(glyphRow), i));
                    settings.x = final.x + i * 18 + 78;
                    settings.y = final.y + row * 14 + 6;
                    font.renderSlow(buffer.data(), 5, settings);
                }
            }

            for (auto row = 0; row < right.size(); row++) {
                const auto& glyphRow = right[row];
                for (auto i = 0; i < 5; i++) {
                    dtl::array<uint8_t, 4> buffer{};
                    jis_concat_glyph(buffer.data(), jis_at_index(reinterpret_cast<const uint8_t*>(glyphRow), i));
                    settings.x = final.x + i * 18 + 190;
                    settings.y = final.y + row * 14 + 6;
                    font.renderSlow(buffer.data(), 5, settings);
                }
            }

            settings.x = final.x + 14;
            settings.y = final.y + 4 * 14 + 6;
            font.renderSlow("Back", 5, settings);
            settings.y = final.y + 6 * 14 + 6;
            font.renderSlow("Clear", 5, settings);
            settings.y = final.y + 8 * 14 + 6;
            font.renderSlow("OK", 5, settings);
            settings.y     = final.y + 0 * 14 + 6;
            settings.color = TEXT_COLOR_YELLOW;
            font.renderSlow("Name", 5, settings);
        }

        UIBox box;
        int16_t selected_row{0};
        int16_t selected_col{0};
    };

    class NamePreviewBox
    {
        static constexpr RECT final{.x = -145, .y = 60, .width = 156, .height = 24};
        static constexpr RenderSettings settings{
            .x        = final.x + 5,
            .y        = final.y,
            .baseClut = 1,
            .color    = TEXT_COLOR_WHITE,
            .width    = final.width,
            .height   = final.height,
            .alignX   = AlignmentX::LEFT,
            .alignY   = AlignmentY::CENTER,
        };

    public:
        NamePreviewBox(int16_t originX, int16_t originY, bool isTransparent)
            : box(final,
                  isTransparent ? RGB8{} : UIBox::DEFAULT_COLOR,
                  isTransparent,
                  RECT{.x = originX, .y = originY, .width = 10, .height = 10})
        {
        }

        void tick() { box.tick(); }
        void render(int32_t layer)
        {
            if (box.getState() == UIBox::State::OPENED) {
                const auto& font = getAtlasVanilla();
                auto length      = jis_len(NAMING_BUFFER.data());
                font.renderSlow(NAMING_BUFFER.data(), layer, settings);
                auto width = font.getWidth(NAMING_BUFFER.data());
                if (!isNameFull(length))
                    renderHorizontalSeperator(settings.x + width, settings.y + 16, 12, layer, TEXT_COLOR_YELLOW);
            }
            box.render(layer);
        }
        void close() { box.close(); }
        bool isClosed() { return box.getState() == UIBox::State::CLOSED; }

    private:
        UIBox box;
    };

    dtl::unique_ptr<NameSelctorBox> name;
    dtl::unique_ptr<NamePreviewBox> preview;

    void tickNamingBox(int32_t)
    {
        name->tick();
        preview->tick();

        if (name->isClosed() && preview->isClosed()) {
            removeObject(ObjectID::NAMING_BOX, 0);
            name.reset();
            preview.reset();
        }
    }

    void renderNamingBox(int32_t)
    {
        name->render(5);
        preview->render(5);
    }
} // namespace

void setupNameSelectorBox()
{
    auto jijiPos = getJijimonPosition();
    name         = dtl::make_unique<NameSelctorBox>(jijiPos.screenX, jijiPos.screenY, (NAMING_BOX_FLAG & 2) != 0);
    preview      = dtl::make_unique<NamePreviewBox>(jijiPos.screenX, jijiPos.screenY, (NAMING_BOX_FLAG & 2) != 0);
    addObject(ObjectID::NAMING_BOX, 0, tickNamingBox, renderNamingBox);
}

void closeNameSelectorBox()
{
    name->close();
    preview->close();
}

void initializeNamingBuffer(int32_t mode)
{
    if ((mode & 2) == 0) {
        NAMING_BUFFER[0] = 0;
        SCRIPT_STATE_2   = 0;
    }
    else {
        closeBox(0);
        SCRIPT_STATE_2 = 20;
        if ((mode & 1) == 0)
            strncpy(NAMING_BUFFER.data(), getDigimonData(DigimonType::TAMER)->name, NAMING_BUFFER.size());
        else
            strncpy(NAMING_BUFFER.data(), PARTNER_ENTITY.name, NAMING_BUFFER.size());
    }

    NAMING_BOX_FLAG     = mode;
    ACTIVE_INSTRUCTION  = 100;
    SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::NONE;
}
