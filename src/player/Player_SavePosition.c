/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

/* Saves the position and facing of actor actor at player+0x2130, before leaving the map for another menu. */
void Player_SavePosition(u8 *player, u8 *actor) {
    volatile s32 scratch[4];
    u8 *srcPos;
    s32 coord;

    srcPos                           = (u8 *) &((CActor *) actor)->pos.x;
    player                           = player + 0x2000;
    coord                            = *(s32 *) srcPos;
    scratch[1]                       = coord;
    ((PlayerData *) player)->unk_130 = coord;
    coord                            = *(s32 *) (srcPos + 4);
    scratch[2]                       = coord;
    ((PlayerData *) player)->unk_134 = coord;
    coord                            = *(s32 *) (srcPos + 8);
    scratch[3]                       = coord;
    ((PlayerData *) player)->unk_138 = coord;
    coord                            = ((CActor *) actor)->rot.y;
    scratch[0]                       = coord;
    ((PlayerData *) player)->unk_13C = coord;
}
