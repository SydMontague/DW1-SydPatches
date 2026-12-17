#include "../Entity.hpp"
#include "../Model.hpp"
#include "../constants.hpp"
#include "../extern/VS.hpp"

// Share the move-start epilogue to fit the VS overlay.
extern "C" [[gnu::optimize("Os", "no-optimize-sibling-calls")]]
void VS__tickDigimonAttackSelf(DigimonEntity* self, DigimonEntity* other, FighterData* fighter)
{
    if (NO_AI_FLAG != 0) {
        if (FINISHING_ENTITY != self) return;
        if (VS__FINISHER_TIMER > 0) {
            VS__FINISHER_TIMER--;
            entityLookAtLocation(self, &other->posData->location);
            return;
        }
    }

    const auto playerId  = self == ENTITY_TABLE.partner ? 0 : 1;
    const bool flattened = fighter->flags.isFlattened;

    // Resolve the queued move again when the charge ends.
    // Flat attacks queue animation 0, which neither the move lookup nor VS__canUseAOE can resolve.
    constexpr int FLAT_ATTACK = 121;
    const auto move           = flattened ? FLAT_ATTACK : entityGetTechFromAnim(self, fighter->queuedAnim);
    if (!flattened) {
        if (NO_AI_FLAG == 0 && move >= 58 && move <= 112) {
            NO_AI_FLAG       = 1;
            FINISHING_ENTITY = self;
            VS__addFinisherBar(playerId);
            entityLookAtLocation(self, &other->posData->location);
            startAnimation(self, fighter->queuedAnim);
            self->animFlag &= 0xfe;
            VS__ACTIVE_FINISHER_AURA_ID = VS__addFinisherAura(self, FINISHER_CHARGE_TIME);
            VS__FINISHER_TIMER          = FINISHER_CHARGE_TIME;
            return;
        }

        if (VS__canUseAOE(self, fighter) != 0) return;
    }

    if (other != nullptr) {
        if (other->animId == 40 || other->animId == 41) return;
        if (other != self) entityLookAtLocation(self, &other->posData->location);
    }

    if ((getMove(move)->unk3 & 2) != 0) VS__AOE_TIMER[playerId] = 110;
    startAnimation(self, fighter->queuedAnim);
    fighter->flags.isAttacking = true;
    if (flattened)
        fighter->flatAttackTimer = 30;
    else
        VS__castAttackEffect(self, other, fighter);
}
