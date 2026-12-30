/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 Script_OpSetNpcInteractive[];
extern u8 Script_OpPlayAttachedObjectSequence[];
extern u8 Script_OpRestartMusic[];
extern u8 Script_OpSnapActorToObject[];
extern u8 Script_OpSetActorAttachment[];
extern u8 Script_OpAdvanceActorState211[];
extern u8 Script_OpRunSpecialEvent[];
extern u8 Script_OpBuildRoom[];
extern u8 Script_OpSetState21D8[];
extern u8 Script_OpSetRoomBuiltFlag[];
extern u8 Script_OpUnlockRoom[];
extern u8 Script_OpIfHasItem[];
extern u8 Script_OpShowPopup[];
extern u8 Script_OpSetStateFlag4[];
extern u8 Script_OpSetRainOverride[];
extern u8 Script_OpIfNextMissionReady[];
extern u8 Script_OpSetNpcGiftRequest[];
extern u8 Script_OpQueueEntry47A0[];
extern u8 Script_OpSubtractCollectible[];
extern u8 Script_OpIfCollectibleAtLeast[];
extern u8 Script_OpSwitchState2F9C[];
extern u8 Script_OpSetNpcFlag1[];
extern u8 Script_OpIfTimeBetween[];
extern u8 Script_OpAddRoomFire[];
extern u8 Script_OpRemovePocketItem[];
extern u8 Script_OpGivePocketItem[];
extern u8 Script_OpPlayCameraPath[];
extern u8 Script_OpSetNpcState[];
extern u8 Script_OpResetCounter[];
extern u8 Script_OpIfCounterAtLeast[];
extern u8 Script_OpIncrementCounter[];
extern u8 Script_OpRunRandomScript[];
extern u8 Script_OpIfFlagsCombined[];
extern u8 Script_OpIfGoalActive[];
extern u8 Script_OpIfGoalCompleted[];
extern u8 Script_OpIfGoalUnlocked[];
extern u8 Script_OpIfRoomBuilt[];
extern u8 Script_OpIfStateByte5BAtLeast[];
extern u8 Script_OpIfHotelScoreAtLeast[];
extern u8 Script_OpQueueConversation[];
extern u8 Script_OpFocusCameraOnActor[];
extern u8 Script_OpNop28[];
extern u8 Script_OpNop27[];
extern u8 Script_OpShakeCamera[];
extern u8 Script_OpSetNpcRequest[];
extern u8 Script_OpAddRoomDust[];
extern u8 Script_OpActorLookAtActor[];
extern u8 Script_OpCompleteGoal[];
extern u8 Script_OpUnlockGoal[];
extern u8 Script_OpAddMoney[];
extern u8 Script_OpSetActorScriptMode3[];
extern u8 Script_OpReleaseNpc[];
extern u8 Script_OpSetNpcMood[];
extern u8 Script_OpMoveActorTo[];
extern u8 Script_OpResetCameraBehindPlayer[];
extern u8 Script_OpPanCameraToActor[];
extern u8 Script_OpSetNpcConversation[];
extern u8 Script_OpNop18[];
extern u8 Script_OpOpenConversation[];
extern u8 Script_OpStartGroupAndScript[];
extern u8 Script_OpIfFlag[];
extern u8 Script_OpSetFlag[];
extern u8 Script_OpNop13[];
extern u8 Script_OpSetPlayerControl[];
extern u8 Script_OpNop11[];
extern u8 Script_OpOpenMenu[];
extern u8 Script_OpGoToRoom[];
extern u8 Script_OpPlayAnimation[];
extern u8 Script_OpPlaceActor[];
extern u8 Script_OpSetActorAngle[];
extern u8 Script_OpRemoveGroup[];
extern u8 Script_OpNop0B[];
extern u8 Script_OpCreateVarMonitor[];
extern u8 Script_OpSetSoundVolume[];
extern u8 Script_OpSetMusicVolume[];
extern u8 Script_OpPlaySound[];
extern u8 Script_OpPlayMusic[];
extern u8 Script_OpResumeMusic[];
extern u8 Script_OpPauseMusic[];
extern u8 Script_OpSetGroupState[];
extern u8 Script_OpSetActorState[];
extern u8 Script_OpRemoveActor[];

const u32 data_0211e378[3] = {0x40100401, 0x20080402, 0x20080402};
const u32 gSpriteSizes[12] = {0x00200808, 0x00801010, 0x02002020, 0x08004040, 0x00400810, 0x00800820,
                              0x01001020, 0x04002040, 0x00401008, 0x00802008, 0x01002010, 0x04004020};
const u32 gScriptOps[82]   = {(u32) &Script_OpRemoveActor,
                              (u32) &Script_OpSetActorState,
                              (u32) &Script_OpSetGroupState,
                              (u32) &Script_OpPauseMusic,
                              (u32) &Script_OpResumeMusic,
                              (u32) &Script_OpPlayMusic,
                              (u32) &Script_OpPlaySound,
                              (u32) &Script_OpSetMusicVolume,
                              (u32) &Script_OpSetSoundVolume,
                              (u32) &Script_OpCreateVarMonitor,
                              (u32) &Script_OpRemoveGroup,
                              (u32) &Script_OpNop0B,
                              (u32) &Script_OpSetActorAngle,
                              (u32) &Script_OpPlaceActor,
                              (u32) &Script_OpPlayAnimation,
                              (u32) &Script_OpGoToRoom,
                              (u32) &Script_OpOpenMenu,
                              (u32) &Script_OpNop11,
                              (u32) &Script_OpSetPlayerControl,
                              (u32) &Script_OpNop13,
                              (u32) &Script_OpSetFlag,
                              (u32) &Script_OpIfFlag,
                              (u32) &Script_OpStartGroupAndScript,
                              (u32) &Script_OpOpenConversation,
                              (u32) &Script_OpNop18,
                              (u32) &Script_OpSetNpcConversation,
                              (u32) &Script_OpPanCameraToActor,
                              (u32) &Script_OpMoveActorTo,
                              (u32) &Script_OpSetNpcMood,
                              (u32) &Script_OpReleaseNpc,
                              (u32) &Script_OpSetActorScriptMode3,
                              (u32) &Script_OpResetCameraBehindPlayer,
                              (u32) &Script_OpAddMoney,
                              (u32) &Script_OpUnlockGoal,
                              (u32) &Script_OpCompleteGoal,
                              (u32) &Script_OpActorLookAtActor,
                              (u32) &Script_OpAddRoomDust,
                              (u32) &Script_OpSetNpcRequest,
                              (u32) &Script_OpShakeCamera,
                              (u32) &Script_OpNop27,
                              (u32) &Script_OpNop28,
                              (u32) &Script_OpFocusCameraOnActor,
                              (u32) &Script_OpQueueConversation,
                              (u32) &Script_OpIfHotelScoreAtLeast,
                              (u32) &Script_OpIfStateByte5BAtLeast,
                              (u32) &Script_OpIfRoomBuilt,
                              (u32) &Script_OpIfGoalUnlocked,
                              (u32) &Script_OpIfGoalCompleted,
                              (u32) &Script_OpIfGoalActive,
                              (u32) &Script_OpIfFlagsCombined,
                              (u32) &Script_OpRunRandomScript,
                              (u32) &Script_OpIncrementCounter,
                              (u32) &Script_OpIfCounterAtLeast,
                              (u32) &Script_OpResetCounter,
                              (u32) &Script_OpSetNpcState,
                              (u32) &Script_OpPlayCameraPath,
                              (u32) &Script_OpGivePocketItem,
                              (u32) &Script_OpRemovePocketItem,
                              (u32) &Script_OpAddRoomFire,
                              (u32) &Script_OpIfTimeBetween,
                              (u32) &Script_OpSetNpcFlag1,
                              (u32) &Script_OpSwitchState2F9C,
                              (u32) &Script_OpIfCollectibleAtLeast,
                              (u32) &Script_OpSubtractCollectible,
                              (u32) &Script_OpQueueEntry47A0,
                              (u32) &Script_OpSetNpcGiftRequest,
                              (u32) &Script_OpIfNextMissionReady,
                              (u32) &Script_OpSetRainOverride,
                              (u32) &Script_OpSetStateFlag4,
                              (u32) &Script_OpShowPopup,
                              (u32) &Script_OpIfHasItem,
                              (u32) &Script_OpUnlockRoom,
                              (u32) &Script_OpSetRoomBuiltFlag,
                              (u32) &Script_OpSetState21D8,
                              (u32) &Script_OpBuildRoom,
                              (u32) &Script_OpRunSpecialEvent,
                              (u32) &Script_OpSetNpcInteractive,
                              (u32) &Script_OpAdvanceActorState211,
                              (u32) &Script_OpSetActorAttachment,
                              (u32) &Script_OpSnapActorToObject,
                              (u32) &Script_OpRestartMusic,
                              (u32) &Script_OpPlayAttachedObjectSequence};
