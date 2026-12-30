/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func01FF9AD0Params {
    s32 unk_00;
    s32 unk_04;
    void *unk_08;
    s32 unk_0C;
} Func01FF9AD0Params;

typedef struct Func01FF9AD0Obj {
    u8 unk_00[0x4C];
    s32 unk_4C;
} Func01FF9AD0Obj;

void *CFollowController_Ctor(void *, Func01FF9AD0Params *);
void *CIdleController_Ctor(void *, Func01FF9AD0Params *);
void *CKillController_Ctor(void *, Func01FF9AD0Params *);
void *CLookAtController_Ctor(void *, Func01FF9AD0Params *);
void *CGradualLookAtController_Ctor(void *, Func01FF9AD0Params *);
void *CMoveToController_Ctor(void *, Func01FF9AD0Params *);
void *CRandomWalkController_Ctor(void *, Func01FF9AD0Params *);
void *CWaypointController_Ctor(void *, Func01FF9AD0Params *);
void *CActorFlagController_Ctor(void *, Func01FF9AD0Params *);
void *CAnimationController_Ctor(void *, Func01FF9AD0Params *);
void *CAttachObjectController_Ctor(void *, Func01FF9AD0Params *);
void *CAttachedObjAnimController_Ctor(void *, Func01FF9AD0Params *);
void *CFadeController_Ctor(void *, Func01FF9AD0Params *);
void *CScaleController_Ctor(void *, Func01FF9AD0Params *);
void *CNPCController_Ctor(void *, Func01FF9AD0Params *);
void *CGuisseppiController_Ctor(void *, Func01FF9AD0Params *);
void *CGoonController_Ctor(void *, Func01FF9AD0Params *);
void *CCowController_Ctor(void *, Func01FF9AD0Params *);
void *CGhostController_Ctor(void *, Func01FF9AD0Params *);
void *CNotGoonCommanderController_Ctor(void *, Func01FF9AD0Params *);
void *CRebootAIController_Ctor(void *, Func01FF9AD0Params *);
void *CWaitForController_Ctor(void *, Func01FF9AD0Params *, s32);
void *CCoreStateController_Ctor(void *, Func01FF9AD0Params *);
void *CHighFiveController_Ctor(void *, Func01FF9AD0Params *);
void *CCreateController_Ctor(void *, Func01FF9AD0Params *);
void *CSocialController_Ctor(void *, Func01FF9AD0Params *);
void *CMenuSwitchController_Ctor(void *, Func01FF9AD0Params *);
void *CMessageController_Ctor(void *, Func01FF9AD0Params *);
void *CMoneyController_Ctor(void *, Func01FF9AD0Params *);
void *CNPCConverseController_Ctor(void *, Func01FF9AD0Params *);
void *CScriptController_Ctor(void *, Func01FF9AD0Params *);
void *CSetDirtyController_Ctor(void *, Func01FF9AD0Params *);
void *CSFXController_Ctor(void *, Func01FF9AD0Params *);
void *CShopkeeperController_Ctor(void *, Func01FF9AD0Params *);
void *CRunScriptController_Ctor(void *, Func01FF9AD0Params *);
void *CWeatherController_Ctor(void *, Func01FF9AD0Params *);
void *CChairController_Ctor(void *, Func01FF9AD0Params *);
void *CArcadeController_Ctor(void *, Func01FF9AD0Params *);
void *CArtGalleryPaintingController_Ctor(void *, Func01FF9AD0Params *);
void *CBlurController_Ctor(void *, Func01FF9AD0Params *);
void *CBubblerController_Ctor(void *, Func01FF9AD0Params *);
void *CBunyipController_Ctor(void *, Func01FF9AD0Params *);
void *CCowthuluController_Ctor(void *, Func01FF9AD0Params *);
void *CFlameController_Ctor(void *, Func01FF9AD0Params *);
void *CFridgeController_Ctor(void *, Func01FF9AD0Params *);
void *CPocketableObjectController_Ctor(void *, Func01FF9AD0Params *);
void *CDecorativeController_Ctor(void *, Func01FF9AD0Params *);
void *CDresserController_Ctor(void *, Func01FF9AD0Params *);
void *CLetterController_Ctor(void *, Func01FF9AD0Params *);
void *CLotteryTicketController_Ctor(void *, Func01FF9AD0Params *);
void *CModBedController_Ctor(void *, Func01FF9AD0Params *);
void *CMoneyMachineController_Ctor(void *, Func01FF9AD0Params *);
void *CMusicKeyboardController_Ctor(void *, Func01FF9AD0Params *);
void *CSinkController_Ctor(void *, Func01FF9AD0Params *);
void *CShowerController_Ctor(void *, Func01FF9AD0Params *);
void *CSkyDiveController_Ctor(void *, Func01FF9AD0Params *);
void *CSlotMachineController_Ctor(void *, Func01FF9AD0Params *);
void *CStatPanelController_Ctor(void *, Func01FF9AD0Params *);
void *CTumbleweedController_Ctor(void *, Func01FF9AD0Params *);
void *CTrashController_Ctor(void *, Func01FF9AD0Params *);
void *CTVController_Ctor(void *, Func01FF9AD0Params *);
void *CTreadmillController_Ctor(void *, Func01FF9AD0Params *);
void *CYetiStatueController_Ctor(void *, Func01FF9AD0Params *);
void *CZoltronController_Ctor(void *, Func01FF9AD0Params *);
void *CBasePlayerController_Ctor(void *, Func01FF9AD0Params *);
void *CClothingController_Ctor(void *, Func01FF9AD0Params *);
void *CCrimeController_Ctor(void *, Func01FF9AD0Params *);
void *CDestroySatDishController_Ctor(void *, Func01FF9AD0Params *);
void *CFailureController_Ctor(void *, Func01FF9AD0Params *);
void *CWatergunController_Ctor(void *, Func01FF9AD0Params *);
void *CUseFridgeController_Ctor(void *, Func01FF9AD0Params *);
void *CUseObjectController_Ctor(void *, Func01FF9AD0Params *);
void *CMetalDetectorController_Ctor(void *, Func01FF9AD0Params *);
void *CVacuumController_Ctor(void *, Func01FF9AD0Params *);
void *Mem_New(s32, s32, s32);

/* Controller factory: type = type from 0 to 75, allocates the matching class (0x28 to 0xA4 bytes) with its
 * parameters; returns 0 for type 0. */
void *CControllerManager_CreateController(void *self, u32 type, s32 initData, s32 extra) {
    Func01FF9AD0Params init;
    void *obj;

    init.unk_08 = self;
    init.unk_00 = ((Func01FF9AD0Obj *) self)->unk_4C;
    init.unk_04 = initData;
    init.unk_0C = extra;
    obj         = 0;
    switch (type) {
        case 1:
            obj = Mem_New(0x34, 1, 4);
            if (obj != 0) {
                obj = CIdleController_Ctor(obj, &init);
            }
            break;
        case 3:
            obj = Mem_New(0x54, 1, 4);
            if (obj != 0) {
                obj = CAnimationController_Ctor(obj, &init);
            }
            break;
        case 4:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CLookAtController_Ctor(obj, &init);
            }
            break;
        case 5:
            obj = Mem_New(0x3C, 1, 4);
            if (obj != 0) {
                obj = CNPCController_Ctor(obj, &init);
            }
            break;
        case 12:
            obj = Mem_New(0x50, 1, 4);
            if (obj != 0) {
                obj = CGuisseppiController_Ctor(obj, &init);
            }
            break;
        case 6:
            obj = Mem_New(0x54, 1, 4);
            if (obj != 0) {
                obj = CMoveToController_Ctor(obj, &init);
            }
            break;
        case 2:
            obj = Mem_New(0x44, 1, 4);
            if (obj != 0) {
                obj = CFollowController_Ctor(obj, &init);
            }
            break;
        case 7:
            obj = Mem_New(0x84, 1, 4);
            if (obj != 0) {
                obj = CBasePlayerController_Ctor(obj, &init);
            }
            break;
        case 8:
            obj = Mem_New(0x60, 1, 4);
            if (obj != 0) {
                obj = CWaitForController_Ctor(obj, &init, 0);
            }
            break;
        case 9:
            obj = Mem_New(0x60, 1, 4);
            if (obj != 0) {
                obj = CWaitForController_Ctor(obj, &init, 1);
            }
            break;
        case 13:
            obj = Mem_New(0x30, 1, 4);
            if (obj != 0) {
                obj = CSocialController_Ctor(obj, &init);
            }
            break;
        case 10:
            obj = Mem_New(0x64, 1, 4);
            if (obj != 0) {
                obj = CRandomWalkController_Ctor(obj, &init);
            }
            break;
        case 11:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CHighFiveController_Ctor(obj, &init);
            }
            break;
        case 14:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CChairController_Ctor(obj, &init);
            }
            break;
        case 15:
            obj = Mem_New(0x50, 1, 4);
            if (obj != 0) {
                obj = CArtGalleryPaintingController_Ctor(obj, &init);
            }
            break;
        case 16:
            obj = Mem_New(0x4C, 1, 4);
            if (obj != 0) {
                obj = CGradualLookAtController_Ctor(obj, &init);
            }
            break;
        case 17:
            obj = Mem_New(0x38, 1, 4);
            if (obj != 0) {
                obj = CWatergunController_Ctor(obj, &init);
            }
            break;
        case 18:
            obj = Mem_New(0x38, 1, 4);
            if (obj != 0) {
                obj = CMetalDetectorController_Ctor(obj, &init);
            }
            break;
        case 19:
            obj = Mem_New(0x34, 1, 4);
            if (obj != 0) {
                obj = CVacuumController_Ctor(obj, &init);
            }
            break;
        case 20:
            obj = Mem_New(0x94, 1, 4);
            if (obj != 0) {
                obj = CUseObjectController_Ctor(obj, &init);
            }
            break;
        case 21:
            obj = Mem_New(0x38, 1, 4);
            if (obj != 0) {
                obj = CPocketableObjectController_Ctor(obj, &init);
            }
            break;
        case 22:
            obj = Mem_New(0x28, 1, 4);
            if (obj != 0) {
                obj = CMusicKeyboardController_Ctor(obj, &init);
            }
            break;
        case 23:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CNPCConverseController_Ctor(obj, &init);
            }
            break;
        case 24:
            obj = Mem_New(0x48, 1, 4);
            if (obj != 0) {
                obj = CScriptController_Ctor(obj, &init);
            }
            break;
        case 25:
            obj = Mem_New(0x28, 1, 4);
            if (obj != 0) {
                obj = CDresserController_Ctor(obj, &init);
            }
            break;
        case 26:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CDecorativeController_Ctor(obj, &init);
            }
            break;
        case 27:
            obj = Mem_New(0xA4, 1, 4);
            if (obj != 0) {
                obj = CWaypointController_Ctor(obj, &init);
            }
            break;
        case 28:
            obj = Mem_New(0x30, 1, 4);
            if (obj != 0) {
                obj = CFlameController_Ctor(obj, &init);
            }
            break;
        case 29:
            obj = Mem_New(0x28, 1, 4);
            if (obj != 0) {
                obj = CShopkeeperController_Ctor(obj, &init);
            }
            break;
        case 30:
            obj = Mem_New(0x30, 1, 4);
            if (obj != 0) {
                obj = CKillController_Ctor(obj, &init);
            }
            break;
        case 31:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CFridgeController_Ctor(obj, &init);
            }
            break;
        case 32:
            obj = Mem_New(0x34, 1, 4);
            if (obj != 0) {
                obj = CUseFridgeController_Ctor(obj, &init);
            }
            break;
        case 33:
            obj = Mem_New(0x34, 1, 4);
            if (obj != 0) {
                obj = CMessageController_Ctor(obj, &init);
            }
            break;
        case 34:
            obj = Mem_New(0x3C, 1, 4);
            if (obj != 0) {
                obj = CAttachObjectController_Ctor(obj, &init);
            }
            break;
        case 35:
            obj = Mem_New(0x34, 1, 4);
            if (obj != 0) {
                obj = CAttachedObjAnimController_Ctor(obj, &init);
            }
            break;
        case 36:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CSinkController_Ctor(obj, &init);
            }
            break;
        case 37:
            obj = Mem_New(0x30, 1, 4);
            if (obj != 0) {
                obj = CShowerController_Ctor(obj, &init);
            }
            break;
        case 38:
            obj = Mem_New(0x34, 1, 4);
            if (obj != 0) {
                obj = CCoreStateController_Ctor(obj, &init);
            }
            break;
        case 39:
            obj = Mem_New(0x28, 1, 4);
            if (obj != 0) {
                obj = CLetterController_Ctor(obj, &init);
            }
            break;
        case 40:
            obj = Mem_New(0x28, 1, 4);
            if (obj != 0) {
                obj = CTrashController_Ctor(obj, &init);
            }
            break;
        case 41:
            obj = Mem_New(0x40, 1, 4);
            if (obj != 0) {
                obj = CCreateController_Ctor(obj, &init);
            }
            break;
        case 42:
            obj = Mem_New(0x48, 1, 4);
            if (obj != 0) {
                obj = CCowController_Ctor(obj, &init);
            }
            break;
        case 43:
            obj = Mem_New(0x58, 1, 4);
            if (obj != 0) {
                obj = CGhostController_Ctor(obj, &init);
            }
            break;
        case 44:
            obj = Mem_New(0x34, 1, 4);
            if (obj != 0) {
                obj = CSlotMachineController_Ctor(obj, &init);
            }
            break;
        case 45:
            obj = Mem_New(0x40, 1, 4);
            if (obj != 0) {
                obj = CSFXController_Ctor(obj, &init);
            }
            break;
        case 46:
            obj = Mem_New(0x28, 1, 4);
            if (obj != 0) {
                obj = CModBedController_Ctor(obj, &init);
            }
            break;
        case 47:
            obj = Mem_New(0x4C, 1, 4);
            if (obj != 0) {
                obj = CGoonController_Ctor(obj, &init);
            }
            break;
        case 49:
            obj = Mem_New(0xA0, 1, 4);
            if (obj != 0) {
                obj = CArcadeController_Ctor(obj, &init);
            }
            break;
        case 50:
            obj = Mem_New(0x54, 1, 4);
            if (obj != 0) {
                obj = CCrimeController_Ctor(obj, &init);
            }
            break;
        case 51:
            obj = Mem_New(0x3C, 1, 4);
            if (obj != 0) {
                obj = CFailureController_Ctor(obj, &init);
            }
            break;
        case 52:
            obj = Mem_New(0x38, 1, 4);
            if (obj != 0) {
                obj = CWeatherController_Ctor(obj, &init);
            }
            break;
        case 53:
            obj = Mem_New(0x30, 1, 4);
            if (obj != 0) {
                obj = CSkyDiveController_Ctor(obj, &init);
            }
            break;
        case 54:
            obj = Mem_New(0x34, 1, 4);
            if (obj != 0) {
                obj = CActorFlagController_Ctor(obj, &init);
            }
            break;
        case 55:
            obj = Mem_New(0x50, 1, 4);
            if (obj != 0) {
                obj = CMenuSwitchController_Ctor(obj, &init);
            }
            break;
        case 56:
            obj = Mem_New(0x28, 1, 4);
            if (obj != 0) {
                obj = CZoltronController_Ctor(obj, &init);
            }
            break;
        case 57:
            obj = Mem_New(0x28, 1, 4);
            if (obj != 0) {
                obj = CBunyipController_Ctor(obj, &init);
            }
            break;
        case 58:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CBubblerController_Ctor(obj, &init);
            }
            break;
        case 59:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CStatPanelController_Ctor(obj, &init);
            }
            break;
        case 60:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CCowthuluController_Ctor(obj, &init);
            }
            break;
        case 61:
            obj = Mem_New(0x34, 1, 4);
            if (obj != 0) {
                obj = CClothingController_Ctor(obj, &init);
            }
            break;
        case 62:
            obj = Mem_New(0x30, 1, 4);
            if (obj != 0) {
                obj = CSetDirtyController_Ctor(obj, &init);
            }
            break;
        case 63:
            obj = Mem_New(0x30, 1, 4);
            if (obj != 0) {
                obj = CDestroySatDishController_Ctor(obj, &init);
            }
            break;
        case 65:
            obj = Mem_New(0x34, 1, 4);
            if (obj != 0) {
                obj = CTreadmillController_Ctor(obj, &init);
            }
            break;
        case 67:
            obj = Mem_New(0x30, 1, 4);
            if (obj != 0) {
                obj = CMoneyMachineController_Ctor(obj, &init);
            }
            break;
        case 64:
            obj = Mem_New(0x38, 1, 4);
            if (obj != 0) {
                obj = CTVController_Ctor(obj, &init);
            }
            break;
        case 66:
            obj = Mem_New(0x28, 1, 4);
            if (obj != 0) {
                obj = CTumbleweedController_Ctor(obj, &init);
            }
            break;
        case 68:
            obj = Mem_New(0x30, 1, 4);
            if (obj != 0) {
                obj = CLotteryTicketController_Ctor(obj, &init);
            }
            break;
        case 69:
            obj = Mem_New(0x3C, 1, 4);
            if (obj != 0) {
                obj = CBlurController_Ctor(obj, &init);
            }
            break;
        case 48:
            obj = Mem_New(0x38, 1, 4);
            if (obj != 0) {
                obj = CRunScriptController_Ctor(obj, &init);
            }
            break;
        case 70:
            obj = Mem_New(0x48, 1, 4);
            if (obj != 0) {
                obj = CFadeController_Ctor(obj, &init);
            }
            break;
        case 71:
            obj = Mem_New(0x58, 1, 4);
            if (obj != 0) {
                obj = CScaleController_Ctor(obj, &init);
            }
            break;
        case 72:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CYetiStatueController_Ctor(obj, &init);
            }
            break;
        case 73:
            obj = Mem_New(0x28, 1, 4);
            if (obj != 0) {
                obj = CRebootAIController_Ctor(obj, &init);
            }
            break;
        case 74:
            obj = Mem_New(0x2C, 1, 4);
            if (obj != 0) {
                obj = CMoneyController_Ctor(obj, &init);
            }
            break;
        case 75:
            obj = Mem_New(0x4C, 1, 4);
            if (obj != 0) {
                obj = CNotGoonCommanderController_Ctor(obj, &init);
            }
            break;
        case 0:
        default:
            break;
    }
    return obj;
}
