#ifndef CLASSES_H
#define CLASSES_H

#include "game.h"

/* One structure per class of the game, rebuilt from the accesses found in the code. Every structure starts with the
 * members of its base class. unk_XX = role not known yet, gap_XX = bytes never read by name. */

struct BillState {
    /* 0x0 */ s32 lastBillTime;
    /* 0x4 */ s32 lastSeizureTime;
    /* 0x8 */ s16 amountDue;
    /* 0xA */ s16 unk_A;
    /* 0xC */ s32 weeksDue;
};

struct BinkSoundTrack {
    u8 gap_0[0x28];
    /* 0x28 */ u32 bufferSize;
    /* 0x2C */ u32 buffer;
    /* 0x30 */ s32 bufferEnd;
    u8 gap_34[0x4];
    /* 0x38 */ u32 readPtr;
    u8 gap_3C[0x4];
    /* 0x40 */ u32 bufferedBytes;
    u8 gap_44[0x8];
    /* 0x4C */ u32 wantedLead;
    u8 gap_50[0xC];
    /* 0x5C */ s32 underrun;
    u8 gap_60[0x4];
    /* 0x64 */ s32 enabled;
    u8 gap_68[0x8];
    /* 0x70 */ u32 frequency;
    /* 0x74 */ u32 bits;
    /* 0x78 */ u32 channelCount;
    /* 0x7C */ s32 volume;
    /* 0x80 */ s32 pan;
    /* 0x84 */ s32 paused;
    /* 0x88 */ s32 channel0;
    /* 0x8C */ s32 channel1;
    u8 gap_90[0x4];
    /* 0x94 */ s32 outBuffer;
    /* 0x98 */ u8 *outBufferRight;
    /* 0x9C */ u32 outSize;
    /* 0xA0 */ s32 fillIndex;
    /* 0xA4 */ s32 firstFill;
};

struct BitStream {
    /* 0x0 */ s32 pos;
    /* 0x4 */ s32 size;
    /* 0x8 */ s32 buf;
};

struct Bubble {
    /* 0x0 */ void *model;
    /* 0x4 */ u16 flags;
    /* 0x6 */ u16 imageNum;
    /* 0x8 */ u16 duration;
    /* 0xA */ u16 blinkTimer;
};

struct BustinOutState {
    u8 gap_0[0x80];
    /* 0x80 */ s32 score;
    /* 0x84 */ u32 record;
    /* 0x88 */ s16 paddleX;
    /* 0x8A */ s8 paddleSpeed;
    u8 gap_8B[0x1];
    /* 0x8C */ u16 ballX;
    /* 0x8E */ u16 ballY;
    /* 0x90 */ u8 ballSpeedX;
    /* 0x91 */ u8 ballSpeedY;
    /* 0x92 */ u8 ballHeld;
    u8 gap_93[0x1];
    /* 0x94 */ s32 machine;
    /* 0x98 */ u8 isDemo;
};

/* Base class: IActorStylus */
struct CActionButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CModelAnimActor */
struct CActorCharacter {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *unk_20;
    u8 gap_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 shapeCount;
    u8 gap_2A[0x32];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    u8 gap_68[0x4];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70;
    /* 0x71 */ u8 collisionFrameCount;
    /* 0x72 */ u8 hasCollisionAnim;
    u8 gap_73[0x3];
    /* 0x76 */ u16 unk_76;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 matrixDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0xC];
    /* 0x144 */ s32 soundHandle;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0xC];
    /* 0x1B8 */ u8 *mainAnimObj;
    u8 gap_1BC[0x3C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0xC];
    /* 0x20C */ u8 unk_20C;
    /* 0x20D */ u8 unk_20D;
    /* 0x20E */ u8 unk_20E;
    /* 0x20F */ u8 unk_20F;
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CActorFlagController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ CActor *targetActor;
    /* 0x2C */ s32 flagMask;
    /* 0x30 */ u8 setMode;
};

struct CActorFlagControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ CActor *targetActor;
    /* 0x14 */ s32 flagMask;
    /* 0x18 */ u8 setMode;
    u8 gap_19[0x3];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Base class: IActorStylus */
struct CActorGiftPocket {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CActorObject */
struct CActorMapExit {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *unk_20;
    u8 gap_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 shapeCount;
    u8 gap_2A[0x32];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    u8 gap_68[0x4];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70;
    /* 0x71 */ u8 collisionFrameCount;
    /* 0x72 */ u8 hasCollisionAnim;
    u8 gap_73[0x3];
    /* 0x76 */ u16 unk_76;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x30];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ s32 unk_D0;
    /* 0xD4 */ s32 unk_D4;
    u8 gap_D8[0x4];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0xC];
    /* 0x144 */ s32 loopSound;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *modelData;
    u8 gap_1AC[0xC];
    /* 0x1B8 */ u8 *mainAnimObj;
    u8 gap_1BC[0x38];
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ u16 animStatus;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0xC];
    /* 0x20C */ u8 unk_20C;
    /* 0x20D */ u8 unk_20D;
    /* 0x20E */ u8 boxTestPending;
    /* 0x20F */ u8 offScreen;
    /* 0x210 */ u8 alpha;
    /* 0x211 */ u8 doorState;
    /* 0x212 */ u8 closeTimer;
    /* 0x213 */ u8 unk_213;
    /* 0x214 */ u8 unk_214;
    u8 gap_215[0x3];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CModelAnimActor */
struct CActorObject {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *unk_20;
    u8 gap_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 shapeCount;
    u8 gap_2A[0x32];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    u8 gap_68[0x4];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70;
    /* 0x71 */ u8 collisionFrameCount;
    /* 0x72 */ u8 hasCollisionAnim;
    u8 gap_73[0x3];
    /* 0x76 */ u16 unk_76;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0xC];
    /* 0x144 */ s32 loopSound;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *modelData;
    u8 gap_1AC[0xC];
    /* 0x1B8 */ u8 *mainAnimObj;
    u8 gap_1BC[0x3C];
    /* 0x1F8 */ u16 animStatus;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0xC];
    /* 0x20C */ u8 unk_20C;
    /* 0x20D */ u8 unk_20D;
    /* 0x20E */ u8 unk_20E;
    /* 0x20F */ u8 unk_20F;
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CActor */
struct CActorPhysics {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *unk_20;
    u8 gap_24[0x4];
    /* 0x28 */ u8 unk_28;
    u8 gap_29[0x33];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    u8 gap_68[0x4];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70;
    u8 gap_71[0x1];
    /* 0x72 */ u8 unk_72;
    u8 gap_73[0x3];
    /* 0x76 */ u16 unk_76;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct CActorScratch {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchShape;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
    u8 gap_21A[0x286];
    /* 0x4A0 */ s32 scratchState;
    u8 gap_4A4[0x8];
    /* 0x4AC */ u8 *menu;
};

/* Base class: CActor */
struct CActorScriptVarMonitor {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *unk_20;
    u8 gap_24[0x54];
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CActor */
struct CActorSprite {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x8];
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct CActorStylusPushbutton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    /* 0x9C */ u8 enabled;
    /* 0x9D */ s8 pressed;
    u8 gap_9E[0x3E];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CMenu */
struct CAlienAutopsy {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ void *spriteGroup;
    u8 gap_28[0xF0];
    /* 0x118 */ s32 parasiteFile;
    /* 0x11C */ s32 bodySpans;
    u8 gap_120[0xC8C0];
    /* 0xC9E0 */ s32 tileMemory;
    u8 gap_C9E4[0x4];
    /* 0xC9E8 */ s32 earningsText;
    u8 gap_C9EC[0x4];
    /* 0xC9F0 */ u32 spawnDelay;
    /* 0xC9F4 */ s8 state;
    /* 0xC9F5 */ s8 mode;
    u8 gap_C9F6[0x4];
    /* 0xC9FA */ u8 alertState;
    u8 gap_C9FB[0x21];
    /* 0xCA1C */ s32 unk_CA1C;
    /* 0xCA20 */ s32 unk_CA20;
    /* 0xCA24 */ s32 unk_CA24;
    /* 0xCA28 */ s32 unk_CA28;
    u8 gap_CA2C[0xC];
    /* 0xCA38 */ s32 membraneMask;
};

/* Base class: CController */
struct CAnimationController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 step;
    /* 0x15 */ s8 active;
    u8 gap_16[0x4];
    /* 0x1A */ u8 unk_1A;
    u8 gap_1B[0xD];
    /* 0x28 */ s32 soundId;
    /* 0x2C */ s32 soundDelay;
    /* 0x30 */ s32 startDelay;
    /* 0x34 */ s32 faceTarget;
    /* 0x38 */ CActor *targetActor;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u16 animId;
    /* 0x4A */ u8 endScriptId;
    /* 0x4B */ u8 looping;
    /* 0x4C */ u8 unk_4C;
    /* 0x4D */ u8 sendEndMessage;
    /* 0x4E */ u8 unk_4E;
    /* 0x4F */ u8 reversed;
    /* 0x50 */ u8 stopExtras;
    /* 0x51 */ u8 jumpToLastFrame;
    /* 0x52 */ u8 showActor;
};

struct CAnimationControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 soundId;
    /* 0x14 */ s32 soundDelay;
    /* 0x18 */ s32 startDelay;
    /* 0x1C */ void *faceTarget;
    /* 0x20 */ s32 targetActor;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u16 animId;
    u8 gap_32[0x1];
    /* 0x33 */ u8 looping;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 sendEndMessage;
    /* 0x36 */ u8 unk_36;
    u8 gap_37[0x1];
    /* 0x38 */ u8 stopExtras;
    u8 gap_39[0x1];
    /* 0x3A */ u8 showActor;
    u8 gap_3B[0x1];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    u8 gap_48[0x4];
    /* 0x4C */ s32 unk_4C;
    u8 gap_50[0x8];
    /* 0x58 */ u16 unk_58;
    u8 gap_5A[0x12];
    /* 0x6C */ u16 unk_6C;
};

/* Base class: CController */
struct CArcadeController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ u8 gameMode;
    u8 gap_29[0x3];
    /* 0x2C */ u8 state;
    u8 gap_2D[0x6B];
    /* 0x98 */ u8 demoDrawn;
    u8 gap_99[0x3];
    /* 0x9C */ s32 ambientSound;
};

struct CArcadeControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: IActorStylus */
struct CArrowButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct CArtButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CMenu */
struct CArtGallery {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ void *vblankVtable;
    u8 gap_28[0x8];
    /* 0x30 */ s32 selectedButton;
    /* 0x34 */ s32 paintState;
    u8 gap_38[0x4];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 brushSize;
    /* 0x44 */ u8 *brushMask;
    u8 gap_48[0x5B8];
    /* 0x600 */ s32 color;
    u8 gap_604[0x1];
    /* 0x605 */ s8 paletteIndex;
    u8 gap_606[0x47];
    /* 0x64D */ s8 unk_64D;
    u8 gap_64E[0x61B];
    /* 0xC69 */ u8 bufferFlag;
    u8 gap_C6A[0x2];
    /* 0xC6C */ s32 brushSound;
    u8 gap_C70[0x74];
    /* 0xCE4 */ s32 unk_CE4;
};

/* Base class: CController */
struct CArtGalleryPaintingController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x1A];
    /* 0x30 */ void *canvas;
    /* 0x34 */ s32 textureBuffer;
};

struct CArtGalleryPaintingControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CAttachObjectController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x1E];
    /* 0x34 */ u16 animId;
    /* 0x36 */ u8 looping;
    u8 gap_37[0x1];
    /* 0x38 */ s32 holder;
};

struct CAttachObjectControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ s32 unk_14;
    u8 gap_18[0x4];
    /* 0x1C */ u16 animId;
};

/* Base class: CController */
struct CAttachedObjAnimController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ u8 hand;
    u8 gap_29[0x1];
    /* 0x2A */ u16 animId;
    /* 0x2C */ u8 looping;
    /* 0x2D */ u8 restart;
    /* 0x2E */ u8 waitForEnd;
    u8 gap_2F[0x1];
    /* 0x30 */ u8 started;
};

struct CAttachedObjAnimControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ u8 hand;
    u8 gap_11[0x1];
    /* 0x12 */ u16 animId;
    /* 0x14 */ u8 looping;
    u8 gap_15[0x1];
    /* 0x16 */ u8 waitForEnd;
};

/* Base class: CMenu */
struct CBGDisplayMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
};

/* Base class: CController */
struct CBasePlayerController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ CActor *nearbyActor;
    /* 0x2C */ s32 swapModelRes;
    u8 gap_30[0x1];
    /* 0x31 */ u8 cameraRelative;
    /* 0x32 */ u8 watergunActive;
    /* 0x33 */ u8 idleCountdown;
    u8 gap_34[0x44];
    /* 0x78 */ u16 pendingModel;
    /* 0x7A */ s16 unk_7A;
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ u8 *hiddenActor;
};

struct CBasePlayerControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: IActorStylus */
struct CBlueprintStylus {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CBlurController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CBlurControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CBubblerController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 unk_28;
};

struct CBubblerControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CBuildMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x14];
    /* 0x38 */ u8 *exitButton;
    u8 gap_3C[0x4];
    /* 0x40 */ s32 roomCount;
    /* 0x44 */ s32 selectedRoom;
    /* 0x48 */ s32 page;
};

/* Base class: CController */
struct CBunyipController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CBunyipControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: IActorStylus */
struct CButtonPower {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct CButtonRetrieve {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CMenu */
struct CBuyMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x18];
    /* 0x3C */ s32 itemId0;
    /* 0x40 */ s32 itemId1;
    /* 0x44 */ s32 itemId2;
    /* 0x48 */ s32 itemId3;
    /* 0x4C */ s32 itemId4;
    /* 0x50 */ s32 itemId5;
    /* 0x54 */ s32 itemId6;
    u8 gap_58[0x1BC];
    /* 0x214 */ u8 *cursorSprite;
    /* 0x218 */ u8 *prevPressedSprite;
    u8 gap_21C[0x4];
    /* 0x220 */ u8 *nextPressedSprite;
    u8 gap_224[0x4];
    /* 0x228 */ u8 *buyPressedSprite;
    u8 gap_22C[0x4];
    /* 0x230 */ u8 *exitPressedSprite;
    u8 gap_234[0x4];
    /* 0x238 */ u8 prevTimer;
    /* 0x239 */ u8 nextTimer;
    /* 0x23A */ u8 buyTimer;
    u8 gap_23B[0x19];
    /* 0x254 */ s32 selectedSlot;
    /* 0x258 */ s32 selectionMode;
    /* 0x25C */ u8 needsRedraw;
    /* 0x25D */ u8 canTrade;
    u8 gap_25E[0x2];
    /* 0x260 */ s32 vendorId;
    /* 0x264 */ u8 itemCount;
    u8 gap_265[0x3];
    /* 0x268 */ s32 firstVisible;
    /* 0x26C */ u8 shopKind;
    /* 0x26D */ u8 hasPrevPage;
    /* 0x26E */ u8 hasNextPage;
};

/* Base class: CMenu */
struct CCellphoneMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 openMessage;
    /* 0x25 */ u8 voicePending;
    /* 0x26 */ u8 showUpArrow;
    /* 0x27 */ u8 showDownArrow;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 messageParam0;
    /* 0x30 */ s32 messageParam1;
    /* 0x34 */ s32 messageParam2;
    /* 0x38 */ s32 messageParam3;
    /* 0x3C */ u8 isNumberParam0;
    /* 0x3D */ u8 isNumberParam1;
    /* 0x3E */ u8 isNumberParam2;
    /* 0x3F */ u8 isNumberParam3;
    /* 0x40 */ s32 messageTextId;
    /* 0x44 */ u16 callerNpcId;
    /* 0x46 */ u8 messageUsed;
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ s32 voiceSound;
    /* 0x4C */ s32 voiceHandle;
    u8 gap_50[0xC];
    /* 0x5C */ void *upKeySprite;
    /* 0x60 */ void *upKeyPressedSprite;
    /* 0x64 */ void *okKeySprite;
    /* 0x68 */ void *okKeyPressedSprite;
    /* 0x6C */ void *downKeySprite;
    /* 0x70 */ void *downKeyPressedSprite;
    /* 0x74 */ s8 keyTimer;
    u8 gap_75[0xB];
    /* 0x80 */ void *closeSprite;
    /* 0x84 */ void *closePressedSprite;
    /* 0x88 */ s8 page;
    /* 0x89 */ s8 cursor;
    /* 0x8A */ s8 scrollTop;
    u8 gap_8B[0x3];
    /* 0x8E */ u8 downPressed;
    /* 0x8F */ u8 upPressed;
    /* 0x90 */ u8 okPressed;
    u8 gap_91[0x7D0];
    /* 0x861 */ u8 redraw;
    /* 0x862 */ u16 maidReplyTextId;
    /* 0x864 */ u16 contactNpcId;
    /* 0x866 */ u8 prankMode;
    u8 gap_867[0x1];
    /* 0x868 */ s32 prankTextId;
    /* 0x86C */ u8 listCount;
    /* 0x86D */ u8 selectedSlot;
    /* 0x86E */ s8 unk_86E;
    u8 gap_86F[0x1];
    /* 0x870 */ u32 selectedNpcId;
};

/* Base class: CController */
struct CChairController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CChairControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CCheckInMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 needsRedraw;
    /* 0x25 */ u8 guestIndex;
    /* 0x26 */ u8 viewOnly;
    u8 gap_27[0x1];
    /* 0x28 */ CActor *guestActor;
    /* 0x2C */ u8 *closePressedSprite;
};

/* Base class: CController */
struct CClothingController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 desiredOutfit;
    u8 gap_2C[0x4];
    /* 0x30 */ u8 effectPending;
    /* 0x31 */ s8 forceChange;
};

struct CClothingControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 desiredOutfit;
    u8 gap_14[0x8];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Base class: CCollisionTranslateGeneric */
struct CCollisionTranslateCube {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    u8 gap_13[0x1];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 halfSizeX;
    /* 0x1C */ s32 halfSizeY;
    /* 0x20 */ s32 halfSizeZ;
};

/* Base class: CCollisionTranslateGeneric */
struct CCollisionTranslateCubeRot {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 centerX;
    /* 0x8 */ s32 centerY;
    /* 0xC */ s32 centerZ;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    u8 gap_13[0x1];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 halfSizeX;
    /* 0x1C */ s32 halfSizeY;
    /* 0x20 */ s32 halfSizeZ;
    /* 0x24 */ s32 angleX;
    /* 0x28 */ s32 angleY;
    /* 0x2C */ s32 angleZ;
};

/* Base class: CCollisionTranslateGeneric */
struct CCollisionTranslateCylinder {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    u8 gap_13[0x1];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 radius;
    /* 0x1C */ s32 halfHeight;
    /* 0x20 */ s32 unk_20;
};

struct CCollisionTranslateGeneric {
    /* 0x0 */ void *vtable;
};

/* Base class: CCollisionTranslateGeneric */
struct CCollisionTranslateSphere {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    u8 gap_13[0x1];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 radius;
};

/* Base class: CMenu */
struct CCommunicationErrorMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 errorTextId;
};

/* Base class: CListManagerParallel */
struct CControllerManager {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 headNode;
    /* 0x8 */ s32 currentNode;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    u8 gap_14[0xC];
    /* 0x20 */ ParallelNode *freeHead;
    /* 0x24 */ ParallelNode *freeTail;
    /* 0x28 */ u16 capacity;
    /* 0x2A */ u16 count;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ s16 heapId;
    /* 0x32 */ s8 blockSize;
    /* 0x33 */ s8 blockCount;
    u8 gap_34[0x18];
    /* 0x4C */ s32 ownerActor;
};

/* Base class: CController */
struct CCoreStateController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 menuState;
    /* 0x2C */ u8 refresh;
    u8 gap_2D[0x3];
    /* 0x30 */ s32 targetActor;
};

struct CCoreStateControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 menuState;
};

/* Base class: CController */
struct CCowController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x1E];
    /* 0x34 */ u8 isWandering;
    u8 gap_35[0x1];
    /* 0x36 */ u8 isBusy;
    u8 gap_37[0x1];
    /* 0x38 */ s32 waitTimer;
    u8 gap_3C[0x8];
    /* 0x44 */ u8 tipSide;
    u8 gap_45[0x1];
    /* 0x46 */ u8 tipStarted;
};

struct CCowControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CCowthuluController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 loopSound;
};

struct CCowthuluControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CCreateASim {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x1C];
    /* 0x40 */ u8 clothingType;
    u8 gap_41[0x3];
    /* 0x44 */ void *setModel;
    /* 0x48 */ s32 sims;
    /* 0x4C */ s32 maleSim;
    /* 0x50 */ s32 leftArrow;
    /* 0x54 */ s32 rightArrow;
    /* 0x58 */ void *activePage;
    /* 0x5C */ s32 farCamX;
    /* 0x60 */ s32 farCamY;
    /* 0x64 */ s32 farCamZ;
    /* 0x68 */ s32 faceCamX;
    /* 0x6C */ s32 faceCamY;
    /* 0x70 */ s32 faceCamZ;
    /* 0x74 */ u16 page;
    /* 0x76 */ u16 gender;
    /* 0x78 */ s16 zoomRequest;
    /* 0x7A */ u16 zoomTimer;
    /* 0x7C */ u16 idleAnim;
    /* 0x7E */ u16 idleFrames;
    /* 0x80 */ u8 commonBgLoaded;
    /* 0x81 */ u8 pageChanged;
    /* 0x82 */ u8 zoomedIn;
    /* 0x83 */ u8 idleAnimPlaying;
};

struct CCreateASimMenu {
    /* 0x0 */ void *vtable;
};

/* Base class: CCreateASimMenu */
struct CCreateASim_Confirm {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menu;
    /* 0x8 */ void *sprites;
    u8 gap_C[0x4];
    /* 0x10 */ u8 aspiration;
    /* 0x11 */ u8 choice;
    /* 0x12 */ u8 closeTimer;
    /* 0x13 */ u8 titleDrawn;
    /* 0x14 */ u8 needsRedraw;
};

/* Base class: CCreateASimMenu */
struct CCreateASim_Face {
    /* 0x0 */ void *vtable;
    /* 0x4 */ u8 *menu;
    /* 0x8 */ void *sprites;
    u8 gap_C[0x4];
    /* 0x10 */ s16 selectedFace;
};

/* Base class: CCreateASimMenu */
struct CCreateASim_Hair {
    /* 0x0 */ void *vtable;
    /* 0x4 */ u8 *menu;
    /* 0x8 */ u8 *sprites;
    u8 gap_C[0x4];
    /* 0x10 */ void *styleIcon0;
    /* 0x14 */ u8 *accessoryIcon0;
    /* 0x18 */ void *styleIcon1;
    /* 0x1C */ u8 *accessoryIcon1;
    /* 0x20 */ void *styleIcon2;
    /* 0x24 */ u8 *accessoryIcon2;
    /* 0x28 */ void *styleIcon3;
    /* 0x2C */ u8 *accessoryIcon3;
    /* 0x30 */ s32 iconFileBase;
    /* 0x34 */ s32 paletteBase;
    /* 0x38 */ u16 scrollPos;
    /* 0x3A */ u16 selectedStyle;
    u8 gap_3C[0x2];
    /* 0x3E */ u16 selectedCell;
    u8 gap_40[0x4];
    /* 0x44 */ u16 oldStyle;
    /* 0x46 */ u16 oldColor;
    /* 0x48 */ u8 choice;
    /* 0x49 */ u8 closeTimer;
};

/* Base class: CMenu */
struct CCreateASim_Main {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
};

/* Base class: CCreateASimMenu */
struct CCreateASim_Name {
    /* 0x0 */ void *vtable;
    /* 0x4 */ u8 *menu;
    /* 0x8 */ u8 *sprites;
    u8 gap_C[0x4];
    /* 0x10 */ u16 keyboardOpened;
    /* 0x12 */ u16 keyboardLayout;
};

/* Base class: CCreateASimMenu */
struct CCreateASim_Tan {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CCreateASim *menu;
    /* 0x8 */ u8 *sprites;
    u8 gap_C[0x4];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 choice;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14;
};

/* Base class: CCreateASimMenu */
struct CCreateASim_Threads {
    /* 0x0 */ void *vtable;
    /* 0x4 */ u8 *menu;
    /* 0x8 */ u8 *sprites;
    u8 gap_C[0x4];
    /* 0x10 */ u8 *categories;
    /* 0x14 */ u16 category;
    /* 0x16 */ u16 scrollPos;
    /* 0x18 */ u16 selectedItem;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u8 oldClothingType;
    /* 0x1F */ u8 choice;
    /* 0x20 */ u8 closeTimer;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 oldSpecialOutfit;
};

/* Base class: CController */
struct CCreateController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 objectId;
    /* 0x2C */ s32 posX;
    /* 0x30 */ s32 posY;
    /* 0x34 */ s32 posZ;
    /* 0x38 */ u8 gridEntryId;
    /* 0x39 */ u8 gridX;
    /* 0x3A */ u8 gridY;
    /* 0x3B */ u8 gridDir;
    /* 0x3C */ u8 addToRoom;
};

struct CCreateControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CCreditsMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
};

/* Base class: CController */
struct CCrimeController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ CrimeShared *shared;
    u8 gap_2C[0x1];
    /* 0x2D */ u8 suspended;
};

struct CCrimeControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CCrimeMGMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 scareFrame;
    /* 0x25 */ u8 scareBuffer;
    u8 gap_26[0x2];
    /* 0x28 */ u8 *scareFrames;
    /* 0x2C */ u8 scareAnimating;
    /* 0x2D */ u8 scareState;
    /* 0x2E */ u8 arrestFrame;
    /* 0x2F */ u8 arrestBuffer;
    /* 0x30 */ u8 *arrestFrames;
    /* 0x34 */ u8 arrestAnimating;
    /* 0x35 */ u8 arrestState;
    u8 gap_36[0x26];
    /* 0x5C */ u8 canScare;
    u8 gap_5D[0x1];
    /* 0x5E */ u8 canCapture;
};

/* Base class: CController */
struct CDecorativeController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 unk_28;
};

struct CDecorativeControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CDestroySatDishController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CDestroySatDishControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CDresserController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CDresserControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CActorStylusPushbutton */
struct CExitButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    /* 0x9C */ u8 enabled;
    /* 0x9D */ s8 pressed;
    u8 gap_9E[0x3E];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CFadeController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 target;
    /* 0x2C */ s32 startAlpha;
    /* 0x30 */ s32 endAlpha;
    /* 0x34 */ s32 duration;
    /* 0x38 */ u8 reverse;
    /* 0x39 */ u8 disableInteraction;
    /* 0x3A */ u8 removeInteraction;
    /* 0x3B */ u8 includeHeld;
    /* 0x3C */ s32 frameCount;
    /* 0x40 */ s32 totalFrames;
    /* 0x44 */ u8 savedEnabled;
};

struct CFadeControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x18];
    /* 0x1C */ s32 duration;
    /* 0x20 */ u8 reverse;
    u8 gap_21[0x1];
    /* 0x22 */ u8 removeInteraction;
    /* 0x23 */ u8 includeHeld;
};

/* Base class: CController */
struct CFailureController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 cause;
    /* 0x2C */ s32 destination;
    /* 0x30 */ u8 isRespawn;
    u8 gap_31[0x3];
    /* 0x34 */ s32 isFading;
    /* 0x38 */ s32 fadeAlpha;
};

struct CFailureControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 cause;
    /* 0x14 */ s32 destination;
    /* 0x18 */ u8 isRespawn;
    u8 gap_19[0x3];
    /* 0x1C */ s32 isFading;
    /* 0x20 */ s32 fadeAlpha;
    /* 0x24 */ s32 unk_24;
};

/* Base class: CController */
struct CFlameController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s16 extinguishTimer;
    u8 gap_2A[0x2];
    /* 0x2C */ s32 flameScale;
};

struct CFlameControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CFollowController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 followTarget;
    /* 0x2C */ s32 followDistance;
};

/* Base class: CController */
struct CFridgeController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CFridgeControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CGhostController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x1E];
    /* 0x34 */ u8 unk_34;
    u8 gap_35[0x3];
    /* 0x38 */ s32 fridgeTimer;
    u8 gap_3C[0x4];
    /* 0x40 */ CActor *fridge;
    /* 0x44 */ u8 *socialGame;
    /* 0x48 */ s32 targetX;
    /* 0x4C */ s32 targetY;
    /* 0x50 */ s32 targetZ;
    /* 0x54 */ u8 haunting;
};

struct CGhostControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CGiveGiftMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ CActor *recipient;
    /* 0x28 */ u8 *frameSprite;
    /* 0x2C */ u8 *exitButton;
    /* 0x30 */ u8 *giveButton;
    u8 gap_34[0x18];
    /* 0x4C */ s32 selectedPocket;
    /* 0x50 */ u8 closeAfterGift;
};

/* Base class: CController */
struct CGoonController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x13];
    /* 0x29 */ s8 unk_29;
    u8 gap_2A[0x1];
    /* 0x2B */ u8 caughtPlayer;
    u8 gap_2C[0x4];
    /* 0x30 */ s32 fleeX;
    /* 0x34 */ s32 fleeY;
    /* 0x38 */ s32 fleeZ;
    u8 gap_3C[0x2];
    /* 0x3E */ u8 isHit;
    /* 0x3F */ u8 isStunned;
    /* 0x40 */ u8 isEscaping;
    /* 0x41 */ u8 isImmobilized;
    u8 gap_42[0x2];
    /* 0x44 */ CActor *victim;
};

struct CGoonControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CGradualLookAtController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 targetX;
    /* 0x2C */ s32 targetY;
    /* 0x30 */ s32 targetZ;
    /* 0x34 */ u16 turnAnim;
    u8 gap_36[0x2];
    /* 0x38 */ s32 turnStep;
    /* 0x3C */ u8 faceAway;
    /* 0x3D */ u8 snapAtEnd;
    u8 gap_3E[0x2];
    /* 0x40 */ s32 targetActor;
    /* 0x44 */ s32 turnedActor;
};

struct CGradualLookAtControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 targetX;
    /* 0x14 */ s32 targetY;
    /* 0x18 */ s32 targetZ;
    /* 0x1C */ s16 turnAnim;
    u8 gap_1E[0x6];
    /* 0x24 */ u8 faceAway;
    u8 gap_25[0x3];
    /* 0x28 */ s32 targetActor;
};

/* Base class: CActorSprite */
struct CGridObject {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileBase;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 drawX;
    /* 0x5C */ s32 drawY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x8];
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CGuisseppiController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x1E];
    /* 0x34 */ u8 isBusy;
    u8 gap_35[0xF];
    /* 0x44 */ CActor *targetObject;
    /* 0x48 */ s32 exitDoor;
};

struct CGuisseppiControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: IHBlankEffect */
struct CHBlankHeatWave {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s8 unk_4;
    u8 gap_5[0x2F];
    /* 0x34 */ s32 frameReady;
    u8 gap_38[0x2CE];
    /* 0x306 */ u8 frameCounter;
};

/* Base class: CController */
struct CHighFiveController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 partner;
};

/* Base class: CMenu */
struct CHotelMusicMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ void *buttons;
    /* 0x28 */ s32 scrollTop;
    u8 gap_2C[0x40];
    /* 0x6C */ s32 songCount;
    /* 0x70 */ s32 selectedSong;
};

/* Base class: CMoodMeter */
struct CHudDisplay {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s16 imageId;
    /* 0x6 */ s16 tileIndex;
    /* 0x8 */ u8 flags;
    /* 0x9 */ s8 row;
    /* 0xA */ s8 palette;
    u8 gap_B[0x1];
    /* 0xC */ s32 targetPixels;
    /* 0x10 */ s32 shownPixels;
    /* 0x14 */ s32 maxPixels;
    /* 0x18 */ u8 length;
    u8 gap_19[0x1];
    /* 0x1A */ u16 notificationTimer;
    /* 0x1C */ u8 notificationVisible;
};

/* Base class: CController */
struct CIdleController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ u8 useCharacterAnims;
    /* 0x29 */ u8 enabled;
    u8 gap_2A[0x2];
    /* 0x2C */ s32 loopsLeft;
    /* 0x30 */ s32 gestureInterval;
};

struct CIdleControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CInteractObjectMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ CActor *targetActor;
    /* 0x28 */ CActor *playerActor;
    /* 0x2C */ s8 hasMission;
};

/* Base class: IInteractable */
struct CInteractableAlienAutopsy {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractableMonthly */
struct CInteractableArcade {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractableMonthly */
struct CInteractableBed {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableBills {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableBlueprints {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableBrandingIron {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableBrochureRack {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableBubbler {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableBunyip {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableCellphone {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x3];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ s32 objectId;
    /* 0x28 */ s32 price;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    u8 gap_2E[0x1E];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableChair {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x3];
    /* 0x20 */ void *pocketableVtable;
    u8 gap_24[0x28];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableCommanderNotGoon {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableComputer {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableConcierge {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableCouch {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: CInteractableTakeable */
struct CInteractableCountable {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x3];
    /* 0x20 */ s32 counterType;
    u8 gap_24[0x28];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableCow {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 wasTipped;
    /* 0x1E */ u8 unk_1E;
    u8 gap_1F[0x2D];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableCowthulu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractableMonthly */
struct CInteractableDanceMachine {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableDanishDresser {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractableMonthly */
struct CInteractableDecorative {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableEgyptStatue {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableElevator {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableFreezerMeat {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableFridge {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableFurnace {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableGhost {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableGoon {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableIck {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableLawnChair {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableLottery {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractableMonthly */
struct CInteractableModBed {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableMoneyMachine {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x3];
    /* 0x20 */ void *pocketableVtable;
    /* 0x24 */ s32 objectId;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    u8 gap_2E[0x1E];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableMoogooMonkey {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableMusicKeyboard {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableNPC {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractablePainting {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x3];
    /* 0x20 */ s32 paintingIndex;
    /* 0x24 */ u8 *painting;
    u8 gap_28[0x24];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractablePileOfMoney {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractablePirateGame {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractablePyramid {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableRatsuit {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableSarco {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableSheriff {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableShopkeeper {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableShower {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableSink {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableSkillpoint {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractableMonthly */
struct CInteractableSkyDive {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableSlotMachine {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableStatPanel {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableTV {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ u8 isOn;
};

/* Base class: IInteractable */
struct CInteractableTakeable {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: CInteractableTakeable */
struct CInteractableTestPickup {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x3];
    /* 0x20 */ void *pocketableVtable;
    u8 gap_24[0x28];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableToilet {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableTrash {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableTreadmill {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct CInteractableVacuum {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableXamStereo {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractablePlaceable */
struct CInteractableZoltron {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *pocketableVtable;
    /* 0x50 */ s32 objectId;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: CMenu */
struct CInvalidMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
};

/* Base class: CController */
struct CKillController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ CActor *victim;
    /* 0x2C */ u8 removeFromRoom;
};

struct CKillControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ CActor *victim;
};

/* Base class: CMenu */
struct CLegalMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 delayFrames;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
};

/* Base class: CController */
struct CLetterController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CListManager {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 head;
    /* 0x8 */ s32 tail;
    u8 gap_C[0x14];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u16 capacity;
    /* 0x2A */ u16 count;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ s16 heapId;
    /* 0x32 */ s8 blockSize;
    /* 0x33 */ s8 blockCount;
};

/* Base class: CListManager */
struct CListManagerParallel {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 head;
    /* 0x8 */ s32 tail;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    u8 gap_14[0xC];
    /* 0x20 */ ParallelNode *freeHead;
    /* 0x24 */ ParallelNode *freeTail;
    /* 0x28 */ u16 capacity;
    /* 0x2A */ u16 count;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ s16 heapId;
    /* 0x32 */ s8 blockSize;
    /* 0x33 */ s8 blockCount;
};

/* Base class: ILoadSaveMenu */
struct CLoadMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x10];
    /* 0x34 */ u8 *exitButton;
    /* 0x38 */ s32 backupSaveId;
    /* 0x3C */ s32 backupMusicVolume;
    /* 0x40 */ s32 backupSfxVolume;
    /* 0x44 */ u16 backupConceptArt;
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ s32 backupCreateDate;
    /* 0x4C */ s32 backupSaveDate;
    /* 0x50 */ s32 backupMoney;
    u8 gap_54[0x10];
    /* 0x64 */ u8 backupRoom;
    u8 gap_65[0x2];
    /* 0x67 */ u8 unk_67;
    /* 0x68 */ s32 previousSlot;
    /* 0x6C */ u8 previousSlotUsed;
    u8 gap_6D[0x3];
    /* 0x70 */ s32 selectedSlot;
    /* 0x74 */ s32 textCursor;
};

/* Base class: CController */
struct CLookAtController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 unk_28;
};

struct CLookAtControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ u8 *unk_10;
};

/* Base class: CController */
struct CLotteryTicketController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CLotteryTicketControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CMap {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 arrivalMode;
    /* 0xC */ s32 roomId;
    /* 0x10 */ s32 entranceId;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
};

/* Base class: CController */
struct CMenuSwitchController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 firstMenuId;
    /* 0x2C */ u32 firstScreen;
    /* 0x30 */ u32 firstArg1;
    /* 0x34 */ u32 firstArg2;
    /* 0x38 */ u32 firstArg3;
    /* 0x3C */ s32 secondMenuId;
    /* 0x40 */ u32 secondScreen;
    /* 0x44 */ u32 secondArg1;
    /* 0x48 */ u32 secondArg2;
    /* 0x4C */ u32 secondArg3;
};

struct CMenuSwitchControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 firstMenuId;
    /* 0x14 */ s32 firstScreen;
    /* 0x18 */ s32 firstArg1;
    /* 0x1C */ s32 firstArg2;
    /* 0x20 */ s32 firstArg3;
    /* 0x24 */ s32 secondMenuId;
    /* 0x28 */ s32 secondScreen;
    /* 0x2C */ s32 secondArg1;
};

/* Base class: CController */
struct CMessageController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u16 unk_2C;
    u8 gap_2E[0x2];
    /* 0x30 */ s32 unk_30;
};

struct CMessageControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 recipient;
    /* 0x14 */ u16 message;
    u8 gap_16[0x2];
    /* 0x18 */ s32 argument;
};

/* Base class: CController */
struct CMetalDetectorController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x1E];
    /* 0x34 */ u8 locked;
    /* 0x35 */ u8 moveMode;
};

struct CMetalDetectorControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CModBedController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CModBedControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CActorPhysics */
struct CModelAnimActor {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *unk_20;
    u8 gap_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 shapeCount;
    u8 gap_2A[0x32];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    u8 gap_68[0x4];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70;
    /* 0x71 */ u8 collisionFrameCount;
    /* 0x72 */ u8 hasCollisionAnim;
    u8 gap_73[0x3];
    /* 0x76 */ u16 unk_76;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 matrixDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0xC];
    /* 0x144 */ s32 soundHandle;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0xC];
    /* 0x1B8 */ u8 *mainAnimObj;
    u8 gap_1BC[0x3C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0xC];
    /* 0x20C */ u8 unk_20C;
    /* 0x20D */ u8 unk_20D;
    /* 0x20E */ u8 unk_20E;
    /* 0x20F */ u8 unk_20F;
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CMoneyController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 amount;
};

struct CMoneyControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CMoneyMachineController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x16];
    /* 0x2C */ u8 sellMode;
    /* 0x2D */ u8 gotCaught;
};

struct CMoneyMachineControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CActorSprite */
struct CMooGooActor {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ u8 *unk_74;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    /* 0x9C */ u8 unk_9C;
    /* 0x9D */ u8 unk_9D;
    /* 0x9E */ u8 unk_9E;
    /* 0x9F */ u8 unk_9F;
    /* 0xA0 */ u8 unk_A0;
    /* 0xA1 */ u8 unk_A1;
    /* 0xA2 */ u8 unk_A2;
    /* 0xA3 */ u8 unk_A3;
    u8 gap_A4[0x38];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CMenu */
struct CMooGooIntro {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 *startButton;
};

/* Base class: CMenu */
struct CMooGooMonkey {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 nextState;
    /* 0xC */ s32 turnStep;
    /* 0x10 */ s32 lowestMonkey;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 waitTimer;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 *linkIcon;
    /* 0x28 */ s32 linkTimer;
    /* 0x2C */ s32 linkLevel;
    u8 gap_30[0x20];
    /* 0x50 */ s32 actorX;
    /* 0x54 */ s32 actorY;
    u8 gap_58[0x28];
    /* 0x80 */ u8 unk_80;
    /* 0x81 */ u8 unk_81;
    /* 0x82 */ u8 unk_82;
    u8 gap_83[0x1];
    /* 0x84 */ u16 actorTimer;
    u8 gap_86[0x1];
    /* 0x87 */ u8 actorPlayer;
    u8 gap_88[0x8];
    /* 0x90 */ u8 *game;
    u8 gap_94[0x8];
    /* 0x9C */ u8 unk_9C;
    /* 0x9D */ u8 unk_9D;
    /* 0x9E */ u8 unk_9E;
    /* 0x9F */ u8 unk_9F;
    /* 0xA0 */ u8 unk_A0;
    u8 gap_A1[0xAF];
    /* 0x150 */ s32 player0Name;
    u8 gap_154[0x7];
    /* 0x15B */ u8 player0Flags;
    u8 gap_15C[0x1C];
    /* 0x178 */ s32 player1Name;
    u8 gap_17C[0x7];
    /* 0x183 */ u8 player1Flags;
    u8 gap_184[0x1C];
    /* 0x1A0 */ s32 player2Name;
    u8 gap_1A4[0x7];
    /* 0x1AB */ u8 player2Flags;
    u8 gap_1AC[0x4];
    /* 0x1B0 */ CMooGooActor *deckActor;
    /* 0x1B4 */ CMooGooActor *cardMover;
    /* 0x1B8 */ s32 turnFruit;
    /* 0x1BC */ s32 turnMarker;
    /* 0x1C0 */ void *titleText;
    /* 0x1C4 */ u8 *deck;
    /* 0x1C8 */ s32 windowX;
    /* 0x1CC */ s32 windowY;
    /* 0x1D0 */ s32 windowWidth;
    /* 0x1D4 */ s32 windowHeight;
    /* 0x1D8 */ s32 textCenterX;
    /* 0x1DC */ s32 textWidth;
    /* 0x1E0 */ s32 textY;
    /* 0x1E4 */ u8 drawIndex;
    /* 0x1E5 */ u8 deckSize;
    /* 0x1E6 */ u8 currentPlayer;
    /* 0x1E7 */ u8 playerChoice;
    /* 0x1E8 */ s8 tutorialPage;
    /* 0x1E9 */ u8 roundNumber;
    /* 0x1EA */ u8 gameFlags;
    u8 gap_1EB[0x1];
    /* 0x1EC */ u8 *exitButton;
    /* 0x1F0 */ u8 unk_1F0;
    /* 0x1F1 */ u8 unk_1F1;
    /* 0x1F2 */ s16 winnings;
    u8 gap_1F4[0x3];
    /* 0x1F7 */ u8 unk_1F7;
    u8 gap_1F8[0xF];
    /* 0x207 */ u8 unk_207;
    u8 gap_208[0xF];
    /* 0x217 */ u8 unk_217;
};

struct CMoodMeter {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ u8 flags;
    u8 gap_9[0x3];
    /* 0xC */ s32 targetPixels;
    /* 0x10 */ s32 shownPixels;
};

/* Base class: CController */
struct CMoveToController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 targetX;
    /* 0x2C */ s32 targetY;
    /* 0x30 */ s32 targetZ;
    /* 0x34 */ s32 stopDistance;
    /* 0x38 */ s32 speed;
    u8 gap_3C[0x2];
    /* 0x3E */ u8 keepAnim;
    /* 0x3F */ u8 useCharacterAnims;
    /* 0x40 */ u16 walkAnim;
    /* 0x42 */ u8 teleport;
    u8 gap_43[0x1];
    /* 0x44 */ s32 velocityX;
    /* 0x48 */ s32 velocityY;
    /* 0x4C */ s32 velocityZ;
    /* 0x50 */ u16 framesLeft;
};

struct CMoveToControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 targetX;
    /* 0x14 */ s32 targetY;
    /* 0x18 */ s32 targetZ;
    /* 0x1C */ s32 stopDistance;
    /* 0x20 */ s32 speed;
    u8 gap_24[0x3];
    /* 0x27 */ u8 useCharacterAnims;
    /* 0x28 */ u16 walkAnim;
    /* 0x2A */ u8 teleport;
    u8 gap_2B[0x1];
    /* 0x2C */ s32 velocityX;
    /* 0x30 */ s32 velocityY;
    /* 0x34 */ s32 velocityZ;
    /* 0x38 */ s32 framesLeft;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
};

/* Base class: CMenu */
struct CMusicGame {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 gameMode;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ void *sprites;
    u8 gap_28[0x894];
    /* 0x8BC */ s32 unk_8BC;
    /* 0x8C0 */ u8 *sessionBackup;
    /* 0x8C4 */ u16 heldKeys;
    u8 gap_8C6[0x2];
    /* 0x8C8 */ u16 pressedKeys;
    /* 0x8CA */ u16 releasedKeys;
    u8 gap_8CC[0x4];
    /* 0x8D0 */ u8 touchFlags;
    u8 gap_8D1[0x7];
    /* 0x8D8 */ u16 unk_8D8;
    u8 gap_8DA[0x4];
    /* 0x8DE */ u8 stylusFlags;
    u8 gap_8DF[0x1];
    /* 0x8E0 */ u16 keyboardState;
    /* 0x8E2 */ u8 trackMask;
    u8 gap_8E3[0x2];
    /* 0x8E5 */ u8 unk_8E5;
    /* 0x8E6 */ u8 octaveShift;
    /* 0x8E7 */ u8 instrumentType;
    /* 0x8E8 */ u8 currentVoice;
    /* 0x8E9 */ u8 unk_8E9;
    /* 0x8EA */ u8 filterSlider1;
    /* 0x8EB */ u8 filterSlider2;
    /* 0x8EC */ u8 tempo;
    /* 0x8ED */ u8 patternIndex;
    u8 gap_8EE[0x20];
    /* 0x90E */ u16 unk_90E;
    /* 0x910 */ u8 savedTrackMask;
    u8 gap_911[0x2];
    /* 0x913 */ u8 unk_913;
    /* 0x914 */ s8 unk_914;
    /* 0x915 */ u8 unk_915;
    /* 0x916 */ u8 unk_916;
    /* 0x917 */ u8 unk_917;
    /* 0x918 */ u8 unk_918;
    /* 0x919 */ u8 unk_919;
    /* 0x91A */ u8 unk_91A;
    /* 0x91B */ u8 unk_91B;
    u8 gap_91C[0x20];
    /* 0x93C */ s32 bitStream;
    u8 gap_940[0x6];
    /* 0x946 */ u16 songDataId;
    /* 0x948 */ u16 songNameText;
    u8 gap_94A[0x2];
    /* 0x94C */ s32 mixerRecordStart;
    /* 0x950 */ s32 mixerRecordPos;
    /* 0x954 */ s32 keyboardRecordStart;
    /* 0x958 */ u8 *keyboardRecordPos;
    u8 gap_95C[0x40];
    /* 0x99C */ u8 *player;
    /* 0x9A0 */ s32 unk_9A0;
    /* 0x9A4 */ s32 unk_9A4;
    /* 0x9A8 */ u8 *patterns;
    /* 0x9AC */ s32 unk_9AC;
    /* 0x9B0 */ u8 unk_9B0;
    /* 0x9B1 */ u8 unk_9B1;
    /* 0x9B2 */ u8 unk_9B2;
    /* 0x9B3 */ u8 unk_9B3;
    /* 0x9B4 */ s32 unk_9B4;
    /* 0x9B8 */ s32 unk_9B8;
    /* 0x9BC */ s32 unk_9BC;
    /* 0x9C0 */ s32 unk_9C0;
    /* 0x9C4 */ s32 unk_9C4;
    /* 0x9C8 */ s32 unk_9C8;
    /* 0x9CC */ u8 unk_9CC;
    /* 0x9CD */ u8 unk_9CD;
    /* 0x9CE */ u8 unk_9CE;
    /* 0x9CF */ u8 unk_9CF;
    /* 0x9D0 */ u8 unk_9D0;
    /* 0x9D1 */ u8 unk_9D1;
    /* 0x9D2 */ u8 unk_9D2;
    /* 0x9D3 */ u8 unk_9D3;
    /* 0x9D4 */ u16 unk_9D4;
    /* 0x9D6 */ s8 unk_9D6;
    /* 0x9D7 */ u8 unk_9D7;
    /* 0x9D8 */ u8 unk_9D8;
    /* 0x9D9 */ u8 unk_9D9;
    /* 0x9DA */ u8 unk_9DA;
    /* 0x9DB */ u8 unk_9DB;
    /* 0x9DC */ s32 sampleBufferA;
    /* 0x9E0 */ s32 sampleBufferB;
    u8 gap_9E4[0xC];
    /* 0x9F0 */ s32 unk_9F0;
    /* 0x9F4 */ u8 unk_9F4;
    /* 0x9F5 */ u8 unk_9F5;
    /* 0x9F6 */ u8 unk_9F6;
    /* 0x9F7 */ u8 unk_9F7;
    /* 0x9F8 */ s32 unk_9F8;
    /* 0x9FC */ s32 unk_9FC;
    /* 0xA00 */ s32 unk_A00;
    /* 0xA04 */ s32 unk_A04;
    /* 0xA08 */ s32 unk_A08;
    /* 0xA0C */ s32 unk_A0C;
    /* 0xA10 */ u8 unk_A10;
    /* 0xA11 */ u8 unk_A11;
    /* 0xA12 */ u8 unk_A12;
    /* 0xA13 */ u8 unk_A13;
    /* 0xA14 */ u8 unk_A14;
    /* 0xA15 */ u8 unk_A15;
    /* 0xA16 */ u8 unk_A16;
    /* 0xA17 */ u8 unk_A17;
    /* 0xA18 */ u16 unk_A18;
    /* 0xA1A */ u8 unk_A1A;
    /* 0xA1B */ u8 unk_A1B;
    /* 0xA1C */ u8 unk_A1C;
    /* 0xA1D */ u8 unk_A1D;
    /* 0xA1E */ u8 unk_A1E;
    /* 0xA1F */ u8 unk_A1F;
    /* 0xA20 */ s32 unk_A20;
    /* 0xA24 */ s32 unk_A24;
    u8 gap_A28[0xC];
    /* 0xA34 */ s32 micBufferA;
    u8 gap_A38[0x4];
    /* 0xA3C */ s32 micData;
    /* 0xA40 */ s32 touchedRegionBits;
    /* 0xA44 */ s32 usedButtons;
    /* 0xA48 */ s32 buttonsToClear;
    /* 0xA4C */ u16 mixerRecordLength;
    /* 0xA4E */ u16 keyboardRecordLength;
    u8 gap_A50[0x2];
    /* 0xA52 */ u8 mixerFlags;
    /* 0xA53 */ s8 commandCount;
    u8 gap_A54[0x1];
    /* 0xA55 */ u8 recordState;
    /* 0xA56 */ u8 lastRegion;
    /* 0xA57 */ u8 pressedButton;
    /* 0xA58 */ u8 releasedButton;
    /* 0xA59 */ u8 pressedItem;
    /* 0xA5A */ u8 hoveredItem;
    /* 0xA5B */ u8 songTempo;
    /* 0xA5C */ u8 songIndex;
    /* 0xA5D */ u8 savedVolume;
    /* 0xA5E */ u8 savedMusicVolume;
    /* 0xA5F */ u8 lastTimeTick;
    u8 gap_A60[0xB];
    /* 0xA6B */ u8 songCount;
    /* 0xA6C */ u8 requestFlags;
    /* 0xA6D */ s8 stopRequest;
};

/* Base class: CController */
struct CMusicKeyboardController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CMusicKeyboardControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CMusicSaveMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 saveKind;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ void *vblankVtable;
    /* 0x28 */ u8 saveSlot;
    u8 gap_29[0xE3];
    /* 0x10C */ void *buttons;
    /* 0x110 */ void *icons;
    /* 0x114 */ u8 *mixerSession;
    u8 gap_118[0x30];
    /* 0x148 */ void *compressedSound;
};

/* Base class: CVRAMObject */
struct CNNSG3dResTex {
    /* 0x0 */ void *vtable;
    /* 0x4 */ void *texKey;
    /* 0x8 */ void *tex4x4Key;
    /* 0xC */ void *plttKey;
    /* 0x10 */ s8 loaded;
    u8 gap_11[0x3];
    /* 0x14 */ void *resTex;
};

/* Base class: IActorStylus */
struct CNPCButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CNPCController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CNPCControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CNPCConverseController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 partner;
};

struct CNPCConverseControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 partner;
};

/* Base class: CMoodMeter */
struct CNPCMoodMeter {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s16 imageId;
    /* 0x6 */ s16 tilePos;
    /* 0x8 */ u8 dirtyFlags;
    /* 0x9 */ s8 tileRow;
    /* 0xA */ s8 paletteSlot;
    u8 gap_B[0x1];
    /* 0xC */ s32 targetValue;
    /* 0x10 */ s32 shownValue;
    /* 0x14 */ s32 maxValue;
    /* 0x18 */ s8 segmentCount;
    u8 gap_19[0x1];
    /* 0x1A */ u16 npcId;
};

/* Base class: IActorStylus */
struct CNavButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *hitRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CNotGoonCommanderController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x1E];
    /* 0x34 */ CActor *victim;
    /* 0x38 */ u8 unk_38;
    u8 gap_39[0x3];
    /* 0x3C */ s32 pauseTimer;
    u8 gap_40[0x4];
    /* 0x44 */ CActor *targetObject;
    /* 0x48 */ s16 actionDelay;
};

struct CNotGoonCommanderControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CNoteMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 *button;
    /* 0x28 */ void *notifyActor;
    /* 0x2C */ u16 textId;
    /* 0x2E */ u8 spawnGroupId;
    /* 0x2F */ u8 scriptId;
};

struct CObjBgCollision {
    /* 0x0 */ void *vtable;
    /* 0x4 */ u8 ownsMainShape;
    /* 0x5 */ u8 shapeCount;
    /* 0x6 */ s8 shapeCapacity;
    u8 gap_7[0x1];
    /* 0x8 */ void *shapes;
    /* 0xC */ s32 mainShape;
};

/* Base class: IActorStylus */
struct CObjectButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 screenX;
    /* 0x54 */ s32 screenY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x8];
    /* 0xA4 */ u32 footprintAttr;
    u8 gap_A8[0x34];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x3];
    /* 0xE0 */ s32 footprintX;
    /* 0xE4 */ s32 footprintY;
    u8 gap_E8[0x20];
    /* 0x108 */ s32 halfWidth;
    /* 0x10C */ s32 halfHeight;
    u8 gap_110[0x18];
    /* 0x128 */ u8 *menu;
    /* 0x12C */ void *roomActor;
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0xC];
    /* 0x144 */ s32 grabOffsetX;
    /* 0x148 */ s32 grabOffsetY;
    /* 0x14C */ void *model;
    /* 0x150 */ s32 cellY;
    /* 0x154 */ s32 oldCellX;
    /* 0x158 */ s32 oldCellY;
    /* 0x15C */ s32 wallIndex;
    /* 0x160 */ s32 oldWallIndex;
    /* 0x164 */ s32 transitionTimer;
    /* 0x168 */ u8 direction;
    /* 0x169 */ u8 isFromPocket;
    /* 0x16A */ u8 hasSwitchedArea;
    /* 0x16B */ u8 isInTransition;
    /* 0x16C */ u8 canPlace;
    /* 0x16D */ u8 isUsed;
    /* 0x16E */ u8 isPlaceable;
    /* 0x16F */ u8 isDragging;
    u8 gap_170[0x38];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IOptionPage */
struct COptionPageConcept {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ void *titleActor;
};

/* Base class: IOptionPage */
struct COptionPageCredits {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ void *titleActor;
};

/* Base class: IOptionPage */
struct COptionPageMusic {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ void *titleActor;
    /* 0xC */ u8 *volumeSlider;
};

/* Base class: IOptionPage */
struct COptionPageSFX {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ void *titleActor;
    /* 0xC */ u8 *volumeSlider;
};

/* Base class: CMenu */
struct COptionsMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x4];
    /* 0x28 */ void *currentPage;
};

/* Base class: IActorStylus */
struct CPageButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct CPaletteButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CMenu */
struct CPirateCards {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0xA4];
    /* 0xC8 */ s32 playerCard0X;
    /* 0xCC */ s32 playerCard0Y;
    u8 gap_D0[0xC];
    /* 0xDC */ s32 playerCard1X;
    /* 0xE0 */ s32 playerCard1Y;
    u8 gap_E4[0xC];
    /* 0xF0 */ s32 playerCard2X;
    /* 0xF4 */ s32 playerCard2Y;
    u8 gap_F8[0xC];
    /* 0x104 */ s32 playerCard3X;
    /* 0x108 */ s32 playerCard3Y;
    u8 gap_10C[0xC];
    /* 0x118 */ s32 playerCard4X;
    /* 0x11C */ s32 playerCard4Y;
    u8 gap_120[0xC];
    /* 0x12C */ s32 playerCard5X;
    /* 0x130 */ s32 playerCard5Y;
    u8 gap_134[0xC];
    /* 0x140 */ s32 playerCard6X;
    /* 0x144 */ s32 playerCard6Y;
    u8 gap_148[0xC];
    /* 0x154 */ s32 playerCard7X;
    /* 0x158 */ s32 playerCard7Y;
    u8 gap_15C[0xC];
    /* 0x168 */ s32 playerCard8X;
    /* 0x16C */ s32 playerCard8Y;
    u8 gap_170[0xC];
    /* 0x17C */ s32 playerCard9X;
    /* 0x180 */ s32 playerCard9Y;
    u8 gap_184[0xC];
    /* 0x190 */ s32 opponentCard0X;
    /* 0x194 */ s32 opponentCard0Y;
    u8 gap_198[0xC];
    /* 0x1A4 */ s32 opponentCard1X;
    /* 0x1A8 */ s32 opponentCard1Y;
    u8 gap_1AC[0xC];
    /* 0x1B8 */ s32 opponentCard2X;
    /* 0x1BC */ s32 opponentCard2Y;
    u8 gap_1C0[0xC];
    /* 0x1CC */ s32 opponentCard3X;
    /* 0x1D0 */ s32 opponentCard3Y;
    u8 gap_1D4[0xC];
    /* 0x1E0 */ s32 opponentCard4X;
    /* 0x1E4 */ s32 opponentCard4Y;
    u8 gap_1E8[0xC];
    /* 0x1F4 */ s32 opponentCard5X;
    /* 0x1F8 */ s32 opponentCard5Y;
    u8 gap_1FC[0xC];
    /* 0x208 */ s32 opponentCard6X;
    /* 0x20C */ s32 opponentCard6Y;
    u8 gap_210[0xC];
    /* 0x21C */ s32 opponentCard7X;
    /* 0x220 */ s32 opponentCard7Y;
    u8 gap_224[0xC];
    /* 0x230 */ s32 opponentCard8X;
    /* 0x234 */ s32 opponentCard8Y;
    u8 gap_238[0xC];
    /* 0x244 */ s32 opponentCard9X;
    /* 0x248 */ s32 opponentCard9Y;
    u8 gap_24C[0x94];
    /* 0x2E0 */ s32 drawSlot;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ s32 animTimer;
    /* 0x2EC */ s16 plankCardId;
    /* 0x2EE */ u8 effectStage;
    /* 0x2EF */ s8 winner;
    /* 0x2F0 */ u8 phase;
    /* 0x2F1 */ u8 curPlayer;
    /* 0x2F2 */ u8 opponentMode;
    /* 0x2F3 */ u8 isStarted;
    /* 0x2F4 */ u8 netRole;
    /* 0x2F5 */ u8 unk_2F5;
    u8 gap_2F6[0x1];
    /* 0x2F7 */ u8 messageOpen;
    /* 0x2F8 */ u8 messageJustOpened;
    /* 0x2F9 */ u8 messageOnTop;
    u8 gap_2FA[0xA];
    /* 0x304 */ u8 plankIsGhost;
    u8 gap_305[0x1];
    /* 0x306 */ u8 messageShown;
    /* 0x307 */ u8 gameOver;
    u8 gap_308[0x44];
    /* 0x34C */ u8 *effectSprite;
    /* 0x350 */ s32 playerNameText;
    /* 0x354 */ s32 opponentNameText;
    u8 gap_358[0x8];
    /* 0x360 */ s32 statusText;
    u8 gap_364[0x14];
    /* 0x378 */ u8 *pileSpriteB;
    /* 0x37C */ u8 *pileSpriteA;
    u8 gap_380[0x4];
    /* 0x384 */ void *animSprites;
    u8 gap_388[0x1C];
    /* 0x3A4 */ void *discardSprite;
    u8 gap_3A8[0x2C];
    /* 0x3D4 */ u8 namesDirty;
    /* 0x3D5 */ u8 hudDirty;
    u8 gap_3D6[0x3];
    /* 0x3D9 */ u8 quitting;
};

/* Base class: CMenu */
struct CPlacementMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 roomType;
    u8 gap_28[0x40];
    /* 0x68 */ s32 moveProgress;
    u8 gap_6C[0x4];
    /* 0x70 */ s32 startPosX;
    /* 0x74 */ s32 startPosY;
    /* 0x78 */ s32 startPosZ;
    /* 0x7C */ s32 posDeltaX;
    /* 0x80 */ s32 posDeltaY;
    /* 0x84 */ s32 posDeltaZ;
    /* 0x88 */ s32 startRotX;
    /* 0x8C */ s32 startRotY;
    /* 0x90 */ s32 startRotZ;
    /* 0x94 */ s32 rotDeltaX;
    /* 0x98 */ s32 rotDeltaY;
    /* 0x9C */ s32 rotDeltaZ;
};

/* Base class: IPocketable */
struct CPocketableDoNothing {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x8];
    /* 0xC */ s32 unk_C;
};

/* Base class: IPocketable */
struct CPocketableFood {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x8];
    /* 0xC */ s32 unk_C;
};

/* Base class: IPocketable */
struct CPocketableGrowthPotion {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 itemId;
    /* 0x8 */ s32 price;
    /* 0xC */ s32 unk_C;
};

/* Base class: IPocketable */
struct CPocketableLipstick {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x8];
    /* 0xC */ s32 unk_C;
};

/* Base class: CController */
struct CPocketableObjectController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 objectId;
    /* 0x2C */ IInteractable *interaction;
    u8 gap_30[0x4];
    /* 0x34 */ u8 shouldRemove;
};

struct CPocketableObjectControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: IPocketable */
struct CPocketableWrigglingChest {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x8];
    /* 0xC */ s32 unk_C;
};

/* Base class: IActorStylus */
struct CPushButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *hitRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CRandomWalkController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 destX;
    /* 0x2C */ s32 destY;
    /* 0x30 */ s32 destZ;
    /* 0x34 */ s32 stopDistance;
    /* 0x38 */ s32 speed;
    /* 0x3C */ u8 useCharacterAnims;
    /* 0x3D */ u8 pauseBetweenWalks;
    /* 0x3E */ u8 unk_3E;
    u8 gap_3F[0xD];
    /* 0x4C */ s32 pauseTimer;
    /* 0x50 */ u8 unk_50;
};

struct CRandomWalkControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x20];
    /* 0x24 */ u8 useCharacterAnims;
    /* 0x25 */ u8 pauseBetweenWalks;
};

/* Base class: CController */
struct CRebootAIController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CRebootAIControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: IActorStylusRegion */
struct CRegionBox {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ s32 left;
    /* 0xC */ s32 top;
    /* 0x10 */ s32 right;
    /* 0x14 */ s32 bottom;
};

/* Base class: IActorStylusRegion */
struct CRegionCircle {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CRoomInfoMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 needsRedraw;
    /* 0x25 */ u8 occupied;
    u8 gap_26[0x2];
    /* 0x28 */ u8 *closePressedSprite;
    /* 0x2C */ u8 *closeSprite;
    /* 0x30 */ u16 roomId;
    /* 0x32 */ u16 guestNpcId;
    /* 0x34 */ u8 helpDismissable;
    /* 0x35 */ u8 helpShown;
    /* 0x36 */ u8 helpBlocksInput;
    /* 0x37 */ u8 helpJustOpened;
};

/* Base class: IActorStylus */
struct CRotateButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *hitRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CRunScriptController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ u8 groupId;
    /* 0x29 */ u8 scriptId;
};

struct CRunScriptControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xD];
    /* 0x11 */ u8 scriptId;
};

/* Base class: CController */
struct CSFXController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ u16 musicId;
    /* 0x2A */ u16 soundId;
    /* 0x2C */ u8 isJingle;
    u8 gap_2D[0x3];
    /* 0x30 */ s32 posX;
    /* 0x34 */ s32 posY;
    /* 0x38 */ s32 posZ;
    /* 0x3C */ void *handlePtr;
};

struct CSFXControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ u16 musicId;
    /* 0x12 */ u16 soundId;
    /* 0x14 */ u8 isJingle;
    u8 gap_15[0x3];
    /* 0x18 */ s32 posX;
    /* 0x1C */ s32 posY;
    /* 0x20 */ s32 posZ;
    /* 0x24 */ u8 *handlePtr;
};

/* Base class: ILoadSaveMenu */
struct CSaveMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x10];
    /* 0x34 */ u8 *exitButton;
    /* 0x38 */ s32 backupSaveId;
    /* 0x3C */ s32 backupMusicVolume;
    /* 0x40 */ s32 backupSfxVolume;
    /* 0x44 */ u16 backupConceptArt;
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ s32 backupCreateDate;
    /* 0x4C */ s32 backupSaveDate;
    /* 0x50 */ s32 backupMoney;
    u8 gap_54[0x10];
    /* 0x64 */ u8 backupRoom;
    u8 gap_65[0x2];
    /* 0x67 */ u8 unk_67;
    /* 0x68 */ s32 previousSlot;
    /* 0x6C */ u8 previousSlotUsed;
    u8 gap_6D[0x3];
    /* 0x70 */ s32 selectedSlot;
    /* 0x74 */ s32 textCursor;
};

/* Base class: CController */
struct CScaleController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 targetActor;
    /* 0x2C */ u32 startScaleX;
    /* 0x30 */ u32 startScaleY;
    /* 0x34 */ u32 startScaleZ;
    /* 0x38 */ u32 endScaleX;
    /* 0x3C */ u32 endScaleY;
    /* 0x40 */ u32 endScaleZ;
    /* 0x44 */ s32 duration;
    /* 0x48 */ u8 reversed;
    /* 0x49 */ u8 disableInteraction;
    /* 0x4A */ u8 removeInteraction;
    u8 gap_4B[0x1];
    /* 0x4C */ s32 frame;
    /* 0x50 */ s32 frameCount;
    /* 0x54 */ u8 wasEnabled;
};

struct CScaleControllerParams {
    /* 0x0 */ void *vtable;
};

struct CScene {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 roomId;
    u8 gap_8[0x4];
    /* 0xC */ u8 *secondModel;
    u8 gap_10[0x14];
    /* 0x24 */ void *secondFade;
    u8 gap_28[0x10];
    /* 0x38 */ s32 collisionFile;
    /* 0x3C */ s32 scripts;
};

/* Base class: CMenu */
struct CScratchPlayMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 prize;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0xA0];
    /* 0xC4 */ u8 *exitButton;
    /* 0xC8 */ s32 symbolA;
    /* 0xCC */ s32 symbolB;
    /* 0xD0 */ s32 ticketState;
    /* 0xD4 */ u8 *scratchBuffer;
    /* 0xD8 */ u16 revealedCount;
    /* 0xDA */ u8 unk_DA;
    /* 0xDB */ u8 unk_DB;
    /* 0xDC */ u8 unk_DC;
    /* 0xDD */ u8 unk_DD;
    /* 0xDE */ u16 unk_DE;
    /* 0xE0 */ s32 ticketType;
    /* 0xE4 */ u8 rulesShown;
};

/* Base class: IStatScreen */
struct CScreenAspirations {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ s32 menu;
    /* 0xC */ void *backButton;
};

/* Base class: IStatScreen */
struct CScreenHotel {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ s32 menu;
    /* 0xC */ void *backButton;
};

/* Base class: IStatScreen */
struct CScreenMain {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ s32 menu;
    /* 0xC */ void *backButton;
};

/* Base class: IStatScreen */
struct CScreenSkills {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ s32 menu;
    /* 0xC */ void *backButton;
};

/* Base class: IStatScreen */
struct CScreenStats {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ s32 menu;
    /* 0xC */ void *backButton;
};

/* Base class: CController */
struct CScriptController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 targetX;
    /* 0x2C */ s32 targetY;
    /* 0x30 */ s32 targetZ;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u16 walkAnim;
    /* 0x3A */ u8 mode;
    /* 0x3B */ u8 endScriptId;
};

struct CScriptControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 targetX;
    /* 0x14 */ s32 targetY;
    /* 0x18 */ s32 targetZ;
    /* 0x1C */ void *unk_1C;
    u8 gap_20[0x2];
    /* 0x22 */ u8 mode;
    /* 0x23 */ u8 endScriptId;
};

/* Base class: CController */
struct CSetDirtyController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 target;
    /* 0x2C */ u16 cleanId;
    /* 0x2E */ u8 makeDirty;
};

struct CSetDirtyControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ void *target;
    /* 0x14 */ u16 cleanId;
    /* 0x16 */ u8 makeDirty;
};

/* Base class: CShape */
struct CShapeCube {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 centerX;
    /* 0x8 */ s32 centerY;
    /* 0xC */ s32 centerZ;
    /* 0x10 */ s16 id;
    /* 0x12 */ s8 solid;
    /* 0x13 */ s8 type;
    /* 0x14 */ s8 kind;
    /* 0x15 */ s8 sound;
    /* 0x16 */ u8 unk_16;
    u8 gap_17[0x1];
    /* 0x18 */ s32 halfSizeX;
    /* 0x1C */ s32 halfSizeY;
    /* 0x20 */ s32 halfSizeZ;
};

/* Base class: CShape */
struct CShapeCubeRot {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 centerX;
    /* 0x8 */ s32 centerY;
    /* 0xC */ s32 centerZ;
    /* 0x10 */ s16 id;
    /* 0x12 */ s8 solid;
    /* 0x13 */ s8 type;
    /* 0x14 */ s8 kind;
    /* 0x15 */ s8 sound;
    /* 0x16 */ u8 unk_16;
    u8 gap_17[0x1];
    /* 0x18 */ s32 halfSizeX;
    /* 0x1C */ s32 halfSizeY;
    /* 0x20 */ s32 halfSizeZ;
    /* 0x24 */ u32 angleX;
    /* 0x28 */ u32 angleY;
    /* 0x2C */ u32 angleZ;
};

/* Base class: CShape */
struct CShapeCylinder {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 centerX;
    /* 0x8 */ s32 centerY;
    /* 0xC */ s32 centerZ;
    /* 0x10 */ s16 id;
    /* 0x12 */ s8 solid;
    /* 0x13 */ s8 type;
    /* 0x14 */ s8 kind;
    /* 0x15 */ s8 sound;
    /* 0x16 */ u8 unk_16;
    u8 gap_17[0x1];
    /* 0x18 */ s32 halfHeight;
    /* 0x1C */ s32 radius;
    /* 0x20 */ s32 unk_20;
};

/* Base class: CShape */
struct CShapeSphere {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 centerX;
    /* 0x8 */ s32 centerY;
    /* 0xC */ s32 centerZ;
    /* 0x10 */ s16 id;
    /* 0x12 */ s8 solid;
    /* 0x13 */ s8 type;
    /* 0x14 */ s8 kind;
    /* 0x15 */ s8 sound;
    /* 0x16 */ u8 unk_16;
    u8 gap_17[0x1];
    /* 0x18 */ s32 radius;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
};

/* Base class: CController */
struct CShopkeeperController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CShopkeeperControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CShowerController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x16];
    /* 0x2C */ u8 isShowering;
    /* 0x2D */ u8 previousOutfit;
};

struct CShowerControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: IVBlankProcess */
struct CSimpleScroller {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s8 unk_4;
    u8 gap_5[0x3];
    /* 0x8 */ s32 rowBytes;
    /* 0xC */ s32 entryBytes;
    /* 0x10 */ u16 control;
    u8 gap_12[0x2];
    /* 0x14 */ s32 screenMap;
    /* 0x18 */ s32 scrollRegs;
    /* 0x1C */ s32 affineRegs;
    /* 0x20 */ s32 bgLayer;
    /* 0x24 */ u8 isAffine;
    /* 0x25 */ u8 unk_25;
    u8 gap_26[0xE];
    /* 0x34 */ s32 frameReady;
    /* 0x38 */ s32 tileOffset;
    /* 0x3C */ s32 fillValue;
    u8 gap_40[0x10];
    /* 0x50 */ s32 oldCol;
    /* 0x54 */ s32 oldRow;
    u8 gap_58[0x8];
    /* 0x60 */ s32 prevX;
    /* 0x64 */ s32 prevY;
    /* 0x68 */ s32 posX;
    /* 0x6C */ s32 posY;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 fromX;
    /* 0x7C */ s32 fromY;
    /* 0x80 */ s32 targetX;
    /* 0x84 */ s32 targetY;
    u8 gap_88[0x4];
    /* 0x8C */ s32 stepCount;
    u8 gap_90[0x4];
    /* 0x94 */ u8 needRedraw;
    /* 0x95 */ u8 enabled;
};

/* Base class: CController */
struct CSinkController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CSinkControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CSkyDiveController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x16];
    /* 0x2C */ u8 isFlying;
};

struct CSkyDiveControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: IActorStylusSlider */
struct CSliderDepth {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *hitRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 unk_A0;
    u8 gap_A4[0x5];
    /* 0xA9 */ u8 frameToggle;
    u8 gap_AA[0x2];
    /* 0xAC */ s32 loopSoundId;
    u8 gap_B0[0x2C];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CSlotMachineController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ CActor *gambler;
    /* 0x2C */ s32 spinSoundId;
    /* 0x30 */ u8 spinResult;
};

struct CSlotMachineControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CSocialController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 unk_28;
};

struct CSocialControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Base class: CMenu */
struct CSocialScreen {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 socialGame;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x14];
    /* 0x38 */ s32 paletteAnim;
};

/* Base class: IActorStylus */
struct CSongButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *hitRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CMenu */
struct CSpamMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x40];
    /* 0x64 */ u8 *backButton;
    /* 0x68 */ u8 *sendButton;
    /* 0x6C */ s32 selectedNpc;
    /* 0x70 */ s32 state;
};

/* Base class: CController */
struct CStatPanelController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 menuId;
};

struct CStatPanelControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CStatPanelMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x14];
    /* 0x38 */ s32 page;
    /* 0x3C */ s32 fadeState;
    /* 0x40 */ s32 fadeFrame;
    /* 0x44 */ s32 fadeLength;
};

/* Base class: CController */
struct CTVController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ u8 isOn;
    u8 gap_29[0x3];
    /* 0x2C */ s32 soundHandle;
    /* 0x30 */ u8 frameIndex;
    /* 0x31 */ u8 channel;
    u8 gap_32[0x2];
    /* 0x34 */ s32 frameTimer;
};

struct CTVControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CTextConversationMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 blockedActor;
    /* 0x28 */ s32 speakerActor;
    /* 0x2C */ u8 *nextButton;
    /* 0x30 */ u8 *portrait;
    /* 0x34 */ u16 conversationId;
    /* 0x36 */ u16 lineIndex;
    /* 0x38 */ u16 doneFlag;
    /* 0x3A */ u16 unk_3A;
    /* 0x3C */ u8 npcId;
    /* 0x3D */ u8 spawnGroup;
    /* 0x3E */ u8 scriptId;
    /* 0x3F */ u8 onPhone;
    u8 gap_40[0x1];
    /* 0x41 */ u8 singleLine;
    /* 0x42 */ u8 buttonHeld;
};

/* Base class: CMenu */
struct CTitleSceenMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 timer;
    /* 0x25 */ u8 state;
    /* 0x26 */ u8 selection;
    u8 gap_27[0x21];
    /* 0x48 */ u8 *unk_48;
};

/* Base class: IActorStylus */
struct CToolButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IToolManager */
struct CToolDetector {
    /* 0x0 */ void *vtable;
};

/* Base class: IToolManager */
struct CToolVacuum {
    /* 0x0 */ void *vtable;
};

/* Base class: IToolManager */
struct CToolWatergun {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CTradingGame {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 *secondaryVtable;
    /* 0x28 */ s32 step;
    /* 0x2C */ u8 *linkIconSprite;
    /* 0x30 */ u8 *quitPressedSprite;
    /* 0x34 */ u8 *quitSprite;
    /* 0x38 */ s32 linkCheckTimer;
    /* 0x3C */ s32 linkLevel;
    /* 0x40 */ u8 *unk_40;
    /* 0x44 */ u8 *unk_44;
    /* 0x48 */ u8 *unk_48;
    /* 0x4C */ u8 *unk_4C;
    /* 0x50 */ u8 *unk_50;
    /* 0x54 */ u8 *unk_54;
    u8 gap_58[0x40];
    /* 0x98 */ void *unk_98;
    /* 0x9C */ void *unk_9C;
    /* 0xA0 */ s32 receivingPainting;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 lastPacketSeq;
    /* 0xAC */ s32 transferDirection;
    /* 0xB0 */ s32 transferStart;
    /* 0xB4 */ s32 transferCursor;
    /* 0xB8 */ s32 transferEnd;
    /* 0xBC */ u8 isSong;
    /* 0xBD */ u8 soundPagePending;
    u8 gap_BE[0x2];
    /* 0xC0 */ s32 chosenSlot;
    /* 0xC4 */ s32 tradeData;
    /* 0xC8 */ s32 previewData;
    /* 0xCC */ u8 cardError;
};

/* Base class: CController */
struct CTrashController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CTrashControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CTreadmillController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ CActor *rider;
    /* 0x2C */ u8 moveState;
    /* 0x2D */ u8 moveFrames;
};

struct CTreadmillControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CTumbleweedController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CTumbleweedControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CUnderConstructionMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
};

/* Base class: CController */
struct CUseFridgeController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CUseFridgeControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CUseObjectController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x46];
    /* 0x5C */ CActor *targetObject;
};

struct CUseObjectControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x20];
    /* 0x24 */ u8 unk_24;
    u8 gap_25[0x2];
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
    u8 gap_2B[0x1];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ u16 unk_3A;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ s16 unk_40;
    u8 gap_42[0x2];
    /* 0x44 */ CActor *targetObject;
    /* 0x48 */ u16 unk_48;
    u8 gap_4A[0x2];
    /* 0x4C */ s16 startAnim;
    /* 0x4E */ s16 loopAnim;
    /* 0x50 */ u16 unk_50;
    /* 0x52 */ u16 unk_52;
    /* 0x54 */ s16 endAnim;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 unk_57;
};

/* Base class: IHBlankEffect */
struct CVBlankMembraneMask {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s8 unk_4;
    u8 gap_5[0x2F];
    /* 0x34 */ s32 frameReady;
    u8 gap_38[0x5D0];
    /* 0x608 */ u8 lineTableIndex;
};

/* Base class: CVRAMObject */
struct CVRAMImage {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 texKey;
    u8 gap_8[0x4];
    /* 0xC */ s32 plttKey;
    /* 0x10 */ s8 unk_10;
    u8 gap_11[0x3];
    /* 0x14 */ u8 *source;
};

struct CVRAMObject {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s8 unk_10;
};

/* Base class: CController */
struct CVacuumController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x16];
    /* 0x2C */ u8 inputLocked;
    /* 0x2D */ u8 moveMode;
    u8 gap_2E[0x2];
    /* 0x30 */ u8 *menuFlags;
};

struct CVacuumControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CVacuumMGMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 isDragging;
    u8 gap_25[0x1];
    /* 0x26 */ u16 heldIndex;
    u8 gap_28[0x11C];
    /* 0x144 */ u8 *micBuffer;
    /* 0x148 */ u8 *chuteSprite;
    /* 0x14C */ u8 *dustIconSprite;
    /* 0x150 */ s32 earnings;
    /* 0x154 */ s32 previousEarnings;
    /* 0x158 */ u8 hasDustVeil;
    /* 0x159 */ u8 blowDetected;
    /* 0x15A */ u8 blowAnimFrame;
    /* 0x15B */ u8 blowBgBuffer;
    /* 0x15C */ u8 veilAlpha;
    u8 gap_15D[0x3];
    /* 0x160 */ u16 itemPrice;
    /* 0x162 */ u8 isCollecting;
    /* 0x163 */ u8 bgBufferIndex;
    /* 0x164 */ u8 dropAnimFrame;
    u8 gap_165[0x3];
    /* 0x168 */ s32 rewardType;
    /* 0x16C */ u8 *collectedSprite;
    /* 0x170 */ u8 resetTimer;
    u8 gap_171[0x3];
    /* 0x174 */ u8 *unk_174;
    /* 0x178 */ u8 *unk_178;
    /* 0x17C */ u8 *earningsSprite;
    /* 0x180 */ u8 *nameSprite;
    u8 gap_184[0x4];
    /* 0x188 */ u8 nameTimer;
    u8 gap_189[0x3];
    /* 0x18C */ s32 loopSoundId;
    /* 0x190 */ u8 loopPending;
};

/* Base class: CMenu */
struct CVideoScreenMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 nextMenu;
    /* 0x28 */ s32 nextSubMenu;
    /* 0x2C */ s32 videoIndex;
};

/* Base class: IActorStylusSlider */
struct CVolumeSlider {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *hitRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 unk_A0;
    u8 gap_A4[0x38];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CController */
struct CWaitForController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 lookTarget;
    /* 0x2C */ CActor *actorToRemove;
    /* 0x30 */ s32 newLinkedActor;
    /* 0x34 */ u16 framesLeft;
    /* 0x36 */ u8 urgeToClear;
    u8 gap_37[0x1];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 exitKeys;
    /* 0x48 */ u16 waitAnim;
    /* 0x4A */ u16 variantAnimA;
    /* 0x4C */ u16 variantAnimB;
    /* 0x4E */ u8 variantChance;
    /* 0x4F */ u8 started;
    /* 0x50 */ u8 triggerMenuAction;
    u8 gap_51[0x3];
    /* 0x54 */ s32 waitSound;
    /* 0x58 */ s32 variantSoundA;
    /* 0x5C */ s32 variantSoundB;
};

struct CWaitForControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ u8 *lookTarget;
    /* 0x14 */ s32 actorToRemove;
    /* 0x18 */ u8 *newLinkedActor;
    /* 0x1C */ u16 duration;
    /* 0x1E */ u8 urgeToClear;
    u8 gap_1F[0x5];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 exitKeys;
    /* 0x30 */ u16 waitAnim;
    /* 0x32 */ u16 variantAnimA;
    u8 gap_34[0x4];
    /* 0x38 */ u8 triggerMenuAction;
};

/* Base class: CController */
struct CWatergunController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x1A];
    /* 0x30 */ u8 inputLocked;
    /* 0x31 */ u8 moveMode;
    u8 gap_32[0x2];
    /* 0x34 */ u8 *menuShared;
};

struct CWatergunControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CMenu */
struct CWatergunMGMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 pumpPos;
    /* 0x28 */ s32 targetId;
    /* 0x2C */ s32 targetType;
    /* 0x30 */ s32 targetActor;
    /* 0x34 */ u8 isPumping;
    /* 0x35 */ u8 isShooting;
    /* 0x36 */ u8 unk_36;
    u8 gap_37[0x1];
    /* 0x38 */ u8 *pressureGauge;
    /* 0x3C */ u8 *waterGauge;
    /* 0x40 */ u8 *lockIcon;
    /* 0x44 */ u8 *exitButton;
    /* 0x48 */ u8 *exitPressed;
    /* 0x4C */ u8 *shootButton;
    /* 0x50 */ u8 *shootPressed;
    /* 0x54 */ u8 *refillButton;
    /* 0x58 */ u8 *refillPressed;
    /* 0x5C */ u8 *targetButton;
    /* 0x60 */ u8 *targetPressed;
    /* 0x64 */ u8 *helpButton;
    /* 0x68 */ u8 *helpPressed;
    /* 0x6C */ s32 targetIcon;
    /* 0x70 */ u8 isLockedOn;
    u8 gap_71[0x3];
    /* 0x74 */ s32 shootSoundId;
    /* 0x78 */ u8 helpMode;
    /* 0x79 */ s8 bubbleOpen;
    /* 0x7A */ u8 unk_7A;
    /* 0x7B */ u8 openedThisFrame;
    /* 0x7C */ u8 pumpDirection;
    u8 gap_7D[0x3];
    /* 0x80 */ s32 pumpSoundId;
    /* 0x84 */ s32 emptySoundId;
    /* 0x88 */ u8 shootSource;
    /* 0x89 */ s8 exitTimer;
    /* 0x8A */ s8 shootTimer;
    /* 0x8B */ s8 refillTimer;
    /* 0x8C */ s8 targetTimer;
};

/* Base class: CController */
struct CWaypointController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ CActor *mover;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 keepFade;
    u8 gap_4C[0x14];
    /* 0x60 */ s32 path;
};

struct CWaypointControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    u8 gap_20[0x4];
    /* 0x24 */ s32 arrivalRadius;
    /* 0x28 */ s32 speed;
    /* 0x2C */ u16 walkAnim;
    /* 0x2E */ u8 unk_2E;
    u8 gap_2F[0x1];
    /* 0x30 */ u8 unk_30;
    u8 gap_31[0x2];
    /* 0x33 */ u8 keepFade;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    u8 gap_40[0xC];
    /* 0x4C */ u16 unk_4C;
    /* 0x4E */ u8 unk_4E;
    u8 gap_4F[0x1];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60;
};

/* Base class: CController */
struct CWeatherController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ s32 speed;
    /* 0x2C */ s32 targetType;
    /* 0x30 */ u8 waitForEnd;
    u8 gap_31[0x3];
    /* 0x34 */ s8 started;
};

struct CWeatherControllerParams {
    /* 0x0 */ void *vtable;
    u8 gap_4[0xC];
    /* 0x10 */ s32 speed;
    /* 0x14 */ s32 targetType;
};

/* Base class: ILoadSaveMenu */
struct CWirelessLoadMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x10];
    /* 0x34 */ u8 *exitButton;
    /* 0x38 */ s32 backupSaveId;
    /* 0x3C */ s32 backupMusicVolume;
    /* 0x40 */ s32 backupSfxVolume;
    /* 0x44 */ u16 backupConceptArt;
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ s32 backupCreateDate;
    /* 0x4C */ s32 backupSaveDate;
    /* 0x50 */ s32 backupMoney;
    u8 gap_54[0x10];
    /* 0x64 */ u8 backupRoom;
    u8 gap_65[0x2];
    /* 0x67 */ u8 unk_67;
    /* 0x68 */ s32 previousSlot;
    /* 0x6C */ u8 previousSlotUsed;
    u8 gap_6D[0x3];
    /* 0x70 */ s32 selectedSlot;
    /* 0x74 */ s32 textCursor;
};

/* Base class: CMenu */
struct CWirelessLobby {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 step;
    /* 0x28 */ s32 previousStep;
    /* 0x2C */ u16 shownPlayerMask;
    /* 0x2E */ s16 shownHostCount;
    /* 0x30 */ s8 createdSession;
    /* 0x31 */ s8 resetOnStart;
    u8 gap_32[0x2];
    /* 0x34 */ s32 linkCheckTimer;
    /* 0x38 */ s32 saveSlot;
    /* 0x3C */ s32 linkLevel;
    /* 0x40 */ u8 *linkIconSprite;
    /* 0x44 */ u8 *backPressedSprite;
    /* 0x48 */ u8 *backSprite;
    /* 0x4C */ u8 *unk_4C;
    /* 0x50 */ u8 *unk_50;
    u8 gap_54[0x4];
    /* 0x58 */ u8 *unk_58;
    /* 0x5C */ u8 *unk_5C;
    /* 0x60 */ void *unk_60;
    u8 gap_64[0x4];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 *unk_6C;
    /* 0x70 */ void *unk_70;
    u8 gap_74[0x4];
    /* 0x78 */ void *unk_78;
    u8 gap_7C[0x4];
    /* 0x80 */ void *unk_80;
    u8 gap_84[0x4];
    /* 0x88 */ void *unk_88;
};

/* Base class: CController */
struct CYetiStatueController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
    u8 gap_16[0x12];
    /* 0x28 */ u8 animStep;
};

struct CYetiStatueControllerParams {
    /* 0x0 */ void *vtable;
};

/* Base class: CController */
struct CZoltronController {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ void *params;
    /* 0xC */ void *parent;
    /* 0x10 */ s16 type;
    /* 0x12 */ s8 flags;
    /* 0x13 */ s8 finished;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 active;
};

struct CZoltronControllerParams {
    /* 0x0 */ void *vtable;
};

struct ClassTypeInfo {
    /* 0x0 */ void *vtable;
};

struct CollisionFade {
    /* 0x0 */ void *renderObj;
    /* 0x4 */ s32 groups;
    /* 0x8 */ u8 installed;
    /* 0x9 */ u8 groupCount;
};

/* Base class: IActorStylus */
struct GPMenu_CActionButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct GPMenu_CArrowButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct GPMenu_CButtonArrow {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct GPMenu_CCellPhoneButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: CMenu */
struct GPMenu_CCore {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 pendingFailure;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ void *unk_24;
    u8 gap_28[0xC];
    /* 0x34 */ s32 interactTab;
    /* 0x38 */ s32 unk_38;
    u8 gap_3C[0x20];
    /* 0x5C */ void *tabMarkers;
    u8 gap_60[0x4];
    /* 0x64 */ s32 currentTab;
    /* 0x68 */ s32 menuState;
    /* 0x6C */ s32 lockMode;
    u8 gap_70[0x54];
    /* 0xC4 */ s32 portraitState;
    /* 0xC8 */ s32 portraitFrame;
    /* 0xCC */ s32 portraitFrames;
    /* 0xD0 */ u16 portraitImage;
    /* 0xD2 */ u16 portraitPalette;
    /* 0xD4 */ s32 portraitScrollX;
    /* 0xD8 */ s32 portraitScrollY;
    /* 0xDC */ s32 portraitWindowX;
    /* 0xE0 */ s32 portraitWindowY;
    /* 0xE4 */ u8 portraitBuffer;
    u8 gap_E5[0x3];
    /* 0xE8 */ s32 spinAngle;
    /* 0xEC */ s32 spinSpeed;
    /* 0xF0 */ s32 spinDrag;
    u8 gap_F4[0x14];
    /* 0x108 */ u8 isRotatingImage;
    /* 0x109 */ u8 rotatingFrameReady;
    /* 0x10A */ u8 layerWasVisible;
    /* 0x10B */ u8 wasInPauseAnim;
    /* 0x10C */ void *phoneButton;
    /* 0x110 */ void *ratarangButton;
};

/* Base class: IActorStylus */
struct GPMenu_CCountableButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct GPMenu_CInteractSelector {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct GPMenu_CListButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct GPMenu_CNPCButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct GPMenu_CPocketButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 spriteX;
    /* 0x54 */ s32 spriteY;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct GPMenu_CRatarangButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylusSlider */
struct GPMenu_CSoundSlider {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 spriteX;
    /* 0x54 */ s32 spriteY;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *hitRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 unk_A0;
    u8 gap_A4[0x8];
    /* 0xAC */ s32 optionsTab;
    /* 0xB0 */ void *handleSprite;
    /* 0xB4 */ u8 isPressed;
    u8 gap_B5[0x27];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct GPMenu_CTab {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: GPMenu_IGPTab */
struct GPMenu_CTabGoals {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4E4];
    /* 0x4E8 */ void *titleText;
    /* 0x4EC */ s32 scoreMessageText;
    /* 0x4F0 */ s32 scoreValueText;
    /* 0x4F4 */ void *iconSprite;
    /* 0x4F8 */ u8 *upArrow;
    /* 0x4FC */ u8 *downArrow;
    /* 0x500 */ void *listTouchArea;
    u8 gap_504[0x4];
    /* 0x508 */ void *bulletMapData;
    /* 0x50C */ s32 entryCount;
    u8 gap_510[0x4];
    /* 0x514 */ s32 selectedIndex;
    /* 0x518 */ s32 topLine;
    /* 0x51C */ s32 textTileBase;
    u8 gap_520[0x4];
    /* 0x524 */ s32 bulletTile;
    /* 0x528 */ s32 savedPriority;
    /* 0x52C */ s32 scrollPos;
    /* 0x530 */ s32 scrollTarget;
    u8 gap_534[0x100];
    /* 0x634 */ u8 needsRebuild;
};

/* Base class: GPMenu_IGPTab */
struct GPMenu_CTabInteract {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x8];
    /* 0xC */ void *core;
    u8 gap_10[0x5C];
    /* 0x6C */ void *actionButtons;
    u8 gap_70[0xC];
    /* 0x7C */ s32 actionCount;
    /* 0x80 */ s32 slideTimer;
    /* 0x84 */ u8 hasAllowedAction;
    u8 gap_85[0xB];
    /* 0x90 */ s32 nextTextTile;
    u8 gap_94[0x26C];
    /* 0x300 */ void *currentTarget;
    /* 0x304 */ void *previousTarget;
    u8 gap_308[0x9];
    /* 0x311 */ u8 needsRebuild;
    u8 gap_312[0xA];
    /* 0x31C */ u8 isInputLocked;
    /* 0x31D */ u8 needsRefresh;
};

/* Base class: GPMenu_IGPTab */
struct GPMenu_CTabOptions {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x14];
    /* 0x18 */ u8 *saveButton;
    /* 0x1C */ u8 *quitButton;
    /* 0x20 */ u8 *backlightButton;
    /* 0x24 */ void *musicSlider;
    /* 0x28 */ void *sfxSlider;
};

/* Base class: GPMenu_IGPTab */
struct GPMenu_CTabPockets {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x8];
    /* 0xC */ void *core;
    u8 gap_10[0x20];
    /* 0x30 */ void *itemFrame;
    /* 0x34 */ u8 *selectionFrame;
    /* 0x38 */ void *useButton;
    /* 0x3C */ void *discardButton;
    u8 gap_40[0x30];
    /* 0x70 */ s32 itemCount;
    /* 0x74 */ s32 selectedItem;
    /* 0x78 */ s32 nextTextTile;
    u8 gap_7C[0x54];
    /* 0xD0 */ u16 bgControl;
};

/* Base class: GPMenu_IGPTab */
struct GPMenu_CTabRelations {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x8];
    /* 0xC */ s32 core;
    u8 gap_10[0x8];
    /* 0x18 */ s32 nextTextTile;
    /* 0x1C */ s32 npcCount;
    u8 gap_20[0x4];
    /* 0x24 */ s32 selectedIndex;
    /* 0x28 */ s32 selectedNpcId;
    u8 gap_2C[0x70];
    /* 0x9C */ void *leftArrow;
    /* 0xA0 */ void *rightArrow;
    /* 0xA4 */ void *selectionFrame;
    /* 0xA8 */ void *secretButton;
    /* 0xAC */ s32 paletteAnim;
};

/* Base class: IActorStylus */
struct GPMenu_CTargetSelector {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IActorStylus */
struct GPMenu_CToolButton {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 spriteX;
    /* 0x54 */ s32 spriteY;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

struct GPMenu_IGPTab {
    /* 0x0 */ void *vtable;
};

struct GroundMover {
    u8 gap_0[0x4];
    /* 0x4 */ s32 box;
    /* 0x8 */ s32 snapDistance;
    /* 0xC */ s32 minNormalY;
    /* 0x10 */ s32 stepHeight;
    /* 0x14 */ u8 onGround;
    u8 gap_15[0x3];
    /* 0x18 */ s32 normalX;
    /* 0x1C */ s32 normalY;
    /* 0x20 */ s32 normalZ;
    /* 0x24 */ s32 surface;
};

/* Base class: CActorSprite */
struct IActorStylus {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *touchRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    u8 gap_9C[0x40];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

struct IActorStylusRegion {
    /* 0x0 */ void *vtable;
};

/* Base class: IActorStylus */
struct IActorStylusSlider {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 flags;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
    /* 0xA */ u16 id;
    /* 0xC */ u16 type;
    /* 0xE */ u16 classLevel;
    /* 0x10 */ FxVec3 velocity;
    /* 0x1C */ u8 *unk_1C;
    /* 0x20 */ u8 *resource;
    /* 0x24 */ u16 scriptId;
    u8 gap_26[0x2];
    /* 0x28 */ s32 scriptPos;
    /* 0x2C */ s32 scriptStart;
    /* 0x30 */ s32 scaleX;
    /* 0x34 */ s32 scaleY;
    /* 0x38 */ s32 scaleStepX;
    /* 0x3C */ s32 scaleStepY;
    u8 gap_40[0x2];
    /* 0x42 */ u16 tweenFrames;
    /* 0x44 */ u16 tileBytes;
    /* 0x46 */ u16 tileStart;
    u8 gap_48[0x1];
    /* 0x49 */ u8 drawFlags;
    /* 0x4A */ u8 tileCacheIndex;
    u8 gap_4B[0x5];
    /* 0x50 */ s32 posX;
    /* 0x54 */ s32 posY;
    /* 0x58 */ s32 spriteX;
    /* 0x5C */ s32 spriteY;
    /* 0x60 */ s32 offsetX;
    /* 0x64 */ s32 offsetY;
    /* 0x68 */ s32 offsetSpeedX;
    /* 0x6C */ s32 offsetSpeedY;
    u8 gap_70[0x4];
    /* 0x74 */ void *hitRegion;
    /* 0x78 */ FxVec3 pos;
    /* 0x84 */ FxVec3 rot;
    /* 0x90 */ FxVec3 scale;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 unk_A0;
    u8 gap_A4[0x38];
    /* 0xDC */ u8 transformDirty;
    u8 gap_DD[0x53];
    /* 0x130 */ void *interactable;
    /* 0x134 */ void *user;
    u8 gap_138[0x10];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ void *model;
    u8 gap_150[0x58];
    /* 0x1A8 */ u8 *unk_1A8;
    u8 gap_1AC[0x4C];
    /* 0x1F8 */ u16 unk_1F8;
    u8 gap_1FA[0x2];
    /* 0x1FC */ u16 unk_1FC;
    /* 0x1FE */ u16 anim;
    u8 gap_200[0x10];
    /* 0x210 */ u8 alpha;
    u8 gap_211[0x7];
    /* 0x218 */ u16 unk_218;
};

/* Base class: IVBlankProcess */
struct IHBlankEffect {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s8 unk_4;
    u8 gap_5[0x2F];
    /* 0x34 */ s32 frameReady;
};

/* Base class: IInteractablePlaceable */
struct IInteractableMonthly {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: IInteractable */
struct IInteractablePlaceable {
    /* 0x0 */ void *vtable;
    /* 0x4 */ CActor *actor;
    /* 0x8 */ s32 actionCount;
    /* 0xC */ s32 insertIndex;
    /* 0x10 */ u8 actions[4];
    /* 0x14 */ s32 savedActionCount;
    /* 0x18 */ u8 savedActions[4];
    /* 0x1C */ u8 unk_1C;
    u8 gap_1D[0x2F];
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
};

/* Base class: CMenu */
struct ILoadSaveMenu {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    u8 gap_24[0x10];
    /* 0x34 */ u8 *exitButton;
    /* 0x38 */ s32 backupSaveId;
    /* 0x3C */ s32 backupMusicVolume;
    /* 0x40 */ s32 backupSfxVolume;
    /* 0x44 */ u16 backupConceptArt;
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ s32 backupCreateDate;
    /* 0x4C */ s32 backupSaveDate;
    /* 0x50 */ s32 backupMoney;
    u8 gap_54[0x10];
    /* 0x64 */ u8 backupRoom;
    u8 gap_65[0x2];
    /* 0x67 */ u8 unk_67;
    /* 0x68 */ s32 previousSlot;
    /* 0x6C */ u8 previousSlotUsed;
    u8 gap_6D[0x3];
    /* 0x70 */ s32 selectedSlot;
    /* 0x74 */ s32 textCursor;
};

struct IOptionPage {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ void *titleActor;
};

struct IPocketable {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x8];
    /* 0xC */ s32 unk_C;
};

struct IPopupCallback {
    /* 0x0 */ void *vtable;
};

struct IStatScreen {
    /* 0x0 */ void *vtable;
    u8 gap_4[0x4];
    /* 0x8 */ s32 menu;
    /* 0xC */ void *backButton;
};

struct IToolManager {
    /* 0x0 */ void *vtable;
};

struct IVBlankProcess {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s8 unk_4;
    u8 gap_5[0x2F];
    /* 0x34 */ s32 frameReady;
};

struct ListNode {
    /* 0x0 */ s32 value;
    /* 0x4 */ ListNode *next;
    /* 0x8 */ ListNode *prev;
};

/* Base class: CMenu */
struct MD_Controller {
    /* 0x0 */ void *vtable;
    /* 0x4 */ s32 menuId;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
};

struct MazeState {
    u8 gap_0[0x8];
    /* 0x8 */ s8 animFrame;
    u8 gap_9[0x2];
    /* 0xB */ u8 playerX;
    /* 0xC */ u8 playerY;
    u8 gap_D[0x17];
    /* 0x24 */ s32 score;
    /* 0x28 */ s32 best;
    /* 0x2C */ s8 lives;
};

struct MetalDetector {
    u8 gap_0[0xC];
    /* 0xC */ s32 unk_C;
    /* 0x10 */ u16 transitionTimer;
    /* 0x12 */ u8 showingFind;
    u8 gap_13[0xD];
    /* 0x20 */ s32 needleAngle;
    /* 0x24 */ s32 needleTarget;
    /* 0x28 */ void *targetSprite;
    /* 0x2C */ void *unk_2C;
    /* 0x30 */ u8 *unk_30;
    /* 0x34 */ void *powerButton;
    /* 0x38 */ void *retrieveButton;
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ u8 *unk_40;
    u8 gap_44[0x8];
    /* 0x4C */ void *textSprites;
    /* 0x50 */ void *unk_50;
    /* 0x54 */ void *unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u32 spriteCount;
};

struct Model {
    /* 0x0 */ u8 loaded;
    u8 gap_1[0x5B];
    /* 0x5C */ void *modelSet;
};

struct ModelAnim {
    u8 gap_0[0x1C];
    /* 0x1C */ u8 *unk_1C;
    u8 gap_20[0x48];
    /* 0x68 */ s32 animTable;
    /* 0x6C */ s32 mainAnim;
    u8 gap_70[0x4];
    /* 0x74 */ s32 previousAnim;
    u8 gap_78[0x4];
    /* 0x7C */ s32 visibilityAnim;
    u8 gap_80[0x24];
    /* 0xA4 */ s32 blendWeight;
    /* 0xA8 */ s32 speed;
    /* 0xAC */ u16 flags;
    /* 0xAE */ u16 animCount;
    /* 0xB0 */ u16 currentIndex;
    /* 0xB2 */ u16 lastAnimId;
    u8 gap_B4[0xA];
    /* 0xBE */ u8 queueHead;
    /* 0xBF */ u8 queueCount;
};

struct ModelRes {
    /* 0x0 */ s32 fileData;
    /* 0x4 */ void *modelSet;
    /* 0x8 */ void *vramTex;
    /* 0xC */ u16 fileId;
    /* 0xE */ u16 textureFlags;
};

struct NpcList {
    u8 gap_0[0x9DC];
    /* 0x9DC */ s32 questSerial;
    u8 gap_9E0[0x328];
    /* 0xD08 */ u8 questsDirty;
};

struct NpcRecord {
    u8 gap_0[0x10];
    /* 0x10 */ s32 npcState;
    /* 0x14 */ u32 npcFlags;
    /* 0x18 */ u16 npcId;
    /* 0x1A */ u8 mood;
    u8 gap_1B[0x9];
    /* 0x24 */ CActor *actor;
};

struct NpcState {
    u8 gap_0[0x9E0];
    /* 0x9E0 */ s32 nextArrival;
};

struct OrganSlot {
    u8 gap_0[0x4];
    /* 0x4 */ void *paletteAnim;
    /* 0x8 */ void *shapeMask;
    u8 gap_C[0x2];
    /* 0xE */ u8 organId;
};

struct ParallelNode {
    /* 0x0 */ s32 value;
    /* 0x4 */ ParallelNode *next;
    /* 0x8 */ ParallelNode *prev;
    /* 0xC */ ParallelNode *nextParallel;
    /* 0x10 */ ParallelNode *prevParallel;
};

struct Parasite {
    u8 gap_0[0x4];
    /* 0x4 */ s32 speed;
    /* 0x8 */ s32 angle;
    /* 0xC */ s32 turnSpeed;
    /* 0x10 */ u8 turnTimer;
};

struct Particle {
    /* 0x0 */ s32 pos;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 velocity;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 scale;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 rot;
    u8 gap_28[0x8];
    /* 0x30 */ s32 timeLeft;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 stepFunc;
    /* 0x40 */ s32 emitter;
    /* 0x44 */ u8 textureIndex;
};

struct ParticleEmitter {
    /* 0x0 */ s32 pos;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
    u8 gap_C[0xC];
    /* 0x18 */ s32 spawnTimer;
    /* 0x1C */ s32 spawnPeriod;
    /* 0x20 */ s32 lifetime;
    u8 gap_24[0x4];
    /* 0x28 */ s32 stepFunc;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 duration;
    u8 gap_48[0x180];
    /* 0x1C8 */ s32 effectType;
    /* 0x1CC */ u8 textureCount;
    u8 gap_1CD[0x3];
    /* 0x1D0 */ s32 followed;
    /* 0x1D4 */ u8 active;
};

struct PointLight {
    /* 0x0 */ s32 pos;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 color;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 outerRadius;
    /* 0x1C */ s32 innerRadius;
    /* 0x20 */ s32 invOuterRadius;
    /* 0x24 */ s32 invFalloff;
};

struct PoolState {
    u8 gap_0[0x4];
    /* 0x4 */ s32 state;
    /* 0x8 */ s32 posX;
    /* 0xC */ s32 posY;
    /* 0x10 */ s32 velX;
    /* 0x14 */ s32 velY;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 frame;
    /* 0x20 */ s32 score;
    /* 0x24 */ s32 best;
    /* 0x28 */ s32 soundHandle;
};

struct QuestRecord {
    u8 gap_0[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u16 npcId;
    /* 0x32 */ u16 roomId;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u8 unk_36;
    u8 gap_37[0x1];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u16 objectId;
    u8 gap_3E[0x2];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44;
    u8 gap_45[0x3];
    /* 0x48 */ s32 textId;
};

struct Renderer3D {
    u8 gap_0[0x1CE];
    /* 0x1CE */ u8 unk_1CE;
    u8 gap_1CF[0xF];
    /* 0x1DE */ u8 unk_1DE;
    u8 gap_1DF[0xF];
    /* 0x1EE */ u8 unk_1EE;
    u8 gap_1EF[0xF];
    /* 0x1FE */ u8 unk_1FE;
    u8 gap_1FF[0x581];
    /* 0x780 */ s32 tex4x4Size;
    /* 0x784 */ u16 optionBits;
    /* 0x786 */ u16 stateFlags;
    /* 0x788 */ u16 vramMode;
    u8 gap_78A[0x2];
    /* 0x78C */ s16 polygonId;
};

struct RoomFurniture {
    u8 gap_0[0x54];
    /* 0x54 */ s32 objectCount;
};

struct RoomLighting {
    u8 gap_0[0x78];
    /* 0x78 */ s32 timeOfDay;
};

struct SiClassTypeInfo {
    /* 0x0 */ void *vtable;
};

struct SisyphusState {
    /* 0x0 */ s32 machine;
    u8 gap_4[0x4];
    /* 0x8 */ s32 momentum;
    /* 0xC */ s32 countdown;
    /* 0x10 */ s32 countdownDelay;
    /* 0x14 */ s32 speedupCount;
    /* 0x18 */ s32 speedupLimit;
    /* 0x1C */ s32 record;
    /* 0x20 */ s32 score;
    u8 gap_24[0x10];
    /* 0x34 */ s32 phase;
    /* 0x38 */ s32 prevPhase;
    /* 0x3C */ s32 slopeSteps;
    /* 0x40 */ s32 animFrame;
    /* 0x44 */ s32 framesSincePress;
    /* 0x48 */ u8 isDemo;
};

struct SocialGameState {
    u8 gap_0[0x18];
    /* 0x18 */ s32 mode;
    u8 gap_1C[0xA8];
    /* 0xC4 */ s32 expectedAction;
};

struct SpriteGroup {
    u8 gap_0[0x4];
    /* 0x4 */ u16 capacity;
    /* 0x6 */ u16 count;
};

struct StdTypeInfo {
    /* 0x0 */ void *vtable;
};

struct TexImage {
    /* 0x0 */ void *pixels;
    u8 gap_4[0xC];
    /* 0x10 */ u32 byteSize;
    /* 0x14 */ u16 width;
    /* 0x16 */ u16 height;
    /* 0x18 */ u16 fileId;
    /* 0x1A */ u8 format;
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ s8 widthCode;
    /* 0x1D */ s8 heightCode;
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ u8 loaded;
};

struct TexPalette {
    /* 0x0 */ s32 colors;
    /* 0x4 */ s16 byteSize;
    /* 0x6 */ s16 fileId;
    /* 0x8 */ s8 loaded;
};

struct VideoParams {
    u8 gap_0[0x4];
    /* 0x4 */ void *path;
    /* 0x8 */ u32 bgLayer;
    /* 0xC */ u8 directToVram;
    /* 0xD */ u8 hasAlpha;
    /* 0xE */ u8 unk_E;
    u8 gap_F[0x1];
    /* 0x10 */ u8 allowSkip;
};

struct VideoPlayer {
    /* 0x0 */ u8 directToVram;
    /* 0x1 */ u8 hasAlpha;
    /* 0x2 */ u8 unk_2;
    /* 0x3 */ u8 centerVideo;
    /* 0x4 */ u8 finished;
    /* 0x5 */ u8 allowSkip;
    u8 gap_6[0x2];
    /* 0x8 */ s32 binkFlags;
    /* 0xC */ s32 unk_C;
    /* 0x10 */ u8 *bink;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ s32 frameBuffer;
    /* 0x1C */ s32 screenBuffer;
    /* 0x20 */ s32 width;
    /* 0x24 */ s32 height;
    u8 gap_28[0xC];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    u8 gap_3C[0x4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
};

struct View3D {
    u8 gap_0[0x4];
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
    u8 gap_C[0x64];
    /* 0x70 */ s32 viewMtx;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
    u8 gap_B0[0xCC];
    /* 0x17C */ s32 fovX;
    /* 0x180 */ s32 dirtyFlags;
    /* 0x184 */ s32 viewportLeft;
    u8 gap_188[0x4];
    /* 0x18C */ s32 viewportRight;
    u8 gap_190[0x18];
    /* 0x1A8 */ s32 focalDistance;
};

struct VmiClassTypeInfo {
    /* 0x0 */ void *vtable;
};

struct WaypointGraph {
    u8 gap_0[0x80];
    /* 0x80 */ u8 pointCount;
};

struct Zone {
    u8 gap_0[0x4];
    /* 0x4 */ s32 centerY;
    /* 0x8 */ s32 centerZ;
    /* 0xC */ s32 halfX;
    /* 0x10 */ s32 halfY;
    /* 0x14 */ s32 halfZ;
    /* 0x18 */ u8 zoneType;
    /* 0x19 */ u8 destRoom;
    /* 0x1A */ u8 destEntrance;
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ CActor *door;
};

struct ZoneTrigger {
    u8 gap_0[0xC];
    /* 0xC */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    u8 gap_19[0x3];
    /* 0x1C */ u8 mode;
    /* 0x1D */ u8 groupId;
    /* 0x1E */ u8 scriptId;
    /* 0x1F */ u8 hasRun;
};

#endif
