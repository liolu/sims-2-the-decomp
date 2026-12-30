/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 x;
    s32 y;
} V2;

/* Sets the slider track: X limits (+0x94, +0x98), Y limits (+0x9C, +0xA0) and vertical flag (+0xA8 bit 0). */
void IActorStylusSlider_SetTrack(void *self, u8 trackFlags, V2 start, V2 end) {
    u8 *slider = (u8 *) self;
    s32 t;
    s32 bx;
    s32 ax;
    volatile V2 l1;
    volatile V2 l2;
    volatile V2 l3;
    volatile V2 l4;

    *(volatile u8 *) (slider + 0xA8) = trackFlags;
    if (*(volatile u8 *) (slider + 0xA8) & 1) {
        if (((volatile V2 *) &start)->y < ((volatile V2 *) &end)->y) {
            t                                        = ((volatile V2 *) &start)->x;
            l1.x                                     = t;
            ((IActorStylusSlider *) slider)->scale.y = t;
            ((IActorStylusSlider *) slider)->scale.z = ((volatile V2 *) &end)->x;
            t                                        = ((volatile V2 *) &start)->y;
            l1.y                                     = t;
            ((IActorStylusSlider *) slider)->unk_9C  = t;
            ((IActorStylusSlider *) slider)->unk_A0  = ((volatile V2 *) &end)->y;
            return;
        } else {
            ((IActorStylusSlider *) slider)->scale.y = ((volatile V2 *) &end)->x;
            t                                        = ((volatile V2 *) &start)->x;
            l2.x                                     = t;
            ((IActorStylusSlider *) slider)->scale.z = t;
            ((IActorStylusSlider *) slider)->unk_9C  = ((volatile V2 *) &end)->y;
            t                                        = ((volatile V2 *) &start)->y;
            l2.y                                     = t;
            ((IActorStylusSlider *) slider)->unk_A0  = t;
            return;
        }
    }
    ax = ((volatile V2 *) &start)->x;
    bx = ((volatile V2 *) &end)->x;
    if (ax < bx) {
        t                                        = ((volatile V2 *) &start)->x;
        l3.x                                     = t;
        ((IActorStylusSlider *) slider)->scale.y = t;
        ((IActorStylusSlider *) slider)->scale.z = ((volatile V2 *) &end)->x;
        t                                        = ((volatile V2 *) &start)->y;
        l3.y                                     = t;
        ((IActorStylusSlider *) slider)->unk_9C  = t;
        ((IActorStylusSlider *) slider)->unk_A0  = ((volatile V2 *) &end)->y;
        return;
    }
    ((IActorStylusSlider *) slider)->scale.y = bx;
    t                                        = ((volatile V2 *) &start)->x;
    l4.x                                     = t;
    ((IActorStylusSlider *) slider)->scale.z = t;
    ((IActorStylusSlider *) slider)->unk_9C  = ((volatile V2 *) &end)->y;
    t                                        = ((volatile V2 *) &start)->y;
    l4.y                                     = t;
    ((IActorStylusSlider *) slider)->unk_A0  = t;
}
