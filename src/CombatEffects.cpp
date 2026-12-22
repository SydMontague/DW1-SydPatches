#include "DigimonData.hpp"
#include "EFE/Engine.hpp"
#include "EFE/ModelPolygon.hpp"
#include "Effects.hpp"
#include "GameObjects.hpp"
#include "Helper.hpp"
#include "Math.hpp"
#include "UIElements.hpp"
#include "extern/dtl/algorithm.hpp"

namespace
{
    struct FinisherAura
    {
        Entity* owner;
        int16_t age;
        int16_t duration;
    };

    struct Spark
    {
        SVector left;
        SVector right;
    };

    struct FlatBullet
    {
        int32_t age;
        SVector position;
        SVector rotation;
        SVector velocity;
        uint8_t u;
        Entity* owner;
    };

    using BulletPool = dtl::array<FlatBullet, 8>;
    static_assert(sizeof(BulletPool) == 0x120);

    TMDModel* auraModel;
    dtl::array<FinisherAura, 2> auras;
    dtl::array<Spark, 10> sparks;
    BulletPool* bullets;

    constexpr int32_t SPARK_TICKS = 7;
    constexpr auto TEXTURE_PAGE   = getTPage(0, 1, 768, 256);

    // Only the signed U offset of each original type's record is used by the shot.
    constexpr dtl::array<int8_t, 128> BULLET_U_OFFSETS{
        -1, 112, 112, 16,  24,  8,  40,  32, 8,  40, 32, 64, 0,  48, 56, 112, 112, 16,  24,  8,  40, 32, 8,  40, 32, 64,
        0,  48,  72,  112, 112, 16, 24,  8,  40, 32, 8,  40, 32, 64, 0,  48,  72,  112, 112, 16, 24, 8,  40, 32, 8,  40,
        96, 64,  0,   48,  80,  32, 104, 88, 88, 32, -1, 40, 0,  56, 80, 88,  40,  16,  56,  16, 40, 64, 24, 8,  0,  64,
        96, 32,  96,  40,  16,  24, 16,  40, 24, 64, 8,  40, 88, 32, 40, 32,  40,  8,   16,  96, 16, 64, 40, 16, 88, 96,
        40, 8,   32,  40,  40,  32, 32,  88, 88, 40, -1, 88, -1, -1, -1, -1,  -1,  -1,  -1,  -1, -1, -1, -1, -1,
    };

    void initializeSparks()
    {
        // Both auras share the same ten directions for the entire fight.
        for (auto& spark : sparks) {
            SVector offset{};
            offset.x = random2(30) + 30;
            offset.z = random2(400) + 800;
            SVector rotation{};
            rotation.x = random2(4096) / 2;
            rotation.y = rand();

            Matrix matrix;
            libgte_RotMatrixZYX(&rotation, &matrix);
            libgte_ApplyMatrixSV(&matrix, &offset, &spark.left);
            offset.x = -offset.x;
            libgte_ApplyMatrixSV(&matrix, &offset, &spark.right);
        }
    }

    void removeAura(int32_t index)
    {
        removeObject(ObjectID::FINISHER_AURA, index);
        auras[index].owner = nullptr;
    }

    void tickFinisherAura(int32_t index)
    {
        auto& aura = auras[index];
        if (++aura.age > aura.duration) removeAura(index);
    }

    void renderSparks(const Vector& position, int32_t radius, int32_t age)
    {
        SVector center{static_cast<int16_t>(position.x),
                       static_cast<int16_t>(position.y),
                       static_cast<int16_t>(position.z)};
        const auto scale = age * 4096 / SPARK_TICKS * radius / 150;
        const auto fade  = SPARK_TICKS - age;
        auto endpoint    = [&](const SVector& direction) {
            auto point = center;
            point.x += direction.x * scale / 4096;
            point.y += direction.y * scale / 4096;
            point.z += direction.z * scale / 4096;
            return point;
        };

        for (const auto& spark : sparks) {
            auto* prim = static_cast<POLY_FT3*>(libgs_GsGetWorkBase());
            libgpu_SetPolyFT3(prim);
            libgpu_SetSemiTrans(prim, 1);
            prim->r0    = 204 * fade / SPARK_TICKS;
            prim->g0    = 168 * fade / SPARK_TICKS;
            prim->b0    = 40 * fade / SPARK_TICKS;
            prim->tpage = TEXTURE_PAGE;
            prim->clut  = getClut(192, 489);
            prim->u0 = prim->u2 = 48;
            prim->v0 = prim->v1 = 168;
            prim->u1            = 55;
            prim->v2            = 175;
            auto left           = endpoint(spark.left);
            auto right          = endpoint(spark.right);
            addScreenPolyFT3(prim, &center, &left, &right);
        }
    }

    void renderFinisherAura(int32_t index)
    {
        const auto& aura = auras[index];
        const auto& data = *getDigimonData(aura.owner->type);
        const auto age   = aura.age;
        auto width       = 4096;
        if (age < 10) width = 1228 + (4096 - cos(lerp(0, 128, 0, 9, age))) * 2868 / 4096;
        width = width * data.radius / 150;

        const auto height     = dtl::min(age * 1024, 4096) * data.height / 350;
        const auto phase      = lerp(0, 512, 0, 16, age);
        const auto baseHeight = height * 85 / 100;
        const auto pulse      = (height * 15 / 100) * sin(phase) / 4096;

        GsCOORDINATE2 coord;
        auto position = aura.owner->posData->location;
        SVector rotation{};
        Vector scale{width, baseHeight + pulse, width};
        renderTMDModel(auraModel, age / 2 % 3, &coord, nullptr, &position, &rotation, &scale);
        renderTMDModel(auraModel, 3, &coord, nullptr, &position, &rotation, &scale);
        rotation.y = rand();
        scale.x = scale.z = width * 140 / 100;
        renderTMDModel(auraModel, 4, &coord, nullptr, &position, &rotation, &scale);

        if (age < SPARK_TICKS) renderSparks(position, data.radius, age);
    }

    void removeFlatBullet(int32_t index)
    {
        (*bullets)[index].age = -1;
        removeObject(ObjectID::FLAT_BULLET, index);
    }

    void tickFlatBullet(int32_t index)
    {
        auto& shot = (*bullets)[index];
        if (++shot.age >= 58) {
            removeFlatBullet(index);
            return;
        }

        shot.position += shot.velocity;
        AABB box{.center = &shot.position, .extent = {45, 200, 45}};
        const auto target = findAABBHitEntity(&box, shot.owner, 1);
        if (target == -1) return;

        auto* victim = static_cast<DigimonEntity*>(ENTITY_TABLE.table[target]);
        if (victim->stats.isHit) return;

        const auto caster   = ENTITY_TABLE.getEntityIndex(shot.owner).value_or(ENTITY_TABLE.table.size());
        victim->stats.isHit = 1;
        addAttackObject(target, 1, &shot.position, static_cast<uint32_t>(ObjectID::FLAT_BULLET), 0, caster);
        removeFlatBullet(index);
    }

    void renderFlatBullet(int32_t index)
    {
        auto& shot = (*bullets)[index];
        Matrix matrix;
        libgte_RotMatrix(&shot.rotation, &matrix);
        SVector corners[] = {{0, -50, -50}, {0, -50, 50}, {0, 50, -50}, {0, 50, 50}};
        for (auto& corner : corners) {
            libgte_ApplyMatrixSV(&matrix, &corner, &corner);
            corner += shot.position;
        }

        auto* prim = static_cast<POLY_FT4*>(libgs_GsGetWorkBase());
        libgpu_SetPolyFT4(prim);
        libgpu_SetSemiTrans(prim, 1);
        prim->r0 = prim->g0 = prim->b0 = 128;
        prim->tpage                    = TEXTURE_PAGE;
        prim->clut                     = getClut(192, 492);
        setUVDataPolyFT4(prim, shot.u, 160, 7, 7);
        addScreenPolyFT4(prim, &corners[0], &corners[1], &corners[2], &corners[3]);
    }
} // namespace

extern "C"
{
    void EFE_ENTRY(initializeFinisherAuraModel)(uint8_t* texture, TMDModel* model)
    {
        loadTexture(texture, nullptr, nullptr);
        auraModel = model;
        libgs_GsMapModelingData(&model->flags);
        constexpr int32_t outer[] = {60, 60, 60};
        constexpr int32_t inner[] = {90, 90, 90};
        for (int32_t i = 0; i < 5; ++i)
            EFE_ENTRY(setTMDObjectColor)(i, i == 3 ? inner : outer, model);

        for (auto& aura : auras)
            aura.owner = nullptr;
        initializeSparks();
    }

    [[gnu::optimize("Os")]]
    int32_t EFE_ENTRY(addFinisherAura)(Entity* owner, int16_t duration)
    {
        for (int32_t i = 0; i < auras.size(); ++i) {
            if (auras[i].owner) continue;
            auras[i] = {.owner = owner, .age = 0, .duration = duration};
            addObject(ObjectID::FINISHER_AURA, i, tickFinisherAura, renderFinisherAura);
            return i;
        }
        return -1;
    }

    void EFE_ENTRY(removeFinisherAura)(int32_t index)
    {
        removeAura(index);
    }

    void EFE_ENTRY(removeAllFinisherAuras)()
    {
        for (int32_t i = 0; i < auras.size(); ++i)
            removeAura(i);
    }

    uint8_t* EFE_initializeFlatBullets(uint8_t* arena)
    {
        arena   = advanceToNextWord(arena);
        bullets = reinterpret_cast<BulletPool*>(arena);
        for (auto& shot : *bullets)
            shot.age = -1;
        return arena + sizeof(BulletPool);
    }

    [[gnu::optimize("Os")]]
    int32_t EFE_ENTRY(addFlatBullet)(Entity* owner)
    {
        for (int32_t i = 0; i < bullets->size(); ++i) {
            auto& shot = (*bullets)[i];
            if (shot.age >= 0) continue;
            shot.age          = 0;
            shot.owner        = owner;
            const auto type   = getOriginalType(owner->type);
            shot.u            = 96 + BULLET_U_OFFSETS[static_cast<int32_t>(type)];
            auto& matrix      = owner->posData->posMatrix.work;
            const auto offset = static_cast<int16_t>(-getDigimonData(owner->type)->height / 2);
            shot.position     = {0, offset, offset};
            libgte_ApplyMatrixSV(&matrix, &shot.position, &shot.position);
            shot.position += EFEHelpers::toShortVector(matrix.t.data());
            shot.rotation = {.y = owner->posData->rotation.y};
            shot.velocity = {0, 0, -35};
            libgte_ApplyMatrixSV(&matrix, &shot.velocity, &shot.velocity);

            addObject(ObjectID::FLAT_BULLET, i, tickFlatBullet, renderFlatBullet);
            return i;
        }
        return -1;
    }

    [[gnu::optimize("Os")]]
    void EFE_removeAllFlatBullets()
    {
        for (int32_t i = 0; i < bullets->size(); ++i)
            if ((*bullets)[i].age >= 0) removeFlatBullet(i);
    }
}
