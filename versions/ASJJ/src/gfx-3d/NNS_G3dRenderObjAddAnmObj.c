/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void updateHintVec_(M2C_UNK, M2C_UNK);
void addLink_(M2C_UNK, M2C_UNK);

/* Adds animation anmObj to render object renderObj, in the material, joint or visibility list depending on its
 * type. */
void NNS_G3dRenderObjAddAnmObj(s32 renderObj, s32 anmObj) {
    u8 category;

    category = *M2C_FIELD(anmObj, u8 **, 8);
    switch (category) {                              /* irregular */
        case 0x4D:
            updateHintVec_(renderObj + 0x3C, anmObj);
            addLink_(renderObj + 8, anmObj);
            return;
        case 0x4A:
            updateHintVec_(renderObj + 0x44, anmObj);
            addLink_(renderObj + 0x10, anmObj);
            return;
        case 0x56:
            updateHintVec_(renderObj + 0x4C, anmObj);
            addLink_(renderObj + 0x18, anmObj);
            return;
    }
}
