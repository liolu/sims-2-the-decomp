/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

u16 WH_GetBitmap();
void String_Copy(void *, s32);
void WirelessChecksum_FromRandom(void *);
u16 WH_GetCurrentAid(s32);
s32 WirelessSession_Exchange(void *);

extern u8 gLoadSave;
extern u8 data_0213d694;
extern GameState *gState;
extern u16 data_0214001c;

/* Called every frame by main: prepares the player's name, mask and check value, exchanges packets; returns 1 if a
 * player left, 2 if out of sync. */
s32 WirelessSession_Update(void) {
    u8 *session;
    u8 *ownPacket;
    u16 prevMask;
    s32 aid;
    s32 present;
    u16 idx;

    session = gState->wirelessSession;
    if (session != NULL) {
        ownPacket                   = session + 0x420;
        *(u16 *) (ownPacket + 0x24) = WH_GetBitmap();
        String_Copy(ownPacket + 0x14, *(s32 *) ((u8 *) &gLoadSave + 0xA4) * 0x30 + (s32) &data_0213d694);
        WirelessChecksum_FromRandom(ownPacket + 0x1C);
        prevMask      = data_0214001c;
        data_0214001c = *(u16 *) (gState->wirelessSession + 0x244);
        aid           = 0;
        do {
            if (prevMask & (1 << aid)) {
                idx     = aid;
                present = *(u16 *) (gState->wirelessSession + 0x244) & (1 << idx);
                if (present == 0 && aid != WH_GetCurrentAid(present)) {
                    return 1;
                }
            }
            aid += 1;
        } while (aid < 4);
        return WirelessSession_Exchange(gState->wirelessSession);
    }
    data_0214001c = 0;
    return 0;
}
