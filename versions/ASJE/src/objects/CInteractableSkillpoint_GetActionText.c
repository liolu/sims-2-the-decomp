#include "m2c.h"

M2C_UNK Text_GetString(s32);

/* Always returns "Pick Up" (text 0x736). */
void CInteractableSkillpoint_GetActionText(void) {
    Text_GetString(0x736);
}
