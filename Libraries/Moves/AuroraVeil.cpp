#include "settings.h"
#ifdef EXPAND_MOVES

#include "Patches/BattleUpgrade/BattleEngine.h"

#include "server_flow.h"
#include "server_events.h"

// AURORA VEIL
extern "C" void HandlerAuroraVeilCheck(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work) {
    if (pokemonSlot == BattleEventVar_GetValue(VAR_MON_ID)) {
        if (ServerEvent_GetWeather(serverFlow) != WEATHER_HAIL) {
            BattleEventVar_RewriteValue(VAR_FAIL_CAUSE, MOVEFAIL_OTHER);
        }
    }
}
extern "C" void HandlerAuroraVeil(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work) {
    ConditionData condData = Condition_MakeTurn(5);
    u8 side = GetSideFromMonID(pokemonSlot);
    CommonCreateSideEffect(item, serverFlow, pokemonSlot, work, side, SIDEEFF_AURORA_VEIL, 
        condData, BATTLE_AURORA_VEIL_USE_MSGID + side);
}
BattleEventHandlerTableEntry AuroraVeilHandlers[]{
    {EVENT_MOVE_EXECUTE_CHECK2, HandlerAuroraVeilCheck},
    {EVENT_UNCATEGORIZED_MOVE_NO_TARGET, HandlerAuroraVeil}, 
};
extern "C" BattleEventHandlerTableEntry* EventAddAuroraVeil(u32* handlerAmount) {
    *handlerAmount = ARRAY_COUNT(AuroraVeilHandlers);
    return AuroraVeilHandlers;
}

#endif // EXPAND_MOVES
