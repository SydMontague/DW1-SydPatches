#pragma once
#include "extern/dw1.hpp"

extern "C"
{
    void getDrawingOffsetCopy(int32_t* offsetX, int32_t* offsetY);
    void addScreenPolyFT3(POLY_FT3* prim, SVector* vec1, SVector* vec2, SVector* vec3);
    void addScreenPolyFT4(POLY_FT4* prim, SVector* vec1, SVector* vec2, SVector* vec3, SVector* vec4);
    void renderParticleFlash(ParticleFlashData* data);
    void translateConditionFXToEntity(Entity* entity, SVector* out);
    void renderSprite(GsSPRITE* sprite, int16_t x, int16_t y, uint32_t distance, int32_t scaleX, int32_t scaleY);
    void renderTMDModel(TMDModel* model,
                        int32_t objId,
                        GsCOORDINATE2* baseCoord,
                        GsCOORDINATE2* superCoord,
                        Vector* translation,
                        SVector* rotation,
                        Vector* scale);
    void renderFXParticle(SVector* pos, int16_t scale, const RGB8* color);
    void addFXPrim(POLY_FT4* prim, int16_t x, int16_t y, uint32_t scaleX, int16_t scaleY, uint32_t distance);
}
