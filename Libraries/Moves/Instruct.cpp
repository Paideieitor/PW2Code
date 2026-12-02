#include "settings.h"
#ifdef EXPAND_MOVES

#include "Patches/BattleUpgrade/include/ActionOrderManager.h"

#include "server_flow.h"

// TODO: Set flags in Assets
/* MOVE_ID CantInstructMoves[] = {
    MOVE_BIDE,
    MOVE_INSTRUCT,
    MOVE_FOCUS_PUNCH,
    MOVE_BEAK_BLAST,
    MOVE_SHELL_TRAP,
    MOVE_SKETCH,
    MOVE_TRANSFORM,
    MOVE_MIMIC,
    MOVE_KING_S_SHIELD,
    MOVE_STRUGGLE,
    MOVE_METRONOME,
    MOVE_ASSIST,
}; */

// INSTRUCT
extern "C" void HandlerInstruct(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work) {
    if (CheckExtraActionFlag()) {
        return;
    }

    if (pokemonSlot == BattleEventVar_GetValue(VAR_ATTACKING_MON)) {

        u32 targetCount = BattleEventVar_GetValue(VAR_TARGET_COUNT);
        for (u32 idx = 0; idx < targetCount; ++idx) {

            u32 targetSlot = BattleEventVar_GetValue((BattleEventVar)(VAR_TARGET_MON_ID + idx));
            BattleMon* targetMon = Handler_GetBattleMon(serverFlow, targetSlot);
            if (!BattleMon_IsFainted(targetMon)) {
                if (BattleMon_CheckIfMoveCondition(targetMon, CONDITION_MOVELOCK) ||
                    BattleMon_CheckIfMoveCondition(targetMon, CONDITION_SKYDROP) ||
                    BattleMon_CheckIfMoveCondition(targetMon, CONDITION_CHARGELOCK)) {
                    continue;
                }
                if (BattleMon_GetTurnFlag(targetMon, TURNFLAG_FOCUSPUNCHREADY)) {
                    continue;
                }
                ActionOrderWork* actionOrder = GetPrevAction(targetSlot);
                if (actionOrder->battleMon == nullptr) {
                    continue;
                }
                BattleAction_Fight* fight = (BattleAction_Fight*)&(actionOrder->action);
                MOVE_ID moveID = (MOVE_ID)fight->moveID;
                if (BattleMon_GetMoveCurrentPPByID(targetMon, moveID) == 0 ||
                    getMoveFlag(moveID, FLAG_REQUIRES_CHARGE) ||
                    getMoveFlag(moveID, FLAG_RECHARGE) ||
                    getMoveFlag(moveID, FLAG_CANT_INSTRUCT)) {
                    continue;
                }

                HandlerParam_Message* message;
                message = (HandlerParam_Message*)BattleHandler_PushWork(serverFlow, EFFECT_MESSAGE, pokemonSlot);
                BattleHandler_StrSetup(&message->str, 2u, BATTLE_INSTRUCT_MSGID);
                BattleHandler_AddArg(&message->str, targetSlot);
                BattleHandler_AddArg(&message->str, moveID);
                BattleHandler_PopWork(serverFlow, message);

                // The last extra action must move first, 
                // so we move all extra actions back and add the newest one to the start
                ShiftExtraActionOrders();

                ActionOrderWork* extraActionOrder = GetExtraActionOrder(0);
                extraActionOrder->battleMon = actionOrder->battleMon;
                extraActionOrder->action = actionOrder->action;
                extraActionOrder->speed = actionOrder->speed;
                extraActionOrder->partyID = actionOrder->partyID;
                extraActionOrder->done = 0;
                extraActionOrder->field_E = 0;
                extraActionOrder->field_F = 0;
            }
        }
    }
}
BattleEventHandlerTableEntry InstructHandlers[]{
    {EVENT_UNCATEGORIZED_MOVE, HandlerInstruct},
};
extern "C" BattleEventHandlerTableEntry* EventAddInstruct(u32* handlerAmount) {
    *handlerAmount = ARRAY_COUNT(InstructHandlers);
    return InstructHandlers;
}

#endif // EXPAND_MOVES
