#include "settings.h"
#ifdef EXPAND_MOVES

#include "Patches/BattleUpgrade/BattleEngine.h"
#include "Patches/BattleUpgrade/include/FieldEffectExpansion.h"

#include "server_flow.h"

b32 HandlerBrickBreakSkipCheckUpdated(BattleEventItem* item, ServerFlow* serverFlow, u32 factorType, u32 eventType, u16 subID, u16 battleSlot) {
    return factorType == 2 && (subID <= SIDEEFF_LIGHT_SCREEN || subID == SIDEEFF_AURORA_VEIL);
}

// BRICK BREAK
extern "C" void HandlerBrickBreakStartUpdated(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work) {
    if (pokemonSlot == BattleEventVar_GetValue(VAR_ATTACKING_MON)) {
        BattleEventItem_AttachSkipCheckHandler(item, HandlerBrickBreakSkipCheckUpdated);
    }
}
extern "C" void HandlerBrickBreakEndUpdated(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work) {
    if (pokemonSlot == BattleEventVar_GetValue(VAR_ATTACKING_MON)) {
        BattleEventItem_DetachSkipCheckHandler(item);
    }
}
extern "C" void HandlerBrickBreakCheckUpdated(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work) {
    if (pokemonSlot == BattleEventVar_GetValue(VAR_ATTACKING_MON)) {
        u32 defendingSlot = BattleEventVar_GetValue(VAR_DEFENDING_MON);
        u32 defendingSide = GetSideFromMonID(defendingSlot);

        if (BattleSideStatus_IsEffectActive(defendingSide, SIDEEFF_REFLECT) ||
            BattleSideStatus_IsEffectActive(defendingSide, SIDEEFF_LIGHT_SCREEN) ||
            BattleSideStatus_IsEffectActive(defendingSide, SIDEEFF_AURORA_VEIL)) {

            HandlerParam_RemoveSideEffect* removeSideEffect;
            removeSideEffect = (HandlerParam_RemoveSideEffect*)BattleHandler_PushWork(serverFlow, EFFECT_REMOVE_SIDE_EFFECT, pokemonSlot);
            removeSideEffect->side = defendingSide;
            REMOVE_SIDE_EFFECT_SETUP(removeSideEffect->flags);
            SET_REMOVE_SIDE_EFFEC_FLAG(SIDEEFF_REFLECT, removeSideEffect->flags);
            SET_REMOVE_SIDE_EFFEC_FLAG(SIDEEFF_LIGHT_SCREEN, removeSideEffect->flags);
            SET_REMOVE_SIDE_EFFEC_FLAG(SIDEEFF_AURORA_VEIL, removeSideEffect->flags);
            BattleHandler_PopWork(serverFlow, removeSideEffect);

            HandlerParam_SetAnimationID* setAnimation = (HandlerParam_SetAnimationID*)BattleHandler_PushWork(serverFlow, EFFECT_SET_ANIMATION_ID, pokemonSlot);
            setAnimation->animIdx = 1;
            BattleHandler_PopWork(serverFlow, setAnimation);
        }
    }
}
extern "C" void HandlerBypassSubstitute(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work);
BattleEventHandlerTableEntry BrickBreakHandlers[]{
    {EVENT_MOVE_DAMAGE_PROCESSING_1, HandlerBrickBreakStartUpdated},
    {EVENT_MOVE_DAMAGE_PROCESSING_END, HandlerBrickBreakEndUpdated},
    {EVENT_DETERMINE_MOVE_DAMAGE, HandlerBrickBreakCheckUpdated},
};
extern "C" BattleEventHandlerTableEntry* EventAddBrickBreakUpdated(u32* handlerAmount) {
    *handlerAmount = ARRAY_COUNT(BrickBreakHandlers);
    return BrickBreakHandlers;
}

#endif // EXPAND_MOVEs
