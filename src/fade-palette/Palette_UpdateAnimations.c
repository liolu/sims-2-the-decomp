/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0203f514Node {
    s32 unk_00;
    struct Func0203f514Node *unk_04;
} Func0203f514Node;

M2C_UNK Palette_UpdateAnimation(s32);
void *CListManager_GetHead();

/* Updates all palette animations of the list (one list per screen, gPaletteAnims). */
void Palette_UpdateAnimations(void) {
    Func0203f514Node *node;

    node = CListManager_GetHead();
    if (node == NULL) {
        return;
    }
    do {
        Palette_UpdateAnimation(node->unk_00);
        node = node->unk_04;
    } while (node != NULL);
}
