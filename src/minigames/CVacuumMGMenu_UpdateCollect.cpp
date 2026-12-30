/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};
typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8x4;
typedef struct {
    u32 w[19];
} Blk76;
extern "C" {

extern u16 data_ov017_0214c4a0;
extern u16 data_ov017_0214c498;
extern u8 data_ov017_0214c66c;
extern u8 data_ov017_0214c4b0;
extern u16 data_ov017_0214c49c;
void *CActorSprite_PlayAnimScript(void *, u16, s32);
s32 ObjectDef_GetEntry(s32);
void CActorSprite_SetResource(void *, s32);
void Bg_LoadFileWithControl(U16One, u16, s32, s32, s32, s32, s32, U16Pair, U8x4, s32);
void Bg_SetControlHidden(s32, U16One);
void CVacuumMGMenu_CollectObject(void *);

/* Drops the chosen object into the chute, plays the 19 frames of the background animation, then calls the
 * collection and shows the object again at the bottom right. */
void CVacuumMGMenu_UpdateCollect(u8 *self) {
    s32 frame[17];
    Blk76 fileTable;
    u8 *sprite;
    u8 *held;
    s32 animFrame;
    s32 z;
    s32 speed;
    u8 *bytePtr;
    u16 *halfPtr;

    if (((CVacuumMGMenu *) self)->resetTimer != 0) {
        ((CVacuumMGMenu *) self)->resetTimer = ((CVacuumMGMenu *) self)->resetTimer - 1;
        if (((CVacuumMGMenu *) self)->resetTimer == 0) {
            sprite = ((CVacuumMGMenu *) self)->collectedSprite;
            if (sprite != 0) {
                if (sprite != 0) {
                    ((VA *) sprite)->f1();
                }
            }
            ((CVacuumMGMenu *) self)->collectedSprite = 0;
            CActorSprite_PlayAnimScript((void *) ((CVacuumMGMenu *) self)->chuteSprite, data_ov017_0214c4a0, 0);
        }
    }
    if (((CVacuumMGMenu *) self)->isCollecting == 0) {
        return;
    }
    sprite = ((CVacuumMGMenu *) self)->collectedSprite;
    if (sprite != 0) {
        frame[6] = frame[0] = 0;
        if (*(s32 *) (sprite + 0x64) != frame[0]) {
            speed                    = *(volatile s32 *) (sprite + 0x64);
            frame[7]                 = speed;
            *(s32 *) (sprite + 0x54) = *(s32 *) (sprite + 0x54) + speed;
        }
        frame[8] = frame[1] = 0xad000;
        held                = ((CVacuumMGMenu *) self)->collectedSprite;
        if (*(s32 *) (held + 0x54) >= frame[1]) {
            frame[9] = frame[2]    = 0;
            *(s32 *) (held + 0x64) = 0;
            CActorSprite_SetResource((void *) ((CVacuumMGMenu *) self)->collectedSprite,
                                     ObjectDef_GetEntry(*(u16 *) (self + 0x100 + 0x5e)));
            held                = ((CVacuumMGMenu *) self)->collectedSprite;
            *(u32 *) (held + 4) = *(u32 *) (held + 4) & ~1;
            CActorSprite_PlayAnimScript((void *) ((CVacuumMGMenu *) self)->chuteSprite, data_ov017_0214c498, 0);
        }
    }
    animFrame = ((CVacuumMGMenu *) self)->dropAnimFrame;
    if (animFrame == 0) {
        return;
    }
    frame[10] = frame[3] = 0xad000;
    if (*(s32 *) (((CVacuumMGMenu *) self)->collectedSprite + 0x54) < frame[3]) {
        return;
    }
    fileTable = *(Blk76 *) &data_ov017_0214c66c;
    if (animFrame == 0x13) {
        bytePtr    = (u8 *) &frame[14];
        bytePtr[0] = 0;
        bytePtr[1] = 0;
        bytePtr[2] = 0;
        halfPtr    = (u16 *) &frame[13];
        bytePtr[3] = 0;
        halfPtr[0] = 0;
        halfPtr[1] = 0;
        Bg_LoadFileWithControl(*(U16One *) (&data_ov017_0214c4b0 + ((CVacuumMGMenu *) self)->bgBufferIndex * 2), 0x2106, 1, 0,
                               0x20, 0x20, 0, (*(U16Pair *) &frame[13]), (*(U8x4 *) &frame[14]), 1);
        Bg_SetControlHidden(2, *(U16One *) (&data_ov017_0214c4b0 + ((CVacuumMGMenu *) self)->bgBufferIndex * 2));
        ((CVacuumMGMenu *) self)->dropAnimFrame = 0;
        ((CVacuumMGMenu *) self)->isCollecting  = 0;
        CVacuumMGMenu_CollectObject(self);
        held                                                        = ((CVacuumMGMenu *) self)->collectedSprite;
        *(u32 *) (held + 4)                                         = *(u32 *) (held + 4) | 1;
        frame[4]                                                    = 0xe7000;
        frame[11]                                                   = 0xe7000;
        *(s32 *) (((CVacuumMGMenu *) self)->collectedSprite + 0x50) = 0xe7000;
        frame[5]                                                    = 0xa6000;
        frame[12]                                                   = 0xa6000;
        *(s32 *) (((CVacuumMGMenu *) self)->collectedSprite + 0x54) = 0xa6000;
        ((CVacuumMGMenu *) self)->resetTimer                        = 10;
        CActorSprite_PlayAnimScript((void *) ((CVacuumMGMenu *) self)->chuteSprite, data_ov017_0214c49c, 0);
    } else {
        bytePtr    = (u8 *) &frame[16];
        bytePtr[0] = 0;
        bytePtr[1] = 0;
        bytePtr[2] = 0;
        halfPtr    = (u16 *) &frame[15];
        bytePtr[3] = 0;
        halfPtr[0] = 0;
        halfPtr[1] = 0;
        Bg_LoadFileWithControl(*(U16One *) (&data_ov017_0214c4b0 + ((CVacuumMGMenu *) self)->bgBufferIndex * 2),
                               (u16) fileTable.w[((CVacuumMGMenu *) self)->dropAnimFrame], 1, 0, 0x20, 0x20, 0,
                               (*(U16Pair *) &frame[15]), (*(U8x4 *) &frame[16]), 1);
    }
    if (((CVacuumMGMenu *) self)->isCollecting == 0) {
        return;
    }
    Bg_SetControlHidden(2, *(U16One *) (&data_ov017_0214c4b0 + ((CVacuumMGMenu *) self)->bgBufferIndex * 2));
    ((CVacuumMGMenu *) self)->bgBufferIndex = ((CVacuumMGMenu *) self)->bgBufferIndex == 0 ? 1 : 0;
    ((CVacuumMGMenu *) self)->dropAnimFrame = ((CVacuumMGMenu *) self)->dropAnimFrame + 1;
}
}
