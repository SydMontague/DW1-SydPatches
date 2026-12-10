#include "../EFE/FixedCamera.hpp"

extern "C"
{
    void BTL_setupFixedCamera()
    {
        libgs_GsSetProjection(512);
        BTL_applyFixedCameraView();
    }

    void BTL_restoreCameraView()
    {
        // The field loop saves these values before ticking and drawing objects.
        DRAWING_OFFSET_X = DRAWING_OFFSET_X_COPY;
        DRAWING_OFFSET_Y = DRAWING_OFFSET_Y_COPY;
        libgs_GsSetProjection(VIEWPORT_DISTANCE_COPY);
        libgs_GsSetRefView2(&GS_VIEWPOINT_COPY);
    }
}
