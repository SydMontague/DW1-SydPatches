#include "../Math.hpp"
#include "Transform.hpp"
#include "Wireframe.hpp"

namespace
{
    constexpr int8_t CORNER_SIGNS[8][3] = {
        {-1, -1, -1},
        {1, -1, -1},
        {1, 1, -1},
        {-1, 1, -1},
        {-1, -1, 1},
        {1, -1, 1},
        {1, 1, 1},
        {-1, 1, 1},
    };
    constexpr uint8_t EDGE_STRIPS[4][4] = {{0, 1, 2, 3}, {5, 4, 7, 6}, {1, 5, 6, 2}, {4, 0, 3, 7}};
} // namespace

extern "C" void EFE_ENTRY(renderWireframeBox)()
{
    using namespace EFETransform;
    const auto* color    = popPointer<const int32_t>();
    const auto extent    = toShortVector(popPointer<const int32_t>());
    const auto center    = toShortVector(popPointer<const int32_t>());
    const auto& instance = *reinterpret_cast<const EFEInstance*>(EFE_INSTANCE_BASE);
    auto rotation        = toShortVector(instance.rotation.data());
    Matrix matrix;
    libgte_RotMatrixZYX(&rotation, &matrix);
    const auto offset = EFE_ENTRY(getWireframeOffset)();

    Position corners[8];
    for (int i = 0; i < 8; ++i) {
        const auto& sign = CORNER_SIGNS[i];
        SVector point{static_cast<int16_t>(sign[0] * extent.x),
                      static_cast<int16_t>(sign[1] * extent.y),
                      static_cast<int16_t>(sign[2] * extent.z)};
        libgte_ApplyMatrixSV(&matrix, &point, &point);
        point += center;
        const auto projected = getMapPosition(point);
        corners[i]           = {static_cast<int16_t>(projected.screenX + offset.x),
                                static_cast<int16_t>(projected.screenY + offset.y)};
    }

    auto* line = static_cast<LINE_F4*>(libgs_GsGetWorkBase());
    for (const auto& strip : EDGE_STRIPS) {
        libgpu_SetLineF4(line);
        line->r0      = color[0];
        line->g0      = color[1];
        line->b0      = color[2];
        const auto p0 = corners[strip[0]];
        const auto p1 = corners[strip[1]];
        const auto p2 = corners[strip[2]];
        const auto p3 = corners[strip[3]];
        line->x0      = p0.x;
        line->y0      = p0.y;
        line->x1      = p1.x;
        line->y1      = p1.y;
        line->x2      = p2.x;
        line->y2      = p2.y;
        line->x3      = p3.x;
        line->y3      = p3.y;
        libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + 0x22, line++);
    }
    libgs_GsSetWorkBase(line);
}
