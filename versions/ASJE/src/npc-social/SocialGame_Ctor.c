/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

void Vec3_Clear(void *);
void Vec3_CtorZero(void *);
void Fx_FromInt(void *, s32);
void Vec3_Set(void *, void *, void *, void *);
void Mtx_CtorEmpty(void *);
void CNPCMoodMeter_Ctor(void *);
void Mem_Set(void *, s32, s32);
s32 Random_GetUpTo(s32);
void SocialGame_SetMode(void *, s32);

/* Constructor of the social game state (0x124 bytes): hero = player (+0x1C), target = NPC (+0x20); keeps the NPC
 * record at +0xBC and starts in mode 0. */
void *SocialGame_Ctor(u8 *arg0, s32 hero, u8 *target) {
    u8 vecArgs[0x10];
    u8 *record;

    *(s32 *) (arg0 + 0x18) = 0;
    *(s32 *) (arg0 + 0x1C) = hero;
    *(u8 **) (arg0 + 0x20) = target;
    Vec3_Clear(arg0 + 0x24);
    Vec3_CtorZero(arg0 + 0x30);
    Fx_FromInt(vecArgs + 0x8, 1);
    Fx_FromInt(vecArgs + 0x4, 1);
    Fx_FromInt(vecArgs + 0x0, 1);
    Vec3_Set(arg0 + 0x3C, vecArgs + 0x0, vecArgs + 0x4, vecArgs + 0x8);
    Mtx_CtorEmpty(arg0 + 0x48);
    *(u8 *) (arg0 + 0x88)  = 1;
    *(s32 *) (arg0 + 0x8C) = 0;
    *(s32 *) (arg0 + 0x90) = 0;
    *(s32 *) (arg0 + 0x94) = 0;
    CNPCMoodMeter_Ctor(arg0 + 0x9C);
    *(s32 *) (arg0 + 0xC4)  = 0;
    *(s32 *) (arg0 + 0xCC)  = 0;
    *(u8 *) (arg0 + 0xD0)   = 0;
    *(s32 *) (arg0 + 0x10C) = 0;
    *(s32 *) (arg0 + 0x110) = 0;
    *(s32 *) (arg0 + 0x114) = 0;
    *(s32 *) (arg0 + 0x118) = 0;
    *(s32 *) (arg0 + 0x11C) = 0;
    *(s32 *) (arg0 + 0x120) = 0;
    record                  = (u8 *) gState->npcs;
    record                  = record + *(u16 *) (*(u8 **) (arg0 + 0x20) + 0xA) * 0x2C;
    *(u8 **) (arg0 + 0xBC)  = record;
    record                  = *(u8 **) (arg0 + 0xBC);
    record[0x28]            = record[0x28] | 1;
    Mem_Set(arg0 + 0xE4, 0, 0x10);
    Mem_Set(arg0 + 0xF4, 0, 0x10);
    *(s32 *) (arg0 + 0xC8) = Random_GetUpTo(2);
    SocialGame_SetMode(arg0, 0);
    return arg0;
}
