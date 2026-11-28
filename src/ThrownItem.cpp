
#include "GameObjects.hpp"
#include "Inventory.hpp"
#include "ItemSprite.hpp"
#include "Map.hpp"
#include "Model.hpp"
#include "Tamer.hpp"
#include "extern/BTL.hpp"
#include "extern/dw1.hpp"

namespace
{
    void removeThrownItem()
    {
        if (THROWN_ITEM.type == ItemType::NONE) return;

        removeObject(ObjectID::THROWN_ITEM, 0);
        THROWN_ITEM.type = ItemType::NONE;
    }

    void tickThrownItem(int32_t instance)
    {
        constexpr dtl::array<int16_t, 24> ITEM_THROW_HEIGHT = {
            -240, -345, -440, -525, -600, -665, -720, -765, -800, -825, -840, -845,
            -840, -825, -800, -765, -720, -665, -600, -525, -440, -345, -240, -125,
        };

        if (TAMER_ENTITY.animId == 6 && TAMER_ENTITY.animFrame < 7) {
            THROWN_ITEM.spriteLocation.x = TAMER_ENTITY.posData[9].posMatrix.work.t[0];
            THROWN_ITEM.spriteLocation.y = TAMER_ENTITY.posData[9].posMatrix.work.t[1];
            THROWN_ITEM.spriteLocation.z = TAMER_ENTITY.posData[9].posMatrix.work.t[2];
        }
        else {
            THROWN_ITEM.spriteLocation.y = ITEM_THROW_HEIGHT[THROWN_ITEM.time];
            if (THROWN_ITEM.time != 0) {
                THROWN_ITEM.spriteLocation.x +=
                    ((PARTNER_ENTITY.posData[0].location.x - THROWN_ITEM.spriteLocation.x) / (25 - THROWN_ITEM.time));
                THROWN_ITEM.spriteLocation.z +=
                    ((PARTNER_ENTITY.posData[0].location.z - THROWN_ITEM.spriteLocation.z) / (25 - THROWN_ITEM.time));
            }

            THROWN_ITEM.time++;
            if (THROWN_ITEM.time > 23) {
                if (ITEM_FUNCTIONS[static_cast<int32_t>(THROWN_ITEM.type)])
                    ITEM_FUNCTIONS[static_cast<int32_t>(THROWN_ITEM.type)](THROWN_ITEM.type);

                BTL_addItemParticles(&PARTNER_ENTITY);
                removeThrownItem();
            }
        }
    }

    void renderThrownItem(int32_t instance)
    {
        renderItemSprite(THROWN_ITEM.type, THROWN_ITEM.spriteLocation);
    }

} // namespace

void addThrownItem(ItemType type)
{
    if (THROWN_ITEM.type != ItemType::NONE) return;

    THROWN_ITEM.time             = 0;
    THROWN_ITEM.type             = type;
    THROWN_ITEM.spriteLocation.x = TAMER_ENTITY.posData[9].posMatrix.work.t[0];
    THROWN_ITEM.spriteLocation.y = TAMER_ENTITY.posData[9].posMatrix.work.t[1];
    THROWN_ITEM.spriteLocation.z = TAMER_ENTITY.posData[9].posMatrix.work.t[2];
    addObject(ObjectID::THROWN_ITEM, 0, tickThrownItem, renderThrownItem);
}

// TODO use in BTL overlay functions that access THROWN_ITEM.type, which allows internalizing THROWN_ITEM
bool hasThrownItem()
{
    return THROWN_ITEM.type != ItemType::NONE;
}
