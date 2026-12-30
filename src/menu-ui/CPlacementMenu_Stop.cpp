/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 a, b, c, d;
} E4;
typedef struct {
    E4 e[21];
    s32 cnt;
} Q;
struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" {
extern u8 data_0212776c;
extern u8 gRoomGridFiles;
extern u8 gScreen;
extern u8 gActorLists;
extern GameWorld *gWorld;
extern u8 gState;
void RomBin_Unload(u16 v);
void Bg_ResetAllLayers(void);
void ActorList_DestroyAll(u8 *p);
void CControllerManager_KillByType(u8 *p, s32 a, s32 b);
s32 State_GetFlag(u8 *p, s32 a);
void State_SetFlag(u8 *p, s32 a, s32 b);
void CPlacementMenu_Stop(u8 *arg0);
}

/* Closes the placement menu: releases the plan files, destroys buttons and sprites; in room 0x11, sets flag 0x23
 * if object 0x24 is placed. */
extern "C" void CPlacementMenu_Stop(u8 *self) {
    volatile s32 pad;
    s32 i;
    u8 *save;
    u8 *room;
    s32 n;
    s32 j;
    Q *q;

    RomBin_Unload(*(u16 *) ((u8 *) &data_0212776c + 2 + (((CPlacementMenu *) self)->roomType << 2)));
    RomBin_Unload(*(u16 *) ((u8 *) &gRoomGridFiles + (((CPlacementMenu *) self)->roomType << 1)));

    for (i = 0; i < 6; i++) {
        VA *o = ((VA **) (self + 0xcc))[i];
        if (o != 0) {
            o->f1();
        }
    }
    for (i = 0; i < 14; i++) {
        VA *o = ((VA **) (self + 0xe4))[i];
        if (o != 0) {
            o->f1();
        }
    }
    for (i = 0; i < 6; i++) {
        VA *o = ((VA **) (self + 0x124))[i];
        if (o != 0) {
            o->f1();
        }
    }
    if (((VA **) (self + 0x120))[0] != 0) {
        ((VA **) (self + 0x120))[0]->f1();
    }
    if (((VA **) (self + 0x13c))[0] != 0) {
        ((VA **) (self + 0x13c))[0]->f1();
    }

    Bg_ResetAllLayers();
    n = *(s32 *) &gScreen;
    ActorList_DestroyAll((u8 *) &gActorLists + 0x34 * n);
    CControllerManager_KillByType(((u8 *) gWorld->player) + 0xe0, 8, 0);

    if (gWorld->roomId == 0x11) {
        if (State_GetFlag(*(u8 **) &gState, 0x23) == 0) {
            save = *(u8 **) &gState;
            room = save + 0x41f8;
            n    = *(s32 *) (room + 0x2e0);
            room = room + n * 0x58;
            i    = 0;
            j    = ((Q *) room)->cnt;
            if (j > 0) {
                do {
                    if (((Q *) room)->e[i].a == 0x24) {
                        State_SetFlag(save, 0x23, 1);
                        break;
                    }
                    i++;
                } while (i < j);
            }
        }
    }
    *(u8 *) (*(u8 **) &gState + 0x2000 + 0x1d8) = 1;
}
