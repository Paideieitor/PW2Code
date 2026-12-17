#include "settings.h"
#ifdef EXPAND_MOVES

#include "Patches/BattleUpgrade/include/Contact.h"
#include "Patches/BattleUpgrade/include/BattleField.h"

#include "server_flow.h"

// POS SHELL TRAP
extern "C" void HandlerPosShellTrap(BattleEventItem* item, ServerFlow* serverFlow, u32 targetPos, u32* work) {
    u32 pokemonSlot = Handler_PokePosToPokeID(serverFlow, targetPos);
    if (pokemonSlot == BattleEventVar_GetValue(VAR_DEFENDING_MON) &&
        !BattleEventVar_GetValue(VAR_SUBSTITUTE_FLAG) &&
        BattleEventVar_GetValue(VAR_MOVE_CATEGORY) == CATEGORY_PHYSICAL) {

        u32 attackingSlot = BattleEventVar_GetValue(VAR_ATTACKING_MON);
        if (!MainModule_IsAllyMonID(pokemonSlot, attackingSlot)) {

            HandlerParam_InterruptPoke* interrupt = (HandlerParam_InterruptPoke*)BattleHandler_PushWork(serverFlow, EFFECT_INTERRUPT_ACTION, pokemonSlot);
            interrupt->pokeID = pokemonSlot;
            BattleHandler_PopWork(serverFlow, interrupt);

            BattleField_ResetFullTurnMoveFlag(pokemonSlot);
            BattleEventItem_Remove(item);
        }
    }
}
extern "C" void HandlerPosShellTrapTurnCheck(BattleEventItem* item, ServerFlow* serverFlow, u32 targetPos, u32* work) {
    u32 pokemonSlot = Handler_PokePosToPokeID(serverFlow, targetPos);
    if (BattleEventVar_GetValue(VAR_MON_ID) == BATTLE_MAX_SLOTS) {
        BattleField_ResetFullTurnMoveFlag(pokemonSlot);
        BattleEventItem_Remove(item);
    }
}
BattleEventHandlerTableEntry PosShellTrapHandlers[]{
    {EVENT_MOVE_DAMAGE_REACTION_1, HandlerPosShellTrap},
    {EVENT_TURN_CHECK_DONE, HandlerPosShellTrapTurnCheck},
};
extern "C" BattleEventHandlerTableEntry* EventAddPosShellTrap(u32* handlerAmount) {
    *handlerAmount = ARRAY_COUNT(PosShellTrapHandlers);
    return PosShellTrapHandlers;
}

// SHELL TRAP
extern "C" void HandlerShellTrap(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work) {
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
        addEffectPos->posEffect = POSEFF_SHELL_TRAP;
        addEffectPos->targetPos = Handler_PokeIDToPokePos(serverFlow, pokemonSlot);
        BattleHandler_PopWork(serverFlow, addEffectPos);

        HandlerParam_Message* message = (HandlerParam_Message*)BattleHandler_PushWork(serverFlow, EFFECT_MESSAGE, pokemonSlot);
        BattleHandler_StrSetup(&message->str, 2u, BATTLE_SHELL_TRAP_MSGID);
        BattleHandler_AddArg(&message->str, pokemonSlot);
        BattleHandler_PopWork(serverFlow, message);
    }
}
extern "C" void HandlerShellTrapCheck(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work) {
    if (pokemonSlot == BattleEventVar_GetValue(VAR_MON_ID)) {
        if (BattleField_CheckFullTurnMoveFlag(pokemonSlot)) {
            BattleEventVar_RewriteValue(VAR_FAIL_CAUSE, MOVEFAIL_OTHER);
        }
    }
}
BattleEventHandlerTableEntry ShellTrapHandlers[]{
    {EVENT_BEFORE_ATTACKS, HandlerShellTrap},
    {EVENT_MOVE_EXECUTE_CHECK2, HandlerShellTrapCheck},
};
extern "C" BattleEventHandlerTableEntry* EventAddShellTrap(u32* handlerAmount) {
    *handlerAmount = ARRAY_COUNT(ShellTrapHandlers);
    return ShellTrapHandlers;
}

#endif // EXPAND_MOVES
