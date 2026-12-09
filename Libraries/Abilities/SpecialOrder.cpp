#include "settings.h"
#if EXPAND_ABILITIES

#include "Patches/BattleUpgrade/BattleEngine.h"

#include "server_flow.h"

// SPECIAL ORDER
extern "C" void HandlerSpecialOrder(BattleEventItem * item, ServerFlow * serverFlow, u32 pokemonSlot, u32 * work) {
    if (pokemonSlot == BattleEventVar_GetValue(VAR_MON_ID)) {
        HandlerParam_ChangeStatStage* statChange;
        statChange = (HandlerParam_ChangeStatStage*)BattleHandler_PushWork(serverFlow, EFFECT_CHANGE_STAT_STAGE, pokemonSlot);
        statChange->header.flags |= HANDLER_ABILITY_POPUP_FLAG;
        statChange->pokeCount = 1;
        statChange->pokeID[0] = pokemonSlot;
        statChange->stat = STATSTAGE_SPECIAL_ATTACK;
        statChange->volume = 1;
        BattleHandler_PopWork(serverFlow, statChange);
    }
}
BattleEventHandlerTableEntry SpecialOrderHandlers[]{
    {EVENT_SWITCH_IN, HandlerSpecialOrder},
    {EVENT_AFTER_ABILITY_CHANGE, HandlerSpecialOrder},
};
extern "C" BattleEventHandlerTableEntry * EventAddSpecialOrder(u32 * handlerAmount) {
    *handlerAmount = ARRAY_COUNT(SpecialOrderHandlers);
    return SpecialOrderHandlers;
}
#endif // EXPAND_ABILITIES
