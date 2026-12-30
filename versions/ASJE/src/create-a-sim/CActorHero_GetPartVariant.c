/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 gHeroPartBaseNodes;
typedef struct {
    u8 a, b, c, d;
} B4;

/* Returns the displayed variant of a body part (visible node at +0x23C minus base node): 0 hair, 1 top, 2 bottom,
 * 3 head. */
s32 CActorHero_GetPartVariant(u8 *self, s32 part) {
    B4 baseNodes = *(B4 *) &gHeroPartBaseNodes;
    return (self[part + 572] - ((u8 *) &baseNodes)[part]) & 0xFF;
}
