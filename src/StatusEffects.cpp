#include "Effects.hpp"
#include "GameObjects.hpp"
#include "Math.hpp"
#include "extern/dtl/optional.hpp"
#include "extern/libgs.hpp"

namespace
{
    constexpr int32_t BUBBLE_LIFETIME = 40;

    struct PoisonEmitter
    {
        Entity* owner;
        int32_t phase;
    };

    struct PoisonBubble
    {
        Entity* owner;
        uint16_t age;
        int8_t offsetX;
        int8_t offsetZ;
    };

    struct ConfusionEffect
    {
        Entity* owner;
        int16_t orbit;
        int16_t spin;
        dtl::array<int16_t, 3> rotations;
    };

    dtl::array<PoisonEmitter, 4> emitters;
    dtl::array<PoisonBubble, 12> bubbles;
    dtl::array<ConfusionEffect, 4> confusionEffects;
    TMDModel* confusionModel;
    Vector confusionScale{4096, 4096, 4096};

    GsSPRITE bubbleSprite{
        .attribute = 0x50000000,
        .width     = 16,
        .height    = 16,
        .tpage     = 0x5F,
        .v         = 176,
        .clutX     = 272,
        .clutY     = 487,
        .r         = 128,
        .g         = 128,
        .b         = 128,
        .mx        = 8,
        .my        = 8,
    };

    // Inline into the size-optimized callers to keep a single scan loop per allocation.
    [[gnu::always_inline]]
    inline dtl::optional<int32_t> findFreeSlot(const auto& pool)
    {
        for (int32_t i = 0; i < pool.size(); ++i)
            if (!pool[i].owner) return i;
        return dtl::nullopt;
    }

    void tickPoisonBubble(int32_t index)
    {
        auto& bubble = bubbles[index];
        if (++bubble.age < BUBBLE_LIFETIME) return;

        bubble.owner = nullptr;
        removeObject(ObjectID::POISON_BUBBLE, index);
    }

    [[gnu::optimize("Os")]]
    void renderPoisonBubble(int32_t index)
    {
        const auto& bubble = bubbles[index];
        SVector position;
        translateConditionFXToEntity(bubble.owner, &position);
        position.x += bubble.offsetX;
        position.y -= lerp(50, 200, 0, BUBBLE_LIFETIME, bubble.age);
        position.z += bubble.offsetZ;

        auto screen = getMapPosition(position);
        if (screen.depth <= 512 || screen.depth >= 65536) return;

        const auto wobble = sin(lerp(0, 0x500, 0, BUBBLE_LIFETIME, bubble.age)) * 20 / 4096;
        screen.screenX += wobble * static_cast<int32_t>(VIEWPORT_DISTANCE) / screen.depth;
        bubbleSprite.u = 32 + (bubble.age / 2 % 6) * 16;
        renderSprite(&bubbleSprite, screen.screenX, screen.screenY, screen.depth, 0x4EA4, 0x4EA4);
    }

    [[gnu::optimize("Os")]]
    void tickPoisonEffect(int32_t index)
    {
        auto& emitter = emitters[index];
        if (++emitter.phase == 30) emitter.phase = 0;
        if (emitter.phase != 1) return;

        const auto slot = findFreeSlot(bubbles);
        if (!slot.has_value()) return;

        auto& bubble   = bubbles[*slot];
        bubble.owner   = emitter.owner;
        bubble.age     = 0;
        bubble.offsetX = random2(100) - 50;
        bubble.offsetZ = random2(100) - 50;
        addObject(ObjectID::POISON_BUBBLE, *slot, tickPoisonBubble, renderPoisonBubble);
    }

    void tickConfusionEffect(int32_t index)
    {
        auto& effect = confusionEffects[index];
        effect.orbit += 7;
        effect.spin += 0x5B;
    }

    void renderConfusionEffect(int32_t index)
    {
        const auto& effect = confusionEffects[index];
        SVector anchor;
        translateConditionFXToEntity(effect.owner, &anchor);

        for (int32_t i = 0; i < effect.rotations.size(); ++i) {
            // The orbit uses 512 units per turn, while model rotations use 4096.
            const auto angle = effect.orbit + i * 0xAA;
            Vector position{
                .x = anchor.x + sin(angle) * 120 / 4096,
                .y = anchor.y - 120,
                .z = anchor.z + cos(angle) * 120 / 4096,
            };
            SVector rotation{
                .y = static_cast<int16_t>(effect.rotations[i] + effect.spin - 0x400 + i * 0x555),
                .z = 0xE3,
            };
            GsCOORDINATE2 coord;
            renderTMDModel(confusionModel, 0, &coord, nullptr, &position, &rotation, &confusionScale);
        }
    }
} // namespace

extern "C"
{
    [[gnu::optimize("Os")]]
    void STATUS_ENTRY(initializePoisonBubble)()
    {
        for (auto& emitter : emitters)
            emitter.owner = nullptr;
        for (auto& bubble : bubbles)
            bubble.owner = nullptr;
    }

    [[gnu::optimize("Os")]]
    int32_t STATUS_ENTRY(addPoisonEffect)(Entity* owner)
    {
        const auto slot = findFreeSlot(emitters);
        if (!slot.has_value()) return -1;

        emitters[*slot] = {.owner = owner, .phase = 0};
        addObject(ObjectID::POISON_EFFECT, *slot, tickPoisonEffect, nullptr);
        return *slot;
    }

    void STATUS_ENTRY(removePoisonEffect)(int32_t index, Entity* owner)
    {
        if (index < 0 || index >= emitters.size() || emitters[index].owner != owner) return;

        // Already emitted bubbles follow the fighter until they expire.
        emitters[index].owner = nullptr;
        removeObject(ObjectID::POISON_EFFECT, index);
    }

    void STATUS_ENTRY(removeAllPoisonEffects)()
    {
        for (int32_t i = 0; i < emitters.size(); ++i)
            removeObject(ObjectID::POISON_EFFECT, i);
        for (int32_t i = 0; i < bubbles.size(); ++i)
            removeObject(ObjectID::POISON_BUBBLE, i);
    }

    void STATUS_ENTRY(initializeConfusionEffect)(TMDModel* model)
    {
        confusionModel = model;
        libgs_GsMapModelingData(&model->flags);
        for (auto& effect : confusionEffects)
            effect.owner = nullptr;
    }

    [[gnu::optimize("Os")]]
    int32_t STATUS_ENTRY(addConfusionEffect)(Entity* owner)
    {
        const auto slot = findFreeSlot(confusionEffects);
        if (!slot.has_value()) return -1;

        auto& effect = confusionEffects[*slot];
        effect.owner = owner;
        effect.orbit = 0;
        effect.spin  = 0;
        for (auto& rotation : effect.rotations)
            rotation = rand();
        addObject(ObjectID::CONFUSION_EFFECT, *slot, tickConfusionEffect, renderConfusionEffect);
        return *slot;
    }

    void STATUS_ENTRY(removeConfusionEffect)(int32_t index, Entity* owner)
    {
        if (index < 0 || index >= confusionEffects.size() || confusionEffects[index].owner != owner) return;

        confusionEffects[index].owner = nullptr;
        removeObject(ObjectID::CONFUSION_EFFECT, index);
    }
}
