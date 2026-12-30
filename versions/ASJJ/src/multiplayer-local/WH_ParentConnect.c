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
extern ParentParam data_0213fd20;
extern u8 data_02134d30;
extern u8 data_021352d4;
extern s32 data_02135670[];
extern s32 data_02135698[];
extern u8 data_02135758;
extern u8 data_02135760;
extern u8 data_02135764;
extern u8 data_02135ba0;
extern u8 data_02135bb4;
extern u8 data_0213fc88;
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_0213fcd0;
extern s32 data_0213fcd4;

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

    data_0213fcd0 = mode;
    data_0213fc88 = arg4;
    Wireless_DebugPrintf(&data_02135758, data_02135670[gWhSysState]);
    three       = THREE;
    gWhSysState = three;
    Wireless_DebugPrintf(&data_02135760, data_02135670[three]);
    data_0213fd20.unkC        = id;
    data_0213fd20.unk32       = channel;
    data_0213fd20.unk18       = WM_GetDispersionBeaconPeriod();
    data_0213fd20.unk34       = 0x200;
    data_0213fd20.unk36       = 0x7C;
    data_0213fd20.unk16       = 0;
    data_0213fd20.unk12       = 0;
    data_0213fd20.unkE        = 1;
    data_0213fd20.unk10       = arg3;
    data_0213fd20.unk14       = mode == 2 ? 1 : 0;
    data_0213fd20.gameInfo    = Mem_NewArray((strlen(gLoadSave.profiles[gLoadSave.current].name) + 1) * 2, 3, 0x20);
    data_0213fd20.gameInfoLen = (strlen(gLoadSave.profiles[gLoadSave.current].name) + 1) * 2;
    Mem_Set(data_0213fd20.gameInfo, 0, data_0213fd20.gameInfoLen);
    for (i = 0; i < data_0213fd20.gameInfoLen / sizeof(u16); i++) {
        data_0213fd20.gameInfo[i] = gLoadSave.profiles[gLoadSave.current].name[i];
    }
    switch (mode) {
        case 0:
        case 2:
        case 4:
            Wireless_DebugPrintf(&data_02135bb4, &data_021352d4, gWhSysState);
            gWhStep = 0x20;
            Wireless_DebugPrintf(&data_02135758, data_02135670[gWhSysState]);
            three       = THREE;
            gWhSysState = three;
            Wireless_DebugPrintf(&data_02135760, data_02135670[three]);
            result = WM_SetParentParameter(WH_StateOutSetParentParam, &data_0213fd20);
            if (result != 2) {
                if (result >= 0 && (u32) result < 0x17) {
                    errName = data_02135698[result];
                } else {
                    errName = (s32) &data_02134d30;
                }
                Wireless_DebugPrintf(&data_02135ba0, &data_021352d4, errName);
                if (gWhSysState != 9) {
                    data_0213fcd4 = result;
                }
                Wireless_DebugPrintf(&data_02135758, data_02135670[gWhSysState]);
                nine        = NINE;
                gWhSysState = nine;
                Wireless_DebugPrintf(&data_02135760, data_02135670[nine]);
                return 0;
            }
            return 1;
        default:
            Wireless_DebugPrintf(&data_02135764, mode);
            return 0;
    }
}
