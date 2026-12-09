#include "settings.h"
#ifdef EXPAND_MOVES

#include "server_flow.h"

// BEAK BLAST
extern "C" void HandlerBeakBlast(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work) {
    if (pokemonSlot == BattleEventVar_GetValue(VAR_MON_ID)) {
        BattleMon* currentMon = Handler_GetBattleMon(serverFlow, pokemonSlot);
        if (!BattleMon_IsHiding(currentMon)) {
            HandlerParam_AddAnimation* addAnimation = (HandlerParam_AddAnimation*)BattleHandler_PushWork(serverFlow, EFFECT_ADD_ANIMATION, pokemonSlot);
            // TODO: Add Beak Blast charging animation, currently using the Focus Punch one
            addAnimation->animIdx = 626;
            addAnimation->posFrom = Handler_PokeIDToPokePos(serverFlow, pokemonSlot);
            addAnimation->posTo = 6;
            addAnimation->msgWinVanish = 1;
            BattleHandler_PopWork(serverFlow, addAnimation);
        }
        HandlerParam_Message* message = (HandlerParam_Message*)BattleHandler_PushWork(serverFlow, EFFECT_MESSAGE, pokemonSlot);
        BattleHandlerString_Init(&message->str, 2u, BATTLE_BEAK_BLAST_MSGID);
        BattleHandlerString_AddArg(&message->str, pokemonSlot);
        BattleHandler_PopWork(serverFlow, message);
        // TODO: Add burning pos effect
    }
}
BattleEventHandlerTableEntry BeakBlastHandlers[]{
    {EVENT_BEFORE_ATTACKS, HandlerBeakBlast},
};
extern "C" BattleEventHandlerTableEntry* EventAddBeakBlast(u32* handlerAmount) {
    *handlerAmount = ARRAY_COUNT(BeakBlastHandlers);
    return BeakBlastHandlers;
}

#endif // EXPAND_MOVES
