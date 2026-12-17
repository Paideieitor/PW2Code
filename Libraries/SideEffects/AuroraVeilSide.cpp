#include "settings.h"
#if EXPAND_FIELD_EFFECTS

#include "server_flow.h"

// AURORA VEIL SIDE
extern "C" void HandlerSideAuroraVeil(BattleEventItem* item, ServerFlow* serverFlow, u32 side, u32* work) {
    CommonScreenEffect(serverFlow, side, CATEGORY_PHYSICAL);
    CommonScreenEffect(serverFlow, side, CATEGORY_SPECIAL);
}
BattleEventHandlerTableEntry SideAuroraVeilHandlers[]{
    {EVENT_MOVE_DAMAGE_PROCESSING_2, HandlerSideAuroraVeil},
};
extern "C" BattleEventHandlerTableEntry* EventAddSideAuroraVeil(u32* handlerAmount) {
    *handlerAmount = ARRAY_COUNT(SideAuroraVeilHandlers);
    return SideAuroraVeilHandlers;
}
#endif // EXPAND_FIELD_EFFECTS
