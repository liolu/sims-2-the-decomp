/* compiler: 1.2/sp3 -nointerworking */
#include "m2c.h"

typedef struct BitStreamView {
    u32 bits;
    u32 *p;
    u32 avail;
} BitStreamView;

extern u32 data_02138a1c[];
extern u8 data_02128908[];
s32 BinkVideo_MergeSymbols(u32 mask, u8 *dst, u8 *srcA, u8 *srcB, s32 n);
void BinkVideo_ReadTree(BitStreamView *bs, u32 *base, u32 *size, u8 *perm);

/* Reads a Huffman tree: the number of one of 16 fixed tables, then the order of the 16 symbols, given as a list or
 * by successive merges. */
void BinkVideo_ReadTree(BitStreamView *bs, u32 *base, u32 *size, u8 *symbols) {
    u32 *p;
    u32 bits;
    u32 avail;
    u32 mergeDepth;
    u32 tableIndex;
    u32 f;
    u32 bit;
    u32 i;
    u32 j;
    u32 mask;
    u32 n;
    u32 v;
    u32 mergeBits;
    u32 c;
    u8 b[16];
    u8 a[16];

    bits  = bs->bits;
    avail = bs->avail;
    p     = bs->p;
    if (avail < 4) {
        u32 w      = *p;
        tableIndex = (bits | (w << avail)) & 0xF;
        bits       = w >> (4 - avail);
        avail      = avail + 32 - 4;
        p++;
    } else {
        tableIndex = bits & 0xF;
        bits >>= 4;
        avail -= 4;
    }
    *base = data_02138a1c[tableIndex];
    *size = data_02128908[tableIndex];
    if (tableIndex == 0) {
        for (i = 0; i < 16; i++) {
            symbols[i] = i;
        }
    } else {
        if (avail == 0) {
            u32 w = *p++;
            avail = 31;
            f     = w;
            bits  = w >> 1;
        } else {
            f = bits;
            bits >>= 1;
            avail--;
        }
        if ((f & 1) == 0) {
            if (avail >= 2) {
                mergeDepth = bits & 3;
                bits >>= 2;
                avail -= 2;
            } else {
                u32 w      = *p;
                mergeDepth = (bits | (w << avail)) & 3;
                bits       = w >> (2 - avail);
                avail      = avail + 32 - 2;
                p++;
            }
            if (mergeDepth == 0) {
                for (i = 0; i < 16; i += 2) {
                    if (avail == 0) {
                        u32 w = *p++;
                        avail = 31;
                        bit   = w;
                        bits  = w >> 1;
                    } else {
                        bit = bits;
                        bits >>= 1;
                        avail--;
                    }
                    if (bit & 1) {
                        j          = i + 1;
                        symbols[i] = j;
                        symbols[j] = i;
                    } else {
                        symbols[i] = i;
                        j          = i + 1;
                        symbols[j] = j;
                    }
                }
            } else {
                for (i = 0; i < 16; i += 2) {
                    if (avail == 0) {
                        u32 w = *p++;
                        avail = 31;
                        bit   = w;
                        bits  = w >> 1;
                    } else {
                        bit = bits;
                        bits >>= 1;
                        avail--;
                    }
                    if (bit & 1) {
                        j    = i + 1;
                        a[i] = j;
                        a[j] = i;
                    } else {
                        a[i] = i;
                        j    = i + 1;
                        a[j] = j;
                    }
                }
                if (mergeDepth == 1) {
                    if (avail < 3) {
                        mergeBits = (bits | (*p << avail)) & 0x7;
                    } else {
                        mergeBits = bits & 0x7;
                    }
                    c = BinkVideo_MergeSymbols(mergeBits, symbols, a, a + 2, 2);
                    if (avail >= c) {
                        bits >>= c;
                        avail -= c;
                    } else {
                        u32 w = *p;
                        bits  = w >> (c - avail);
                        avail = avail + 32 - c;
                        p++;
                    }
                    if (avail < 3) {
                        mergeBits = (bits | (*p << avail)) & 0x7;
                    } else {
                        mergeBits = bits & 0x7;
                    }
                    c = BinkVideo_MergeSymbols(mergeBits, symbols + 4, a + 4, a + 6, 2);
                    if (avail >= c) {
                        bits >>= c;
                        avail -= c;
                    } else {
                        u32 w = *p;
                        bits  = w >> (c - avail);
                        avail = avail + 32 - c;
                        p++;
                    }
                    if (avail < 3) {
                        mergeBits = (bits | (*p << avail)) & 0x7;
                    } else {
                        mergeBits = bits & 0x7;
                    }
                    c = BinkVideo_MergeSymbols(mergeBits, symbols + 8, a + 8, a + 10, 2);
                    if (avail >= c) {
                        bits >>= c;
                        avail -= c;
                    } else {
                        u32 w = *p;
                        bits  = w >> (c - avail);
                        avail = avail + 32 - c;
                        p++;
                    }
                    if (avail < 3) {
                        mergeBits = (bits | (*p << avail)) & 0x7;
                    } else {
                        mergeBits = bits & 0x7;
                    }
                    c = BinkVideo_MergeSymbols(mergeBits, symbols + 12, a + 12, a + 14, 2);
                    if (avail >= c) {
                        bits >>= c;
                        avail -= c;
                    } else {
                        u32 w = *p;
                        bits  = w >> (c - avail);
                        avail = avail + 32 - c;
                        p++;
                    }
                } else {
                    if (avail < 3) {
                        mergeBits = (bits | (*p << avail)) & 0x7;
                    } else {
                        mergeBits = bits & 0x7;
                    }
                    c = BinkVideo_MergeSymbols(mergeBits, b, a, a + 2, 2);
                    if (avail >= c) {
                        bits >>= c;
                        avail -= c;
                    } else {
                        u32 w = *p;
                        bits  = w >> (c - avail);
                        avail = avail + 32 - c;
                        p++;
                    }
                    if (avail < 3) {
                        mergeBits = (bits | (*p << avail)) & 0x7;
                    } else {
                        mergeBits = bits & 0x7;
                    }
                    c = BinkVideo_MergeSymbols(mergeBits, b + 4, a + 4, a + 6, 2);
                    if (avail >= c) {
                        bits >>= c;
                        avail -= c;
                    } else {
                        u32 w = *p;
                        bits  = w >> (c - avail);
                        avail = avail + 32 - c;
                        p++;
                    }
                    if (avail < 3) {
                        mergeBits = (bits | (*p << avail)) & 0x7;
                    } else {
                        mergeBits = bits & 0x7;
                    }
                    c = BinkVideo_MergeSymbols(mergeBits, b + 8, a + 8, a + 10, 2);
                    if (avail >= c) {
                        bits >>= c;
                        avail -= c;
                    } else {
                        u32 w = *p;
                        bits  = w >> (c - avail);
                        avail = avail + 32 - c;
                        p++;
                    }
                    if (avail < 3) {
                        mergeBits = (bits | (*p << avail)) & 0x7;
                    } else {
                        mergeBits = bits & 0x7;
                    }
                    c = BinkVideo_MergeSymbols(mergeBits, b + 12, a + 12, a + 14, 2);
                    if (avail >= c) {
                        bits >>= c;
                        avail -= c;
                    } else {
                        u32 w = *p;
                        bits  = w >> (c - avail);
                        avail = avail + 32 - c;
                        p++;
                    }
                    if (mergeDepth == 2) {
                        if (avail < 7) {
                            mergeBits = (bits | (*p << avail)) & 0x7f;
                        } else {
                            mergeBits = bits & 0x7f;
                        }
                        c = BinkVideo_MergeSymbols(mergeBits, symbols, b, b + 4, 4);
                        if (avail >= c) {
                            bits >>= c;
                            avail -= c;
                        } else {
                            u32 w = *p;
                            bits  = w >> (c - avail);
                            avail = avail + 32 - c;
                            p++;
                        }
                        if (avail < 7) {
                            mergeBits = (bits | (*p << avail)) & 0x7f;
                        } else {
                            mergeBits = bits & 0x7f;
                        }
                        c = BinkVideo_MergeSymbols(mergeBits, symbols + 8, b + 8, b + 12, 4);
                        if (avail >= c) {
                            bits >>= c;
                            avail -= c;
                        } else {
                            u32 w = *p;
                            bits  = w >> (c - avail);
                            avail = avail + 32 - c;
                            p++;
                        }
                    } else {
                        if (avail < 7) {
                            mergeBits = (bits | (*p << avail)) & 0x7f;
                        } else {
                            mergeBits = bits & 0x7f;
                        }
                        c = BinkVideo_MergeSymbols(mergeBits, a, b, b + 4, 4);
                        if (avail >= c) {
                            bits >>= c;
                            avail -= c;
                        } else {
                            u32 w = *p;
                            bits  = w >> (c - avail);
                            avail = avail + 32 - c;
                            p++;
                        }
                        if (avail < 7) {
                            mergeBits = (bits | (*p << avail)) & 0x7f;
                        } else {
                            mergeBits = bits & 0x7f;
                        }
                        c = BinkVideo_MergeSymbols(mergeBits, a + 8, b + 8, b + 12, 4);
                        if (avail >= c) {
                            bits >>= c;
                            avail -= c;
                        } else {
                            u32 w = *p;
                            bits  = w >> (c - avail);
                            avail = avail + 32 - c;
                            p++;
                        }
                        if (avail < 15) {
                            mergeBits = (bits | (*p << avail)) & 0x7fff;
                        } else {
                            mergeBits = bits & 0x7fff;
                        }
                        c = BinkVideo_MergeSymbols(mergeBits, symbols, a, a + 8, 8);
                        if (avail >= c) {
                            bits >>= c;
                            avail -= c;
                        } else {
                            u32 w = *p;
                            bits  = w >> (c - avail);
                            avail = avail + 32 - c;
                            p++;
                        }
                    }
                }
            }
        } else {
            if (avail < 3) {
                u32 w = *p;
                n     = (bits | (w << avail)) & 7;
                bits  = w >> (3 - avail);
                avail = avail + 32 - 3;
                p++;
            } else {
                n = bits & 7;
                bits >>= 3;
                avail -= 3;
            }
            mask = 0xFFFF;
            for (i = 0; i <= n; i++) {
                if (avail >= 4) {
                    v = bits & 0xF;
                    bits >>= 4;
                    avail -= 4;
                } else {
                    u32 w = *p;
                    v     = (bits | (w << avail)) & 0xF;
                    bits  = w >> (4 - avail);
                    avail = avail + 32 - 4;
                    p++;
                }
                symbols[i] = v;
                mask &= ~(1 << v);
            }
            j = 0;
            do {
                if (mask & 1) {
                    n++;
                    symbols[n] = j;
                }
                j++;
                mask >>= 1;
            } while (mask != 0);
        }
    }
    bs->p     = p;
    bs->bits  = bits;
    bs->avail = avail;
}
