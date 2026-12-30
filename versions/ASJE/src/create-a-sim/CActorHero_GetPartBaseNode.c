/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u8 a, b, c, d;
} B4;
extern B4 gHeroPartBaseNodes;

/* Returns the first model node of a body part, read from gHeroPartBaseNodes: 1 hair, 0xE torso, 0xA legs, 9 head. */
u8 CActorHero_GetPartBaseNode(s32 part) {
    B4 baseNodes = gHeroPartBaseNodes;
    return ((u8 *) &baseNodes)[part];
}
