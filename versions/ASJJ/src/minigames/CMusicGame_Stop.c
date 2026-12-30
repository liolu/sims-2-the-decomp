/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 a, b, c;
} V3;
void CMusicGame_StopAudio(void *);
void Bg_ResetAllLayers(void);
void Mem_Delete(s32);
void Mem_DeleteArray(s32);
void SpriteGroup_Dtor(s32);
void BitStream_Dtor(s32);
void PM_SetAmp(s32);
void Sound_SetMasterVolume(u8);
void Music_SetVolume(u8);
void Sound_SetSoftwareVoiceCount(s32);
void SoundFilter_MakeNone(void *);
void Sound_SetOutputFilter(V3);

/* Closes the music mixer: stops the audio thread, frees recordings and samples unless they go to the save screen,
 * then restores volumes, voices and filter. */
void CMusicGame_Stop(CMusicGame *self) {
    V3 filter;
    s32 object;
    s32 i;
    if ((self->mixerFlags & 0x20) == 0) {
        self->mixerFlags |= 1;
    }
    CMusicGame_StopAudio(self);
    Bg_ResetAllLayers();
    object = (s32) self->sprites;
    if (object != 0) {
        SpriteGroup_Dtor(object);
        Mem_Delete(object);
    }
    if ((s32) self->sessionBackup == 0) {
        if (self->gameMode == 0) {
            Mem_DeleteArray(self->sampleBufferA);
            Mem_DeleteArray(self->sampleBufferB);
            for (i = 0; i < 2; i++) {
                Mem_DeleteArray(((s32 *) &self->micBufferA)[i]);
            }
            Mem_DeleteArray(self->mixerRecordStart);
        }
        object = self->bitStream;
        if (object != 0) {
            BitStream_Dtor(object);
            Mem_Delete(object);
        }
        Mem_DeleteArray(self->keyboardRecordStart);
    }
    PM_SetAmp(0);
    Sound_SetMasterVolume(self->savedVolume);
    Music_SetVolume(self->savedMusicVolume);
    Sound_SetSoftwareVoiceCount(0x10);
    SoundFilter_MakeNone(&filter);
    Sound_SetOutputFilter(filter);
}
