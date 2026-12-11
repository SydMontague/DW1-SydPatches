#include "../Helper.hpp"
#include "../Math.hpp"
#include "Transform.hpp"
#include "Wireframe.hpp"

namespace
{
    bool isGridDepthVisible(const MapPos& point)
    {
        // getMapPosition sign-extends the rounded 16-bit GTE depth.
        return static_cast<uint16_t>(point.depth) > 0x200;
    }

    void drawParallelLines(SVector start,
                           SVector end,
                           const SVector& from,
                           const SVector& to,
                           int divisions,
                           const int32_t* color,
                           const Position& offset)
    {
        const SVector step{static_cast<int16_t>((to.x - from.x) / divisions),
                           static_cast<int16_t>((to.y - from.y) / divisions),
                           static_cast<int16_t>((to.z - from.z) / divisions)};
        auto* line = static_cast<LINE_F2*>(libgs_GsGetWorkBase());
        for (int i = 0; i <= divisions; ++i) {
            const auto first = getMapPosition(start);
            if (isGridDepthVisible(first)) {
                const auto last = getMapPosition(end);
                if (isGridDepthVisible(last)) {
                    libgpu_SetLineF2(line);
                    line->r0 = color[0];
                    line->g0 = color[1];
                    line->b0 = color[2];
                    line->x0 = first.screenX + offset.x;
                    line->y0 = first.screenY + offset.y;
                    line->x1 = last.screenX + offset.x;
                    line->y1 = last.screenY + offset.y;
                    libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + 0xFFD, line++);
                }
            }
            start += step;
            end += step;
        }
        libgs_GsSetWorkBase(line);
    }
} // namespace

extern "C"
{
    Position EFE_ENTRY(getWireframeOffset)()
    {
        return {static_cast<int16_t>(SCREEN_WIDTH / 2 - EFE_DRAWING_OFFSET_X),
                static_cast<int16_t>(SCREEN_HEIGHT / 2 - EFE_DRAWING_OFFSET_Y)};
    }

    void EFE_ENTRY(renderWireframeGrid)()
    {
        using namespace EFETransform;
        const auto y          = static_cast<int16_t>(pop());
        const auto zDivisions = static_cast<int16_t>(pop());
        const auto zEnd       = static_cast<int16_t>(pop());
        const auto zStart     = static_cast<int16_t>(pop());
        const auto xDivisions = static_cast<int16_t>(pop());
        const auto xEnd       = static_cast<int16_t>(pop());
        const auto xStart     = static_cast<int16_t>(pop());
        const auto* color     = popPointer<const int32_t>();
        auto rotation         = toShortVector(popPointer<const int32_t>());
        const auto center     = toShortVector(popPointer<const int32_t>());

        SVector corner{xStart, y, zStart};
        SVector alongX{xEnd, y, zStart};
        SVector alongZ{xStart, y, zEnd};
        Matrix matrix;
        libgte_RotMatrixZYX(&rotation, &matrix);
        libgte_ApplyMatrixSV(&matrix, &corner, &corner);
        libgte_ApplyMatrixSV(&matrix, &alongX, &alongX);
        libgte_ApplyMatrixSV(&matrix, &alongZ, &alongZ);

        const auto first  = corner + center;
        const auto offset = EFE_ENTRY(getWireframeOffset)();
        drawParallelLines(first, alongZ + center, corner, alongX, xDivisions, color, offset);
        drawParallelLines(first, alongX + center, corner, alongZ, zDivisions, color, offset);
    }
}
