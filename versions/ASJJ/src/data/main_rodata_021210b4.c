/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 GuestEvent_FreezerSavedByOtherLoopy[];
extern u8 GuestEvent_FreezerSavedByOtherSad[];
extern u8 GuestEvent_FreezerSavedByOtherFlirty[];
extern u8 GuestEvent_FreezerSavedByOtherAngry[];
extern u8 GuestEvent_FreezerSavedByOtherHappy[];
extern u8 GuestEvent_LowScoreLoopy[];
extern u8 GuestEvent_LowScoreSad[];
extern u8 GuestEvent_LowScoreFlirty[];
extern u8 GuestEvent_LowScoreAngry[];
extern u8 GuestEvent_LowScoreHappy[];
extern u8 GuestEvent_FreezerFireLoopy[];
extern u8 GuestEvent_FreezerFireSad[];
extern u8 GuestEvent_FreezerFireFlirty[];
extern u8 GuestEvent_FreezerFireAngry[];
extern u8 GuestEvent_FreezerFireHappy[];
extern u8 GuestEvent_NoisyPartyFlirty[];
extern u8 GuestEvent_NoisyPartySad[];
extern u8 GuestEvent_NoisyPartyLoopy[];
extern u8 GuestEvent_NoisyPartyAngry[];
extern u8 GuestEvent_NoisyPartyHappy[];
extern u8 GuestEvent_GuestItemTheftFlirty[];
extern u8 GuestEvent_BrokenPlumbingFlirty[];
extern u8 GuestEvent_SwapRoomFurnitureFlirty[];
extern u8 GuestEvent_ItemRequestFlirty[];
extern u8 GuestEvent_VerminFlirty[];
extern u8 GuestEvent_SmalltalkFlirty[];
extern u8 GuestEvent_StackedDeckFlirty[];
extern u8 GuestEvent_TumbleweedsFlirty[];
extern u8 GuestEvent_FreezerRescueFlirty[];
extern u8 GuestEvent_LostPhoneFlirty[];
extern u8 GuestEvent_DoublePrizesFlirty[];
extern u8 GuestEvent_DancePartyFlirty[];
extern u8 GuestEvent_SpilledBagFlirty[];
extern u8 GuestEvent_GhostFlirty[];
extern u8 GuestEvent_AlienInvasionFlirty[];
extern u8 GuestEvent_RampageFlirty[];
extern u8 GuestEvent_GuestItemTheftLoopy[];
extern u8 GuestEvent_BrokenPlumbingLoopy[];
extern u8 GuestEvent_SwapRoomFurnitureLoopy[];
extern u8 GuestEvent_ItemRequestLoopy[];
extern u8 GuestEvent_VerminLoopy[];
extern u8 GuestEvent_SmalltalkLoopy[];
extern u8 GuestEvent_StackedDeckLoopy[];
extern u8 GuestEvent_TumbleweedsLoopy[];
extern u8 GuestEvent_FreezerRescueLoopy[];
extern u8 GuestEvent_LostPhoneLoopy[];
extern u8 GuestEvent_DoublePrizesLoopy[];
extern u8 GuestEvent_DancePartyLoopy[];
extern u8 GuestEvent_SpilledBagLoopy[];
extern u8 GuestEvent_GhostLoopy[];
extern u8 GuestEvent_AlienInvasionLoopy[];
extern u8 GuestEvent_RampageLoopy[];
extern u8 GuestEvent_GuestItemTheftAngry[];
extern u8 GuestEvent_BrokenPlumbingAngry[];
extern u8 GuestEvent_SwapRoomFurnitureAngry[];
extern u8 GuestEvent_ItemRequestAngry[];
extern u8 GuestEvent_VerminAngry[];
extern u8 GuestEvent_SmalltalkAngry[];
extern u8 GuestEvent_StackedDeckAngry[];
extern u8 GuestEvent_TumbleweedsAngry[];
extern u8 GuestEvent_FreezerRescueAngry[];
extern u8 GuestEvent_LostPhoneAngry[];
extern u8 GuestEvent_DoublePrizesAngry[];
extern u8 GuestEvent_DancePartyAngry[];
extern u8 GuestEvent_SpilledBagAngry[];
extern u8 GuestEvent_GhostAngry[];
extern u8 GuestEvent_AlienInvasionAngry[];
extern u8 GuestEvent_RampageAngry[];
extern u8 GuestEvent_GuestItemTheftSad[];
extern u8 GuestEvent_BrokenPlumbingSad[];
extern u8 GuestEvent_SwapRoomFurnitureSad[];
extern u8 GuestEvent_ItemRequestSad[];
extern u8 GuestEvent_VerminSad[];
extern u8 GuestEvent_SmalltalkSad[];
extern u8 GuestEvent_StackedDeckSad[];
extern u8 GuestEvent_TumbleweedsSad[];
extern u8 GuestEvent_FreezerRescueSad[];
extern u8 GuestEvent_LostPhoneSad[];
extern u8 GuestEvent_DoublePrizesSad[];
extern u8 GuestEvent_DancePartySad[];
extern u8 GuestEvent_SpilledBagSad[];
extern u8 GuestEvent_GhostSad[];
extern u8 GuestEvent_AlienInvasionSad[];
extern u8 GuestEvent_RampageSad[];
extern u8 GuestEvent_StartRoomItemTheft[];
extern u8 GuestEvent_StartGuestItemTheft[];
extern u8 GuestEvent_BrokenPlumbingHappy[];
extern u8 GuestEvent_SwapFurniture[];
extern u8 GuestEvent_StartItemRequest[];
extern u8 GuestEvent_StartVermin[];
extern u8 GuestEvent_SawSasquatchHappy[];
extern u8 GuestEvent_StartStackedDeck[];
extern u8 GuestEvent_StartTumbleweeds[];
extern u8 GuestEvent_FreezerRescueHappy[];
extern u8 GuestEvent_StartLostPhone[];
extern u8 GuestEvent_StartDoublePrizes[];
extern u8 GuestEvent_StartDanceParty[];
extern u8 GuestEvent_StartSpilledBag[];
extern u8 GuestEvent_StartGhost[];
extern u8 GuestEvent_StartAlienInvasion[];
extern u8 GuestEvent_RampageHappy[];
extern u8 GuestEvent_LeavesPayingFlirty[];
extern u8 GuestEvent_TurnsSadFlirty[];
extern u8 GuestEvent_TurnsAngryFlirty[];
extern u8 GuestEvent_LobbyFightFlirty[];
extern u8 GuestEvent_ShoeSizeQuestionFlirty[];
extern u8 GuestEvent_PersonalQuestionsFlirty[];
extern u8 GuestEvent_HeartacheDoctorFlirty[];
extern u8 GuestEvent_SecretMeetingFlirty[];
extern u8 GuestEvent_LoveDeclarationFlirty[];
extern u8 GuestEvent_PizzaOrderFlirty[];
extern u8 GuestEvent_DirtyRoomFlirty[];
extern u8 GuestEvent_RoomFireFlirty[];
extern u8 GuestEvent_MissesPlayerFlirty[];
extern u8 GuestEvent_PickupLineFlirty[];
extern u8 GuestEvent_TurnsSadLoopy[];
extern u8 GuestEvent_TurnsAngryLoopy[];
extern u8 GuestEvent_LeavesWithoutPayingLoopy[];
extern u8 GuestEvent_LostInDesertRescueLoopy[];
extern u8 GuestEvent_RoomFireLoopy[];
extern u8 GuestEvent_EverybodyLoopyLoopy[];
extern u8 GuestEvent_AlienAbductionLoopy[];
extern u8 GuestEvent_FeelsSickLoopy[];
extern u8 GuestEvent_MumbleLoopy[];
extern u8 GuestEvent_BabbleLoopy[];
extern u8 GuestEvent_TurnsSadAngry[];
extern u8 GuestEvent_JailedAngry[];
extern u8 GuestEvent_LeavesWithoutPayingAngry[];
extern u8 GuestEvent_EverybodyAngryAngry[];
extern u8 GuestEvent_InsultAngry[];
extern u8 GuestEvent_HelipadComplaintAngry[];
extern u8 GuestEvent_SneaksOutAngry[];
extern u8 GuestEvent_LobbyFightAngry[];
extern u8 GuestEvent_ThreatAngry[];
extern u8 GuestEvent_BreaksFurnitureAngry[];
extern u8 GuestEvent_TurnsInTheMoodSad[];
extern u8 GuestEvent_LostInDesertSad[];
extern u8 GuestEvent_LeavesPayingSad[];
extern u8 GuestEvent_KidnappedSad[];
extern u8 GuestEvent_RoomFireSad[];
extern u8 GuestEvent_PaintingOpinionSad[];
extern u8 GuestEvent_WantsPonySad[];
extern u8 GuestEvent_TurnsLoopySad[];
extern u8 GuestEvent_AlienAbductionSad[];
extern u8 GuestEvent_CriesForMommySad[];
extern u8 GuestEvent_SniffleSad[];
extern u8 GuestEvent_LeavesPayingHappy[];
extern u8 GuestEvent_TurnsSadHappy[];
extern u8 GuestEvent_TurnsAngryHappy[];
extern u8 GuestEvent_LobbyFightHappy[];
extern u8 GuestEvent_MeaningOfLifeHappy[];
extern u8 GuestEvent_SuntanQuestionHappy[];
extern u8 GuestEvent_HungryHappy[];
extern u8 GuestEvent_DesertTreasureHappy[];
extern u8 GuestEvent_PaintingOpinionHappy[];
extern u8 GuestEvent_DoctorCallHappy[];
extern u8 GuestEvent_DirtyRoomHappy[];
extern u8 GuestEvent_RoomFireHappy[];
extern u8 GuestEvent_SawSomethingHappy[];
extern u8 GuestEvent_ComplimentHappy[];
extern u8 GuestEvent_NoEffect[];

const u32 data_021210b4[60] = {
    0x0000021F, 0x000002A0, 0x002000DA, 0x00000228, 0x0000021F, 0x000002A0, 0x0000021C, 0x00000228, 0x0000021F, 0x000002A0,
    0x00000224, 0x00000228, 0x00000215, 0x000002A0, 0x00000228, 0x00000223, 0x00000215, 0x000002A0, 0x00000220, 0x00000226,
    0x00000215, 0x000002A0, 0x00060228, 0x00000220, 0x00000221, 0x000002A0, 0x000002A0, 0x00000228, 0x00000221, 0x000002A0,
    0x0000021F, 0x00000228, 0x00000222, 0x000002A0, 0x000002A0, 0x00000228, 0x00000225, 0x000002A0, 0x0000021A, 0x0000021A,
    0x00000216, 0x000002A0, 0x0000021F, 0x00000225, 0x00000228, 0x000002A0, 0x00000222, 0x00000225, 0x00000218, 0x000002A0,
    0x0000021A, 0x00000219, 0x00000218, 0x000002A0, 0x00000228, 0x0000021B, 0x00000218, 0x000002A0, 0x00000215, 0x0000021B};
const u32 gPhoneCallEffects[179] = {(u32) &GuestEvent_ComplimentHappy,
                                    (u32) &GuestEvent_SawSomethingHappy,
                                    (u32) &GuestEvent_RoomFireHappy,
                                    (u32) &GuestEvent_DirtyRoomHappy,
                                    (u32) &GuestEvent_DoctorCallHappy,
                                    (u32) &GuestEvent_PaintingOpinionHappy,
                                    (u32) &GuestEvent_DesertTreasureHappy,
                                    (u32) &GuestEvent_HungryHappy,
                                    (u32) &GuestEvent_SuntanQuestionHappy,
                                    (u32) &GuestEvent_MeaningOfLifeHappy,
                                    (u32) &GuestEvent_LobbyFightHappy,
                                    (u32) &GuestEvent_TurnsAngryHappy,
                                    (u32) &GuestEvent_TurnsSadHappy,
                                    (u32) &GuestEvent_LeavesPayingHappy,
                                    (u32) &GuestEvent_RampageHappy,
                                    (u32) &GuestEvent_StartAlienInvasion,
                                    (u32) &GuestEvent_StartGhost,
                                    (u32) &GuestEvent_StartSpilledBag,
                                    (u32) &GuestEvent_StartDanceParty,
                                    (u32) &GuestEvent_StartDoublePrizes,
                                    (u32) &GuestEvent_StartLostPhone,
                                    (u32) &GuestEvent_FreezerRescueHappy,
                                    (u32) &GuestEvent_StartTumbleweeds,
                                    (u32) &GuestEvent_StartStackedDeck,
                                    (u32) &GuestEvent_SawSasquatchHappy,
                                    (u32) &GuestEvent_StartVermin,
                                    (u32) &GuestEvent_StartItemRequest,
                                    (u32) &GuestEvent_SwapFurniture,
                                    (u32) &GuestEvent_BrokenPlumbingHappy,
                                    (u32) &GuestEvent_StartGuestItemTheft,
                                    (u32) &GuestEvent_StartRoomItemTheft,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_SniffleSad,
                                    (u32) &GuestEvent_CriesForMommySad,
                                    (u32) &GuestEvent_AlienAbductionSad,
                                    (u32) &GuestEvent_TurnsLoopySad,
                                    (u32) &GuestEvent_WantsPonySad,
                                    (u32) &GuestEvent_PaintingOpinionSad,
                                    (u32) &GuestEvent_RoomFireSad,
                                    (u32) &GuestEvent_KidnappedSad,
                                    (u32) &GuestEvent_LeavesPayingSad,
                                    (u32) &GuestEvent_LostInDesertSad,
                                    (u32) &GuestEvent_TurnsInTheMoodSad,
                                    (u32) &GuestEvent_RampageSad,
                                    (u32) &GuestEvent_AlienInvasionSad,
                                    (u32) &GuestEvent_GhostSad,
                                    (u32) &GuestEvent_SpilledBagSad,
                                    (u32) &GuestEvent_DancePartySad,
                                    (u32) &GuestEvent_DoublePrizesSad,
                                    (u32) &GuestEvent_LostPhoneSad,
                                    (u32) &GuestEvent_FreezerRescueSad,
                                    (u32) &GuestEvent_TumbleweedsSad,
                                    (u32) &GuestEvent_StackedDeckSad,
                                    (u32) &GuestEvent_SmalltalkSad,
                                    (u32) &GuestEvent_VerminSad,
                                    (u32) &GuestEvent_ItemRequestSad,
                                    (u32) &GuestEvent_SwapRoomFurnitureSad,
                                    (u32) &GuestEvent_BrokenPlumbingSad,
                                    (u32) &GuestEvent_GuestItemTheftSad,
                                    (u32) &GuestEvent_StartRoomItemTheft,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_BreaksFurnitureAngry,
                                    (u32) &GuestEvent_ThreatAngry,
                                    (u32) &GuestEvent_LobbyFightAngry,
                                    (u32) &GuestEvent_SneaksOutAngry,
                                    (u32) &GuestEvent_HelipadComplaintAngry,
                                    (u32) &GuestEvent_InsultAngry,
                                    (u32) &GuestEvent_EverybodyAngryAngry,
                                    (u32) &GuestEvent_LeavesWithoutPayingAngry,
                                    (u32) &GuestEvent_JailedAngry,
                                    (u32) &GuestEvent_TurnsSadAngry,
                                    (u32) &GuestEvent_RampageAngry,
                                    (u32) &GuestEvent_AlienInvasionAngry,
                                    (u32) &GuestEvent_GhostAngry,
                                    (u32) &GuestEvent_SpilledBagAngry,
                                    (u32) &GuestEvent_DancePartyAngry,
                                    (u32) &GuestEvent_DoublePrizesAngry,
                                    (u32) &GuestEvent_LostPhoneAngry,
                                    (u32) &GuestEvent_FreezerRescueAngry,
                                    (u32) &GuestEvent_TumbleweedsAngry,
                                    (u32) &GuestEvent_StackedDeckAngry,
                                    (u32) &GuestEvent_SmalltalkAngry,
                                    (u32) &GuestEvent_VerminAngry,
                                    (u32) &GuestEvent_ItemRequestAngry,
                                    (u32) &GuestEvent_SwapRoomFurnitureAngry,
                                    (u32) &GuestEvent_BrokenPlumbingAngry,
                                    (u32) &GuestEvent_GuestItemTheftAngry,
                                    (u32) &GuestEvent_StartRoomItemTheft,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_BabbleLoopy,
                                    (u32) &GuestEvent_MumbleLoopy,
                                    (u32) &GuestEvent_FeelsSickLoopy,
                                    (u32) &GuestEvent_AlienAbductionLoopy,
                                    (u32) &GuestEvent_EverybodyLoopyLoopy,
                                    (u32) &GuestEvent_RoomFireLoopy,
                                    (u32) &GuestEvent_LostInDesertRescueLoopy,
                                    (u32) &GuestEvent_LeavesWithoutPayingLoopy,
                                    (u32) &GuestEvent_TurnsAngryLoopy,
                                    (u32) &GuestEvent_TurnsSadLoopy,
                                    (u32) &GuestEvent_RampageLoopy,
                                    (u32) &GuestEvent_AlienInvasionLoopy,
                                    (u32) &GuestEvent_GhostLoopy,
                                    (u32) &GuestEvent_SpilledBagLoopy,
                                    (u32) &GuestEvent_DancePartyLoopy,
                                    (u32) &GuestEvent_DoublePrizesLoopy,
                                    (u32) &GuestEvent_LostPhoneLoopy,
                                    (u32) &GuestEvent_FreezerRescueLoopy,
                                    (u32) &GuestEvent_TumbleweedsLoopy,
                                    (u32) &GuestEvent_StackedDeckLoopy,
                                    (u32) &GuestEvent_SmalltalkLoopy,
                                    (u32) &GuestEvent_VerminLoopy,
                                    (u32) &GuestEvent_ItemRequestLoopy,
                                    (u32) &GuestEvent_SwapRoomFurnitureLoopy,
                                    (u32) &GuestEvent_BrokenPlumbingLoopy,
                                    (u32) &GuestEvent_GuestItemTheftLoopy,
                                    (u32) &GuestEvent_StartRoomItemTheft,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_PickupLineFlirty,
                                    (u32) &GuestEvent_MissesPlayerFlirty,
                                    (u32) &GuestEvent_RoomFireFlirty,
                                    (u32) &GuestEvent_DirtyRoomFlirty,
                                    (u32) &GuestEvent_PizzaOrderFlirty,
                                    (u32) &GuestEvent_LoveDeclarationFlirty,
                                    (u32) &GuestEvent_SecretMeetingFlirty,
                                    (u32) &GuestEvent_HeartacheDoctorFlirty,
                                    (u32) &GuestEvent_PersonalQuestionsFlirty,
                                    (u32) &GuestEvent_ShoeSizeQuestionFlirty,
                                    (u32) &GuestEvent_LobbyFightFlirty,
                                    (u32) &GuestEvent_TurnsAngryFlirty,
                                    (u32) &GuestEvent_TurnsSadFlirty,
                                    (u32) &GuestEvent_LeavesPayingFlirty,
                                    (u32) &GuestEvent_RampageFlirty,
                                    (u32) &GuestEvent_AlienInvasionFlirty,
                                    (u32) &GuestEvent_GhostFlirty,
                                    (u32) &GuestEvent_SpilledBagFlirty,
                                    (u32) &GuestEvent_DancePartyFlirty,
                                    (u32) &GuestEvent_DoublePrizesFlirty,
                                    (u32) &GuestEvent_LostPhoneFlirty,
                                    (u32) &GuestEvent_FreezerRescueFlirty,
                                    (u32) &GuestEvent_TumbleweedsFlirty,
                                    (u32) &GuestEvent_StackedDeckFlirty,
                                    (u32) &GuestEvent_SmalltalkFlirty,
                                    (u32) &GuestEvent_VerminFlirty,
                                    (u32) &GuestEvent_ItemRequestFlirty,
                                    (u32) &GuestEvent_SwapRoomFurnitureFlirty,
                                    (u32) &GuestEvent_BrokenPlumbingFlirty,
                                    (u32) &GuestEvent_GuestItemTheftFlirty,
                                    (u32) &GuestEvent_StartRoomItemTheft,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoEffect,
                                    (u32) &GuestEvent_NoisyPartyHappy,
                                    (u32) &GuestEvent_NoisyPartyAngry,
                                    (u32) &GuestEvent_NoisyPartyLoopy,
                                    (u32) &GuestEvent_NoisyPartySad,
                                    (u32) &GuestEvent_NoisyPartyFlirty,
                                    (u32) &GuestEvent_FreezerFireHappy,
                                    (u32) &GuestEvent_FreezerFireAngry,
                                    (u32) &GuestEvent_FreezerFireFlirty,
                                    (u32) &GuestEvent_FreezerFireSad,
                                    (u32) &GuestEvent_FreezerFireLoopy,
                                    (u32) &GuestEvent_FreezerSavedByOtherHappy,
                                    (u32) &GuestEvent_FreezerSavedByOtherAngry,
                                    (u32) &GuestEvent_FreezerSavedByOtherFlirty,
                                    (u32) &GuestEvent_FreezerSavedByOtherSad,
                                    (u32) &GuestEvent_FreezerSavedByOtherLoopy,
                                    (u32) &GuestEvent_LowScoreHappy,
                                    (u32) &GuestEvent_LowScoreAngry,
                                    (u32) &GuestEvent_LowScoreFlirty,
                                    (u32) &GuestEvent_LowScoreSad,
                                    (u32) &GuestEvent_LowScoreLoopy};
