#include "settings.h"
#ifdef EXPAND_MOVES

#include "Patches/BattleUpgrade/include/Contact.h"
#include "Patches/BattleUpgrade/include/BattleField.h"

#include "server_flow.h"

// POS BEAK BLAST
extern "C" void HandlerPosBeakBlast(BattleEventItem* item, ServerFlow* serverFlow, u32 targetPos, u32* work) {
    u32 pokemonSlot = Handler_PokePosToPokeID(serverFlow, targetPos);
    ConditionData condition = MakeBasicStatus(CONDITION_BURN);
    u8 chanceAndFlags = 0x80 | 0x65;
    CommonContactStatusAbility(serverFlow, pokemonSlot, CONDITION_BURN, condition, chanceAndFlags);
}
extern "C" void HandlerPosBeakBlastAttack(BattleEventItem* item, ServerFlow* serverFlow, u32 targetPos, u32* work) {
    u32 pokemonSlot = Handler_PokePosToPokeID(serverFlow, targetPos);
    if (pokemonSlot == BattleEventVar_GetValue(VAR_ATTACKING_MON)) {
        BattleField_ResetFullTurnMoveFlag(pokemonSlot);
        BattleEventItem_Remove(item);
    }
}
extern "C" void HandlerPosBeakBlastTurnCheck(BattleEventItem* item, ServerFlow* serverFlow, u32 targetPos, u32* work) {
    u32 pokemonSlot = Handler_PokePosToPokeID(serverFlow, targetPos);
    if (BattleEventVar_GetValue(VAR_MON_ID) == BATTLE_MAX_SLOTS) {
        BattleField_ResetFullTurnMoveFlag(pokemonSlot);
        BattleEventItem_Remove(item);
    }
}
BattleEventHandlerTableEntry PosBeakBlastHandlers[]{
    {EVENT_MOVE_DAMAGE_REACTION_1, HandlerPosBeakBlast},
    {EVENT_MOVE_SEQUENCE_START, HandlerPosBeakBlastAttack},
    {EVENT_TURN_CHECK_DONE, HandlerPosBeakBlastTurnCheck},
};
extern "C" BattleEventHandlerTableEntry* EventAddPosBeakBlast(u32* handlerAmount) {
    *handlerAmount = ARRAY_COUNT(PosBeakBlastHandlers);
    return PosBeakBlastHandlers;
}

// BEAK BLAST
extern "C" void HandlerBeakBlast(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work) {
    if (pokemonSlot == BattleEventVar_GetValue(VAR_MON_ID)) {
        BattleMon* currentMon = Handler_GetBattleMon(serverFlow, pokemonSlot);

        BattleField_SetFullTurnMoveFlag(pokemonSlot);

        if (!BattleMon_IsHiding(currentMon)) {
            HandlerParam_AddAnimation* addAnimation = (HandlerParam_AddAnimation*)BattleHandler_PushWork(serverFlow, EFFECT_ADD_ANIMATION, pokemonSlot);
            // TODO: Add Beak Blast charging animation, currently using the Focus Punch one
            addAnimation->animIdx = 626;
            addAnimation->posFrom = Handler_PokeIDToPokePos(serverFlow, pokemonSlot);
            addAnimation->posTo = 6;
            addAnimation->msgWinVanish = 1;
            BattleHandler_PopWork(serverFlow, addAnimation);
        }

        HandlerParam_AddPosEffect* addEffectPos;
        addEffectPos = (HandlerParam_AddPosEffect*)BattleHandler_PushWork(serverFlow, EFFECT_ADD_POS_EFFECT, pokemonSlot);
        addEffectPos->posEffect = POSEFF_BEAK_BLAST;
        addEffectPos->targetPos = Handler_PokeIDToPokePos(serverFlow, pokemonSlot);
        BattleHandler_PopWork(serverFlow, addEffectPos);

        HandlerParam_Message* message = (HandlerParam_Message*)BattleHandler_PushWork(serverFlow, EFFECT_MESSAGE, pokemonSlot);
        BattleHandler_StrSetup(&message->str, 2u, BATTLE_BEAK_BLAST_MSGID);
        BattleHandler_AddArg(&message->str, pokemonSlot);
        BattleHandler_PopWork(serverFlow, message);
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
