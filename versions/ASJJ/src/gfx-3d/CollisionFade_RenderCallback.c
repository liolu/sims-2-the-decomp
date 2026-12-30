/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"
typedef struct {
    u8 val;
    u8 n;
    u8 pad;
    u8 keys[17];
} Sub;
typedef struct {
    u8 pad0[4];
    Sub *subs;
    u8 pad8;
    u8 count;
    u8 a;
    u8 b;
    u8 c;
} Info;
typedef struct {
    u8 pad[0x2c];
    Info *info;
} X;
typedef struct {
    u8 pad[0xc];
    u32 bits;
} Y;
typedef struct {
    u8 pad0[4];
    X *x;
    u32 flags;
    u8 pad[0xa0];
    u8 id;
    u8 pad2[3];
    Y *y;
} Obj;

static inline int Find(Sub *s, u8 key, u32 *v) {
    int j;
    for (j = 0; j < s->n; j++) {
        if (key == s->keys[j]) {
            *v = s->val;
            return 1;
        }
    }
    return 0;
}

static inline int Lookup(Info *info, int id, u32 *v) {
    int i;
    for (i = 0; i < info->count; i++) {
        if (Find(&info->subs[i], id, v)) {
            if (info->a == id || info->b == id) {
                if (info->c) {
                    if (*v > 13) {
                        *v = 13;
                    }
                } else {
                    if (*v > 0) {
                        *v = 0;
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}

/* Callback run before each scenery material: if the current node belongs to a CollisionN_M group, replaces the
 * polygon alpha with the group's (0 to 31). */
void CollisionFade_RenderCallback(Obj *renderState) {
    Info *info = renderState->x->info;
    int nodeId;
    u32 alphaValue = 0x1f;
    if (renderState->flags & 4) {
        nodeId = renderState->id;
    } else {
        nodeId = -1;
    }
    if (Lookup(info, nodeId, &alphaValue)) {
        renderState->y->bits = (renderState->y->bits & ~0x1f0000) | (alphaValue << 16);
    }
}
