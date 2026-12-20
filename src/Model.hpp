#pragma once
#include "extern/dtl/optional.hpp"
#include "extern/dw1.hpp"
#include "extern/libgs.hpp"

extern "C"
{
    void initializeDigimonObject(DigimonType type, int32_t instanceId, TickFunction tick);
    void setupEntityMatrix(int32_t entityId);
    void setEntityPosition(int32_t entityId, int32_t posX, int32_t posY, int32_t posZ);
    void setEntityRotation(int32_t entityId, int32_t rotX, int32_t rotY, int32_t rotZ);
    void updateTMDTextureData(TMDModel* model, uint32_t tpage, uint32_t pixelX, uint32_t pixelY, uint32_t clutPage);
    void loadMMD(DigimonType digimonType, EntityType entityType);
    void renderWireframed(GsDOBJ2* obj, int32_t wireFrameShare);
    ModelComponent* getEntityModelComponent(int32_t instance, EntityType entityType);
    EntityType getEntityTypeById(int32_t entityId);
    EntityType getEntityType(Entity* entity);
    void applyMMD(DigimonType digimonType, EntityType entityType, EvoModelData* modelData);
    void removeEntity(DigimonType type, int32_t instanceId);
    void unloadModel(int32_t id, EntityType type);
    void calculateBoneMatrix(Entity* entity, int32_t boneId, Matrix* out);
    void setupModelMatrix(PositionData* data);
    void startAnimation(Entity*, uint32_t animId);
    void tickAnimation(Entity* entity);
    void loadStaticTMD(const char* file, uint8_t* buffer, GsDOBJ2* object, GsCOORDINATE2* coords);
    void projectPosition(GsCOORDINATE2* position, Vector* translation, SVector* rotation, Vector* scale);
    void drawObject(GsDOBJ2* obj, GsOT* ot, int32_t shift);
    void initializeModelComponents();
    void resetFlattenGlobal();
}

// Uploads into the record's existing pixel/CLUT allocation and waits for the GPU.
void uploadModelTexture(uint32_t* texture, ModelComponent* model);
dtl::optional<ModelComponent*> findFreeEFEModel();
void releaseEFEModel(ModelComponent& model);
