/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Palette_UpdateAnimation(s32);
void *CListManager_GetHead();

/* Updates all palette animations of the list (one list per screen, gPaletteAnims). */
void Palette_UpdateAnimations(void) {
    void *node;

    node = CListManager_GetHead();
    if (node == NULL) {
        return;
    }
    do {
        Palette_UpdateAnimation(M2C_FIELD(node, s32 *, 0));
        node = M2C_FIELD(node, void **, 4);
    } while (node != NULL);
}
