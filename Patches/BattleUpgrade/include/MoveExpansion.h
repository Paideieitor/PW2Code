#ifndef MOVE_EXPANSION_H
#define MOVE_EXPANSION_H

#include "battle_events.h"

extern "C" BattleEventHandlerTableEntry * EventAddFlyingPress(u32 * handlerAmount);
extern "C" BattleEventHandlerTableEntry * EventAddMatBlock(u32 * handlerAmount); 
extern "C" BattleEventHandlerTableEntry* EventAddRototiller(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddStickyWeb(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddFellStinger(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddTrickOrTreat(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddIonDeluge(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddForestsCurse(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddFreezeDry(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPartingShot(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddTopsyTurvy(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddCraftyShield(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddGrassyTerrain(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddMistyTerrain(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddElectrify(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddKingsShield(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddSpikyShield(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddVenomDrench(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPowder(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddMagneticFlux(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddElectricTerrain(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddThousandArrows(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddHyperspaceFury(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddShoreUp(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddBanefulBunker(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddSparklingAria(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddFloralHealing(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddStrengthSap(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddSpotlight(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddLaserFocus(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPollenPuff(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPsychicTerrain(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddBurnUp(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddSpeedSwap(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPurify(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddRevelationDance(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddCoreEnforcer(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddInstruct(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddBeakBlast(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddAuroraVeil(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddShellTrap(u32* handlerAmount);

extern "C" BattleEventHandlerTableEntry* EventAddPlasmaFist(u32* handlerAmount);

extern "C" BattleEventHandlerTableEntry * EventAddCeaselessEdge(u32 * handlerAmount);

extern "C" BattleEventHandlerTableEntry * EventAddDoubleShock(u32 * handlerAmount);

extern "C" BattleEventHandlerTableEntry* EventAddRapidSpinUpdated(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddDefogUpdated(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddBrickBreakUpdated(u32* handlerAmount);

extern "C" BattleEventHandlerTableEntry* EventAddPosIonDeluge(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPosCraftyShield(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPosElectrify(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPosKingsShield(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPosSpikyShield(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPosPowder(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPosBanefulBunker(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPosLaserFocus(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPosBeakBlast(u32* handlerAmount);
extern "C" BattleEventHandlerTableEntry* EventAddPosShellTrap(u32* handlerAmount);

extern "C" void GetSideBattleSlots(ServerFlow * serverFlow, u32 side, u8 battleSlots[3]);
extern "C" u32 PosEffect_SetPriority(BattleEventPriority priority, u32 handlerCount);
extern "C" void HandlerPosTurnCheckDone(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work);
extern "C" void HandlerPosProtectBroken(BattleEventItem* item, ServerFlow* serverFlow, u32 pokemonSlot, u32* work);

#endif // MOVE_EXPANSION_H
