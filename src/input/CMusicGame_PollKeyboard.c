/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 a;
    u16 b;
} U16Pair;

s32 Stylus_FindRect(s32, U16Pair, void *, s32, u32 *);
void MusicSong_RunKeyboardCommands(s16 *, u8 *);
extern u8 data_0212564c;
extern s32 gStylus;

/* Turns the touch keyboard and keys into commands (note, octave, hold mode), plays them at once and appends them
 * to the keyboard recording when recording. */
void CMusicGame_PollKeyboard(u8 *self) {
    u32 region;
    s16 commands[32];
    // DECL-BEGIN
    u16 released;
    u8 touch;
    u32 copied;
    s32 voice;
    u8 temp_r1_3;
    s32 index;
    u8 *voicePtr;
    u8 newNote;
    u32 copyCount;
    u8 *cmdPtr;
    u16 pressed;
    s32 cmdCount;
    // DECL-END

    if (Stylus_FindRect(gStylus, *(U16Pair *) (self + 0x8CC), &data_0212564c, 0x27,
                        (cmdCount = 0, cmdPtr = (u8 *) commands, &region)) == 0) {
        region = 0x27;
    }
    pressed = ((CMusicGame *) self)->pressedKeys;
    if (((pressed & 0x440) && ((s8) ((CMusicGame *) self)->octaveShift != 1)) ||
        (((released = ((CMusicGame *) self)->releasedKeys) & 0x440) && ((s8) ((CMusicGame *) self)->octaveShift == 1))) {
        cmdPtr[0] = 2;
        cmdPtr[1] = 0;
        cmdPtr += 2;
        cmdCount += 1;
    } else if (((pressed & 0x82) && ((s8) ((CMusicGame *) self)->octaveShift != -1)) ||
               ((released & 0x82) && ((s8) ((CMusicGame *) self)->octaveShift == -1))) {
        cmdPtr[0] = 3;
        cmdPtr[1] = 0;
        cmdPtr += 2;
        cmdCount += 1;
    }
    if (((CMusicGame *) self)->pressedKeys & 0x810) {
        cmdPtr[0] = 9;
        cmdPtr[1] = 0;
        cmdPtr += 2;
        cmdCount += 1;
    } else if ((((CMusicGame *) self)->releasedKeys & 0x810) && !(((CMusicGame *) self)->heldKeys & 0x810)) {
        cmdPtr[0] = 9;
        index     = 0;
        cmdPtr[1] = 0;
        cmdPtr += 2;
        cmdCount += 1;
        do {
            voicePtr  = self + index;
            temp_r1_3 = voicePtr[0x8E3];
            index += 1;
            if (temp_r1_3 == 0xD) {
                voicePtr[0xA60] = 0xD;
            }
        } while (index < 3);
    }
    touch = ((CMusicGame *) self)->touchFlags;
    if ((touch & 2) && (region >= 0x1A) && (region <= 0x27) && (region != ((CMusicGame *) self)->lastRegion)) {
        cmdPtr[0] = 1;
        cmdPtr[1] = (u8) (region - 0x1A);
        voice     = ((CMusicGame *) self)->currentVoice;
        if (((CMusicGame *) self)->unk_8E9 != 0) {
            voice += 1;
            if ((s32) voice >= 3) {
                voice = 0;
            }
        }
        newNote = cmdPtr[1];
        cmdPtr += 2;
        (self + voice)[0xA60] = newNote;
        cmdCount += 1;
    } else if ((touch & 4) && ((self + ((CMusicGame *) self)->currentVoice)[0x8E3] != 0xD)) {
        cmdPtr[0] = 1;
        cmdPtr[1] = 0xD;
        cmdPtr += 2;
        cmdCount += 1;
        if (((CMusicGame *) self)->unk_8E9 == 0) {
            (self + ((CMusicGame *) self)->currentVoice)[0xA60] = 0xD;
        }
    }
    cmdPtr[0] = 0xA;
    cmdPtr[1] = 0;
    MusicSong_RunKeyboardCommands(commands, (u8 *) &((CMusicGame *) self)->keyboardState);
    if (((CMusicGame *) self)->recordState != 2) {
        return;
    }
    copyCount = cmdCount + 1;
    copied    = 0;
    if (copyCount != 0) {
        do {
            cmdPtr = ((CMusicGame *) self)->keyboardRecordPos;
            ((CMusicGame *) self)->keyboardRecordPos += 2;
            cmdPtr[0] = ((u8 *) commands)[copied * 2];
            cmdPtr[1] = ((u8 *) commands)[copied * 2 + 1];
            copied += 1;
        } while (copied < copyCount);
    }
    index                                       = 0;
    ((CMusicGame *) self)->keyboardRecordLength = (u16) (((CMusicGame *) self)->keyboardRecordLength + (cmdCount + 1));
    do {
        (((CMusicGame *) self)->keyboardRecordPos)[index * 2] = 0xA;
        index += 1;
    } while (index < 8);
}
