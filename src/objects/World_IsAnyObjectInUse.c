/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Screen_PushCurrent(s32);
extern void Screen_PopCurrent(void);
extern u8 *CListManager_GetHead(u8 *);
extern u8 gScreen;
extern u8 gActorLists;

/* Returns 1 if an interactive object (type 0x0B, subtype 3) of the main screen is being used (+0x134 non null). */
s32 World_IsAnyObjectInUse(void) {
    u8 *listNode;
    Screen_PushCurrent(0);
    listNode = CListManager_GetHead(&gActorLists + (*(s32 *) &gScreen) * 0x34);
    if (listNode != 0) {
        do {
            u8 *actor = *(u8 **) listNode;
            if (*(u16 *) (actor + 0xE) == 3 && *(u16 *) (actor + 0xC) == 0xB && *(s32 *) (actor + 0x134) != 0) {
                Screen_PopCurrent();
                return 1;
            }
            listNode = *(u8 **) (listNode + 4);
        } while (listNode != 0);
    }
    Screen_PopCurrent();
    return 0;
}
