/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern "C" void ControllerParams_Copy(void *a);

/* Configures the waypoint path controller (type 0x1B): copies destination (+0x10), aimed actor (+0x1C), moved
 * actor (+0x20), arrival radius (+0x24), speed (+0x28), animation (+0x2C) and options (+0x2E to +0x33). */
extern "C" void CWaypointController_SetParams(void *self, void *params) {
    u8 *ctrl = (u8 *) self;
    u8 *src  = (u8 *) params;
    volatile s32 tmp[5];
    s32 v;
    ControllerParams_Copy(ctrl + 0x18);
    v                                        = *(s32 *) (src + 0x10);
    tmp[2]                                   = v;
    ((CWaypointController *) ctrl)->unk_28   = v;
    v                                        = *(s32 *) (src + 0x14);
    tmp[3]                                   = v;
    ((CWaypointController *) ctrl)->unk_2C   = v;
    v                                        = *(s32 *) (src + 0x18);
    tmp[4]                                   = v;
    ((CWaypointController *) ctrl)->unk_30   = v;
    ((CWaypointController *) ctrl)->unk_34   = *(s32 *) (src + 0x1C);
    v                                        = *(s32 *) (src + 0x24);
    tmp[0]                                   = v;
    ((CWaypointController *) ctrl)->unk_3C   = v;
    ((CWaypointController *) ctrl)->unk_46   = *(u8 *) (src + 0x2E);
    ((CWaypointController *) ctrl)->unk_44   = *(u16 *) (src + 0x2C);
    v                                        = *(s32 *) (src + 0x28);
    tmp[1]                                   = v;
    ((CWaypointController *) ctrl)->unk_40   = v;
    *(s32 *) (ctrl + 0x38)                   = *(s32 *) (src + 0x20);
    ((CWaypointController *) ctrl)->unk_47   = *(u8 *) (src + 0x2F);
    ((CWaypointController *) ctrl)->unk_48   = *(u8 *) (src + 0x30);
    ((CWaypointController *) ctrl)->unk_49   = *(u8 *) (src + 0x31);
    ((CWaypointController *) ctrl)->unk_4A   = *(u8 *) (src + 0x32);
    ((CWaypointController *) ctrl)->keepFade = *(u8 *) (src + 0x33);
}
