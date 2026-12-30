/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Profile {
    u8 pad0[0x1C];
    u8 name[0x14];
} Profile; /* 0x30 */

typedef struct SaveState {
    u8 pad0[8];
    Profile profiles[3];
    u8 pad98[0xC];
    s32 current;
} SaveState;

typedef struct ParentParam {
    u16 *gameInfo;
    u16 gameInfoLen;
    u16 pad6;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 pad1A[12];
    u16 unk32;
    u16 unk34;
    u16 unk36;
} ParentParam;

void Wireless_DebugPrintf();
u16 WM_GetDispersionBeaconPeriod(void);
s32 strlen(u8 *);
void *Mem_NewArray(s32, s32, s32);
void Mem_Set(void *, s32, u32);
s32 WM_SetParentParameter(void (*)(void *), ParentParam *);
void WH_StateOutSetParentParam(void *);

extern SaveState gLoadSave;
extern ParentParam data_021400c0;
extern u8 data_02135104;
extern u8 data_021356a8;
extern s32 data_02135a44[];
extern s32 data_02135a6c[];
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern u8 data_02135b38;
extern u8 data_02135f74;
extern u8 data_02135f88;
extern u8 data_02140020;
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_02140068;
extern s32 data_0214006c;

/* Hosts a game: mode = mode (4 = data sharing), id = group id, channel = channel, arg3 = maximum clients;
 * broadcasts the profile name. */
s32 WH_ParentConnect(s32 mode, u16 id, u16 channel, u16 arg3, u8 arg4) {
    u32 i;
    s32 result;
    s32 errName;
    enum {
        THREE = 3
    } three;
    enum {
        NINE = 9
    } nine;

    data_02140068 = mode;
    data_02140020 = arg4;
    Wireless_DebugPrintf(&data_02135b2c, data_02135a44[gWhSysState]);
    three       = THREE;
    gWhSysState = three;
    Wireless_DebugPrintf(&data_02135b34, data_02135a44[three]);
    data_021400c0.unkC        = id;
    data_021400c0.unk32       = channel;
    data_021400c0.unk18       = WM_GetDispersionBeaconPeriod();
    data_021400c0.unk34       = 0x200;
    data_021400c0.unk36       = 0x7C;
    data_021400c0.unk16       = 0;
    data_021400c0.unk12       = 0;
    data_021400c0.unkE        = 1;
    data_021400c0.unk10       = arg3;
    data_021400c0.unk14       = mode == 2 ? 1 : 0;
    data_021400c0.gameInfo    = Mem_NewArray((strlen(gLoadSave.profiles[gLoadSave.current].name) + 1) * 2, 3, 0x20);
    data_021400c0.gameInfoLen = (strlen(gLoadSave.profiles[gLoadSave.current].name) + 1) * 2;
    Mem_Set(data_021400c0.gameInfo, 0, data_021400c0.gameInfoLen);
    for (i = 0; i < data_021400c0.gameInfoLen / sizeof(u16); i++) {
        data_021400c0.gameInfo[i] = gLoadSave.profiles[gLoadSave.current].name[i];
    }
    switch (mode) {
        case 0:
        case 2:
        case 4:
            Wireless_DebugPrintf(&data_02135f88, &data_021356a8, gWhSysState);
            gWhStep = 0x20;
            Wireless_DebugPrintf(&data_02135b2c, data_02135a44[gWhSysState]);
            three       = THREE;
            gWhSysState = three;
            Wireless_DebugPrintf(&data_02135b34, data_02135a44[three]);
            result = WM_SetParentParameter(WH_StateOutSetParentParam, &data_021400c0);
            if (result != 2) {
                if (result >= 0 && (u32) result < 0x17) {
                    errName = data_02135a6c[result];
                } else {
                    errName = (s32) &data_02135104;
                }
                Wireless_DebugPrintf(&data_02135f74, &data_021356a8, errName);
                if (gWhSysState != 9) {
                    data_0214006c = result;
                }
                Wireless_DebugPrintf(&data_02135b2c, data_02135a44[gWhSysState]);
                nine        = NINE;
                gWhSysState = nine;
                Wireless_DebugPrintf(&data_02135b34, data_02135a44[nine]);
                return 0;
            }
            return 1;
        default:
            Wireless_DebugPrintf(&data_02135b38, mode);
            return 0;
    }
}
