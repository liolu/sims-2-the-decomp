/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 gState;
extern u8 gNpcVoiceSounds;
extern u8 gNpcSocialVoices;

/* Returns the voice {sound, delay} of NPC npc for social action socialAction and moment y, from table
 * gNpcSocialVoices. Everyone talks like Pepper Pete on September 19. */
void *Npc_GetSocialVoice(u8 *npc, s32 socialAction, s32 y) {
    u8 *date;
    s32 voiceOffset;
    if (socialAction >= 15) {
        socialAction = socialAction % 3;
    }
    date = *(u8 **) &gState + 0x47F0;
    if (*(s32 *) (date + 4) == 9) {
        if ((u16) * (s32 *) (date + 8) == 0x13) {
            return *(u8 **) (&gNpcVoiceSounds + 0x144) + (socialAction << 4) + (y << 2);
        }
    }
    voiceOffset = *(u16 *) (npc + 0x18) * 0x14;
    return *(u8 **) (&gNpcSocialVoices + voiceOffset) + (socialAction << 4) + (y << 2);
}
