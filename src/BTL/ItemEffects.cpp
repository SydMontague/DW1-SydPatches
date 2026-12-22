#include "../CombatSparks.hpp"
#include "../EFE/Helpers.hpp"
#include "../Effects.hpp"
#include "../GameObjects.hpp"
#include "../Helper.hpp"
#include "../Math.hpp"
#include "../extern/BTL.hpp"

namespace
{
    struct ParticleMotion
    {
        SVector velocity;
        // Speed is at most 560 and the drag divisor is at least 30.
        int8_t dragX;
        int8_t dragZ;
    };

    struct ItemBurst
    {
        SVector origin;
        int16_t age;
    };

    struct BuffDisk
    {
        Entity* owner;
        Matrix* bone;
        int32_t age;
        int32_t trailAge;
        int32_t targetWidth;
        int32_t targetHeight;
        int32_t width;
        int32_t height;
        SVector rotation;
    };

    struct TrailEdge
    {
        int16_t leftX;
        int16_t leftZ;
        int16_t rightX;
        int16_t rightZ;
    };

    struct Trail
    {
        TrailEdge edge;
        int16_t y;
        int16_t life;
    };

    struct BuffRings
    {
        Matrix* bone;
        int32_t age;
        int32_t target;
        int32_t scale;
        RGB8 color;
    };

    dtl::array<ParticleMotion, 20> motions;
    dtl::array<ItemBurst, 4> bursts;
    BuffDisk disk;
    dtl::array<TrailEdge, 8> trailOffsets;
    dtl::array<Trail, 8> trails;
    BuffRings rings;
    dtl::array<CombatSpark, 16> sparks;

    constexpr int32_t PARTICLE_LIFE = 25;
    constexpr int32_t TRAIL_LIFE    = 8;
    constexpr int32_t DISK_END      = 67;
    constexpr int32_t SPARK_START   = 57;
    constexpr int32_t SPARK_END     = 65;

    void removeBurst(int32_t index)
    {
        bursts[index].age = -1;
        removeObject(ObjectID::BTL_ITEM_PARTICLES, index);
    }

    void tickItemParticles(int32_t index)
    {
        // Drawing stops after PARTICLE_LIFE, but the slot stays occupied through age 40.
        if (++bursts[index].age > 40) removeBurst(index);
    }

    void renderItemParticles(int32_t index)
    {
        const auto& burst = bursts[index];
        const auto age    = burst.age;
        if (age > PARTICLE_LIFE) return;

        constexpr auto BRIGHTNESS = 255 * 16;
        const auto intensity      = static_cast<uint8_t>((BRIGHTNESS - age * (BRIGHTNESS / PARTICLE_LIFE)) >> 4);
        const RGB8 color{intensity, intensity, intensity};

        // Velocity changes before each step, so acceleration contributes 1 + ... + age times.
        const auto steps = age * (age + 1) / 2;
        for (const auto& motion : motions) {
            auto pos = burst.origin;
            pos.x += (age * motion.velocity.x - steps * motion.dragX) >> 4;
            pos.y += (age * motion.velocity.y + steps * 54) >> 4;
            pos.z += (age * motion.velocity.z - steps * motion.dragZ) >> 4;
            renderFXParticle(&pos, 20, &color);
        }
    }

    [[gnu::optimize("Os")]]
    int32_t getBuffScale(int32_t target, int32_t age, int32_t shrinkStart, int32_t endPercent)
    {
        if (age < 15) return lerp(target / 3, target, 0, 15, age);
        if (age < shrinkStart) return target;
        return lerp(target, target * endPercent / 100, shrinkStart, shrinkStart + 12, age);
    }

    void removeBuffDisk()
    {
        disk.owner = nullptr;
        disk.bone  = nullptr;
        removeObject(ObjectID::BTL_BUFF_DISK, 0);
        removeObject(ObjectID::BTL_BUFF_TRAILS, 0);
    }

    void tickBuffDisk(int32_t)
    {
        if (disk.age >= DISK_END) {
            removeBuffDisk();
            return;
        }
        disk.width  = getBuffScale(disk.targetWidth, disk.age, 55, 10);
        disk.height = getBuffScale(disk.targetHeight, disk.age, 55, 10);
        disk.rotation.y += 50;
        ++disk.age;
    }

    Vector getBonePosition(const Matrix& bone)
    {
        return {bone.t[0], bone.t[1], bone.t[2]};
    }

    void renderBuffDisk(int32_t)
    {
        GsCOORDINATE2 coord;
        auto position = getBonePosition(*disk.bone);
        Vector scale{disk.width, disk.height, disk.width};
        renderTMDModel(BUFF_MODEL, 5, &coord, nullptr, &position, &disk.rotation, &scale);
    }

    [[gnu::optimize("Os")]]
    void tickBuffTrails(int32_t)
    {
        // The registry can tick the trails before the disk's first update.
        // Count trail ticks separately so emission always starts at offset 0.
        if (disk.trailAge < DISK_END - TRAIL_LIFE) {
            const auto index   = disk.trailAge % trails.size();
            const auto& offset = trailOffsets[index];
            const auto& pos    = disk.bone->t;
            const auto radius  = getDigimonData(disk.owner->type)->radius;
            auto& trail        = trails[index];
            trail.edge.leftX   = pos[0] + radius * offset.leftX / 200;
            trail.edge.leftZ   = pos[2] + radius * offset.leftZ / 200;
            trail.edge.rightX  = pos[0] + radius * offset.rightX / 200;
            trail.edge.rightZ  = pos[2] + radius * offset.rightZ / 200;
            trail.y            = pos[1];
            trail.life         = TRAIL_LIFE;
        }
        ++disk.trailAge;
        for (auto& trail : trails)
            --trail.life;
    }

    [[gnu::optimize("Os")]]
    void renderBuffTrails(int32_t)
    {
        for (const auto& trail : trails) {
            if (trail.life <= 0) continue;
            auto* prim = static_cast<POLY_FT4*>(libgs_GsGetWorkBase());
            libgpu_SetPolyFT4(prim);
            libgpu_SetSemiTrans(prim, 1);
            prim->r0    = trail.life * 200 / TRAIL_LIFE;
            prim->g0    = trail.life * 255 / TRAIL_LIFE;
            prim->b0    = trail.life * 180 / TRAIL_LIFE;
            prim->tpage = getTPage(0, 1, 768, 256);
            prim->clut  = getClut(192, 489);
            prim->u0 = prim->u1 = 95;
            prim->u2 = prim->u3 = 48;
            prim->v0 = prim->v2 = 160;
            prim->v1 = prim->v3 = 167;

            const auto age    = TRAIL_LIFE - trail.life;
            const auto top    = static_cast<int16_t>(trail.y - 100 * age);
            const auto bottom = static_cast<int16_t>(trail.y - 37 * age);
            SVector topLeft{trail.edge.leftX, top, trail.edge.leftZ};
            SVector topRight{trail.edge.rightX, top, trail.edge.rightZ};
            SVector bottomLeft{trail.edge.leftX, bottom, trail.edge.leftZ};
            SVector bottomRight{trail.edge.rightX, bottom, trail.edge.rightZ};
            addScreenPolyFT4(prim, &topLeft, &topRight, &bottomLeft, &bottomRight);
        }
    }

    void removeBuffRings()
    {
        rings.bone = nullptr;
        removeObject(ObjectID::BTL_BUFF_RINGS, 0);
    }

    [[gnu::optimize("Os")]]
    void tickBuffRings(int32_t)
    {
        if (rings.age >= SPARK_END) {
            removeBuffRings();
            return;
        }
        if (rings.age < SPARK_START) rings.scale = getBuffScale(rings.target, rings.age, 45, 70);
        ++rings.age;
    }

    void renderBuffRings(int32_t)
    {
        if (rings.age >= SPARK_START) {
            auto center      = EFEHelpers::toShortVector(rings.bone->t.data());
            const auto scale = lerp(0, rings.target, SPARK_START, SPARK_END, rings.age);
            const auto fade  = rings.target - scale;
            RGB8 color{};
            color.red   = rings.color.red * fade / rings.target;
            color.green = rings.color.green * fade / rings.target;
            color.blue  = rings.color.blue * fade / rings.target;
            renderCombatSparks(sparks, center, scale, color);
            return;
        }

        static constexpr dtl::array<uint8_t, 5> MODELS{3, 0, 1, 2, 4};
        dtl::array<GsCOORDINATE2, MODELS.size()> coords;
        GsCOORDINATE2* parent = nullptr;
        auto position         = getBonePosition(*rings.bone);
        for (int32_t i = 0; i < MODELS.size(); ++i) {
            SVector rotation{};
            rotation.x      = 600 + rings.age * (20 * i - 8);
            rotation.z      = 600 + rings.age * (40 - 20 * i);
            const auto size = rings.scale * (10 + i) / 10;
            Vector scale{size, size, size};
            renderTMDModel(BUFF_MODEL, MODELS[i], &coords[i], parent, &position, &rotation, &scale);
            parent   = &coords[i];
            position = {};
        }
    }
} // namespace

extern "C"
{
    [[gnu::optimize("Os")]]
    void BTL_initializeBattleItemParticles()
    {
        for (auto& burst : bursts)
            burst.age = -1;

        for (auto& motion : motions) {
            SVector rotation{};
            rotation.x = random2(1000) - 500;
            rotation.y = random2(4096);
            SVector initial{0, -560, 0};
            Matrix matrix;
            libgte_RotMatrixZYX(&rotation, &matrix);
            libgte_ApplyMatrixSV(&matrix, &initial, &motion.velocity);
            const auto drag = lerp(60, 30, 0, 550, abs(rotation.x));
            motion.dragX    = motion.velocity.x / drag;
            motion.dragZ    = motion.velocity.z / drag;
        }
    }

    [[gnu::optimize("Os")]]
    int32_t BTL_addItemParticles(Entity* entity)
    {
        for (int32_t i = 0; i < bursts.size(); ++i) {
            auto& burst = bursts[i];
            if (burst.age >= 0) continue;
            burst.age    = 0;
            burst.origin = EFEHelpers::toShortVector(entity->posData->posMatrix.work.t.data());
            burst.origin.y -= getDigimonData(entity->type)->height;
            addObject(ObjectID::BTL_ITEM_PARTICLES, i, tickItemParticles, renderItemParticles);
            return i;
        }
        return -1;
    }

    void BTL_removeAllItemParticles()
    {
        for (int32_t i = 0; i < bursts.size(); ++i)
            removeBurst(i);
    }

    [[gnu::optimize("Os")]]
    void BTL_initializeBuffDisk()
    {
        disk.owner = nullptr;
        dtl::array<int16_t, trailOffsets.size()> sectors{0, 1, 2, 3, 4, 5, 6, 7};
        int32_t remaining = sectors.size();
        for (auto& offset : trailOffsets) {
            // Keep the remaining sectors in order, including the last random choice.
            const auto index  = random2(remaining);
            const auto sector = sectors[index];
            --remaining;
            for (auto i = index; i < remaining; ++i)
                sectors[i] = sectors[i + 1];

            SVector edge{};
            edge.x = 30;
            edge.z = (80 + random2(20)) * 2;
            SVector rotation{};
            rotation.y = sector * 512 + random2(512);
            Matrix matrix;
            SVector point;
            libgte_RotMatrixZYX(&rotation, &matrix);
            libgte_ApplyMatrixSV(&matrix, &edge, &point);
            offset.leftX = point.x;
            offset.leftZ = point.z;
            edge.x       = -edge.x;
            libgte_ApplyMatrixSV(&matrix, &edge, &point);
            offset.rightX = point.x;
            offset.rightZ = point.z;
        }
    }

    [[gnu::optimize("Os")]]
    int32_t BTL_addBuffDiskEffect(Entity* entity)
    {
        if (disk.owner) return -1;
        const auto& data  = *getDigimonData(entity->type);
        disk.owner        = entity;
        disk.bone         = &entity->posData->posMatrix.work;
        disk.age          = 0;
        disk.trailAge     = 0;
        disk.targetWidth  = data.radius * 3000 / 200;
        disk.targetHeight = data.height * 2850 / 200;
        // Reset both dimensions because a reused registry slot can draw before its first tick.
        disk.width    = 0;
        disk.height   = 0;
        disk.rotation = {};
        for (auto& trail : trails)
            trail.life = 0;

        addObject(ObjectID::BTL_BUFF_DISK, 0, tickBuffDisk, renderBuffDisk);
        addObject(ObjectID::BTL_BUFF_TRAILS, 0, tickBuffTrails, renderBuffTrails);
        return 0;
    }

    void BTL_removeAllBuffDiskEffects()
    {
        removeBuffDisk();
    }

    void BTL_initializeBuffRings()
    {
        rings.bone = nullptr;
        for (auto& spark : sparks) {
            SVector offset{};
            offset.x = random2(50) + 50;
            offset.z = random2(400) + 800;
            SVector rotation{};
            rotation.x = rand();
            rotation.y = rand();
            rotation.z = rand();

            Matrix matrix;
            libgte_RotMatrixZYX(&rotation, &matrix);
            libgte_ApplyMatrixSV(&matrix, &offset, &spark.left);
            offset.x = -offset.x;
            libgte_ApplyMatrixSV(&matrix, &offset, &spark.right);
        }
    }

    int32_t BTL_addBuffRingsEffect(int32_t kind, Entity* entity)
    {
        if (rings.bone) return -1;
        // Poison, stun, confusion, flat.
        static constexpr dtl::array<RGB8, 4> COLORS{{{180, 20, 255}, {100, 20, 255}, {235, 150, 220}, {180, 180, 180}}};
        rings.bone = &entity->posData[1].posMatrix.work;
        rings.age = rings.scale = 0;
        rings.target            = 4096 + (getDigimonData(entity->type)->radius - 200) * 2;
        rings.color             = COLORS[kind];
        addObject(ObjectID::BTL_BUFF_RINGS, 0, tickBuffRings, renderBuffRings);
        return 0;
    }

    void BTL_removeAllBuffRingsEffects()
    {
        removeBuffRings();
    }
}
