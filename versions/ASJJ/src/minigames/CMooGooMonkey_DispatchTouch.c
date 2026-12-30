/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void *CListManager_GetHead(s32);
u8 WH_GetCurrentAid();
extern StylusState *gStylus;
extern GameState *gState;
extern s32 gScreen;
extern M2C_UNK gActorLists;
extern u8 data_ov010_02152a00;

/* When a touch starts (local stylus or wireless packet of the current player), calls the +0x7C function of the
 * type 0x12 icon whose zone contains the point. */
void CMooGooMonkey_DispatchTouch(CMooGooMonkey *self) {
    u8 curPlayer;
    void *node;
    CMooGooActor *icon;
    s16 leftX;
    s16 topY;
    s16 rightX;
    s16 bottomY;
    s32 wirelessSession;
    s32 temp_r10_10;
    s32 temp_r10_11;
    s32 temp_r10_12;
    s32 temp_r10_2;
    s32 temp_r10_3;
    s32 temp_r10_4;
    s32 temp_r10_5;
    s32 temp_r10_6;
    s32 temp_r10_7;
    s32 temp_r10_8;
    s32 temp_r10_9;
    s32 temp_r4;
    u8 touching;
    u8 var_r0;
    u8 var_r0_10;
    u8 var_r0_11;
    u8 var_r0_12;
    u8 var_r0_13;
    u8 var_r0_14;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r0_4;
    u8 var_r0_5;
    u8 var_r0_6;
    u8 var_r0_7;
    u8 var_r0_8;
    u8 var_r0_9;

    curPlayer = self->currentPlayer;
    if (data_ov010_02152a00 == 0) {
        touching = gStylus->touching;
        if (((u32) (touching << 0x1B) >> 0x1F) != 0) {
            var_r0 = 1;
        } else if (((u32) (touching << 0x1D) >> 0x1F) != 0) {
            var_r0 = 2;
        } else if (((u32) (touching << 0x1A) >> 0x1F) != 0) {
            var_r0 = 3;
        } else {
            goto block_11;
        }
    } else if (data_ov010_02152a00 != 0) {
        var_r0_2 = curPlayer;
        temp_r4  = (s32) gState->wirelessSession;
        if ((s32) curPlayer < 0) {
            var_r0_2 = WH_GetCurrentAid();
        }
        var_r0 = M2C_FIELD(((var_r0_2 * 0x4c) + temp_r4), u8 *, 0x232);
    } else {
    block_11:
        var_r0 = 0;
    }
    if (var_r0 != 1) {
        return;
    }
    node = CListManager_GetHead((gScreen * 0x34) + (s32) &gActorLists);
    if (node == NULL) {
        return;
    }
    do {
        icon = M2C_FIELD(node, void **, 0);
        if ((icon->type == 0x12) && (M2C_FIELD(icon, M2C_UNK(**)(void *), 0x7C) != NULL)) {
            if (data_ov010_02152a00 == 0) {
                if (((u32) (gStylus->touching << 0x1D) >> 0x1F) != 0) {
                    leftX = (s16) gStylus->x;
                } else {
                    goto block_32;
                }
            } else if (data_ov010_02152a00 != 0) {
                var_r0_3        = curPlayer;
                wirelessSession = (s32) gState->wirelessSession;
                if ((s32) curPlayer < 0) {
                    var_r0_3 = WH_GetCurrentAid();
                }
                if (M2C_FIELD(((var_r0_3 * 0x4c) + wirelessSession), s8 *, 0x232) != 0) {
                    var_r0_4   = curPlayer;
                    temp_r10_2 = (s32) gState->wirelessSession;
                    if ((s32) curPlayer < 0) {
                        var_r0_4 = WH_GetCurrentAid();
                    }
                    if (M2C_FIELD(((var_r0_4 * 0x4c) + temp_r10_2), s8 *, 0x232) != 3) {
                        var_r0_5   = curPlayer;
                        temp_r10_3 = (s32) gState->wirelessSession;
                        if ((s32) curPlayer < 0) {
                            var_r0_5 = WH_GetCurrentAid();
                        }
                        leftX = M2C_FIELD(((var_r0_5 * 0x4c) + temp_r10_3), s16 *, 0x22E);
                    } else {
                        goto block_32;
                    }
                } else {
                    goto block_32;
                }
            } else {
            block_32:
                leftX = -1;
            }
            if ((s32) leftX >= (s32) M2C_FIELD(icon, s16 *, 0x94)) {
                if (data_ov010_02152a00 == 0) {
                    if (((u32) (gStylus->touching << 0x1D) >> 0x1F) != 0) {
                        rightX = (s16) gStylus->x;
                    } else {
                        goto block_47;
                    }
                } else if (data_ov010_02152a00 != 0) {
                    var_r0_6   = curPlayer;
                    temp_r10_4 = (s32) gState->wirelessSession;
                    if ((s32) curPlayer < 0) {
                        var_r0_6 = WH_GetCurrentAid();
                    }
                    if (M2C_FIELD(((var_r0_6 * 0x4c) + temp_r10_4), s8 *, 0x232) != 0) {
                        var_r0_7   = curPlayer;
                        temp_r10_5 = (s32) gState->wirelessSession;
                        if ((s32) curPlayer < 0) {
                            var_r0_7 = WH_GetCurrentAid();
                        }
                        if (M2C_FIELD(((var_r0_7 * 0x4c) + temp_r10_5), s8 *, 0x232) != 3) {
                            var_r0_8   = curPlayer;
                            temp_r10_6 = (s32) gState->wirelessSession;
                            if ((s32) curPlayer < 0) {
                                var_r0_8 = WH_GetCurrentAid();
                            }
                            rightX = M2C_FIELD(((var_r0_8 * 0x4c) + temp_r10_6), s16 *, 0x22E);
                        } else {
                            goto block_47;
                        }
                    } else {
                        goto block_47;
                    }
                } else {
                block_47:
                    rightX = -1;
                }
                if ((s32) rightX <= (s32) (M2C_FIELD(icon, s16 *, 0x94) + M2C_FIELD(icon, s16 *, 0x98))) {
                    if (data_ov010_02152a00 == 0) {
                        if (((u32) (gStylus->touching << 0x1D) >> 0x1F) != 0) {
                            topY = (s16) gStylus->y;
                        } else {
                            goto block_62;
                        }
                    } else if (data_ov010_02152a00 != 0) {
                        var_r0_9   = curPlayer;
                        temp_r10_7 = (s32) gState->wirelessSession;
                        if ((s32) curPlayer < 0) {
                            var_r0_9 = WH_GetCurrentAid();
                        }
                        if (M2C_FIELD(((var_r0_9 * 0x4c) + temp_r10_7), s8 *, 0x232) != 0) {
                            var_r0_10  = curPlayer;
                            temp_r10_8 = (s32) gState->wirelessSession;
                            if ((s32) curPlayer < 0) {
                                var_r0_10 = WH_GetCurrentAid();
                            }
                            if (M2C_FIELD(((var_r0_10 * 0x4c) + temp_r10_8), s8 *, 0x232) != 3) {
                                var_r0_11  = curPlayer;
                                temp_r10_9 = (s32) gState->wirelessSession;
                                if ((s32) curPlayer < 0) {
                                    var_r0_11 = WH_GetCurrentAid();
                                }
                                topY = M2C_FIELD(((var_r0_11 * 0x4c) + temp_r10_9), s16 *, 0x230);
                            } else {
                                goto block_62;
                            }
                        } else {
                            goto block_62;
                        }
                    } else {
                    block_62:
                        topY = -1;
                    }
                    if ((s32) topY >= (s32) M2C_FIELD(icon, s16 *, 0x96)) {
                        if (data_ov010_02152a00 == 0) {
                            if (((u32) (gStylus->touching << 0x1D) >> 0x1F) != 0) {
                                bottomY = (s16) gStylus->y;
                            } else {
                                goto block_77;
                            }
                        } else if (data_ov010_02152a00 != 0) {
                            var_r0_12   = curPlayer;
                            temp_r10_10 = (s32) gState->wirelessSession;
                            if ((s32) curPlayer < 0) {
                                var_r0_12 = WH_GetCurrentAid();
                            }
                            if (M2C_FIELD(((var_r0_12 * 0x4c) + temp_r10_10), s8 *, 0x232) != 0) {
                                var_r0_13   = curPlayer;
                                temp_r10_11 = (s32) gState->wirelessSession;
                                if ((s32) curPlayer < 0) {
                                    var_r0_13 = WH_GetCurrentAid();
                                }
                                if (M2C_FIELD(((var_r0_13 * 0x4c) + temp_r10_11), s8 *, 0x232) != 3) {
                                    var_r0_14   = curPlayer;
                                    temp_r10_12 = (s32) gState->wirelessSession;
                                    if ((s32) curPlayer < 0) {
                                        var_r0_14 = WH_GetCurrentAid();
                                    }
                                    bottomY = M2C_FIELD(((var_r0_14 * 0x4c) + temp_r10_12), s16 *, 0x230);
                                } else {
                                    goto block_77;
                                }
                            } else {
                                goto block_77;
                            }
                        } else {
                        block_77:
                            bottomY = -1;
                        }
                        if ((s32) bottomY <= (s32) (M2C_FIELD(icon, s16 *, 0x96) + M2C_FIELD(icon, s16 *, 0x9A))) {
                            M2C_FIELD(icon, M2C_UNK(**)(void *), 0x7C)(icon);
                        }
                    }
                }
            }
        }
        node = M2C_FIELD(node, void **, 4);
    } while (node != NULL);
}
