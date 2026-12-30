/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Adds a point, 10 maximum, to skill skill: 0 creativity, 1 business, 2 body, 3 charisma, 4 mechanical (State+0x5B
 * and on). */
void Player_AddSkillPoint(s32 player, s32 skill) {
    s32 skillBase;
    skillBase                   = player + 0x43;
    *(u8 *) (skillBase + skill) = *(u8 *) (skillBase + skill) + 1;
    if ((u32) * (u8 *) (skillBase + skill) > 0xAU) {
        *(u8 *) (skillBase + skill) = 0xA;
    }
}
