/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct H {
    u8 p0[0x2c];
    s32 f2c;
    u16 f30;
    u8 p32[3];
    u8 f35;
    u8 f36;
    u8 p37[5];
    u16 f3c;
    u8 p3e[0x4c - 0x3e];
} H;
typedef struct W {
    u8 p0[0xa0c];
    H h[10];
    u8 fd04;
    u8 fd05;
    u16 fd06;
    u8 fd08;
} W;
typedef struct S {
    s32 a;
    s32 b;
    s32 p8;
    u8 c;
} S;
typedef struct G {
    u8 p0[0x2f60];
    S s;
} G;
typedef struct T {
    u8 p0[0xda8];
    s32 fda8;
} T;
extern G *gState;
extern T *gGame;
void Screen_PushCurrent(s32);
void CHudDisplay_ShowNotification(s32, s32, s32);
void Screen_PopCurrent(void);

/* Decrements the counter of quest questId of NPC npcId (-1 = all); at zero, reward of 150 and text 0x96B (vermin
 * chased away). */
void Npc_CountVerminCaught(W *npcList, s32 questId, u32 npcId) {
    u8 i;
    G *state;
    S *wallet;
    s32 hud;

    for (i = 0; i < 10; i++) {
        if (npcList->h[i].f35 != 0 && questId == npcList->h[i].f2c && (npcId == -1 || npcId == npcList->h[i].f30)) {
            npcList->h[i].f3c--;
            if (npcList->h[i].f3c == 0) {
                state  = gState;
                wallet = &state->s;
                state->s.a += 150;
                if (state->s.a > 999999) {
                    wallet->a = 999999;
                } else if (state->s.a < 0) {
                    wallet->a = 0;
                }
                wallet->c = 1;
                wallet->b += 150;
                if (wallet->b > 999999 || wallet->b < 0) {
                    wallet->b = 999999;
                }
                npcList->h[(u32) i].f35 = 0;
                npcList->fd08           = 1;
                hud                     = gGame->fda8;
                Screen_PushCurrent(0);
                CHudDisplay_ShowNotification(hud + 0x24, 0x96b, 0x973);
                Screen_PopCurrent();
            }
        }
    }
}
