#include "FixedCamera.hpp"

namespace
{
    Matrix savedCameraMatrix;
    int32_t savedDrawingOffsetX;
    int32_t savedDrawingOffsetY;
} // namespace

extern "C"
{
    void EFE_ENTRY(setupFixedCamera)()
    {
        savedCameraMatrix   = libgs_REFERENCE_MATRIX;
        savedDrawingOffsetX = DRAWING_OFFSET_X;
        savedDrawingOffsetY = DRAWING_OFFSET_Y;
        EFE_ENTRY(applyFixedCameraView)();
    }

    void EFE_ENTRY(restoreCameraView)()
    {
        libgs_GsSetProjection(VIEWPORT_DISTANCE);
        DRAWING_OFFSET_X       = savedDrawingOffsetX;
        DRAWING_OFFSET_Y       = savedDrawingOffsetY;
        libgs_REFERENCE_MATRIX = savedCameraMatrix;
        libgs_GsSetLsMatrix(&libgs_REFERENCE_MATRIX);
    }
}
