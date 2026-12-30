/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* Fifo8Handler from https://github.com/RonyxDumb/mkds src/arm9/0214ffb4_Fifo8Handler.c (license: none), reused by
 * tools/donor_match.py */
extern void PMi_CallCallbackAndUnlock(int a);
typedef struct {
    short *ptr;
    int pad;
} PtrEntry;
extern PtrEntry data_02147f24[];
typedef struct {
    unsigned short flag;
    short pad;
    int pad2;
} FlagEntry;
extern FlagEntry data_02147f20[];
extern int data_02147ee8;
extern int data_02147eec;
typedef struct {
    char pad[0xc];
    int *fc;
} StructH;
extern StructH gPmWork;

/* Library function: PXI callback of power management. */
void PMi_CommonCallback(int tag, unsigned int msg, int flag) {
    unsigned short cmd;
    unsigned short val;

    if (flag != 0) {
        PMi_CallCallbackAndUnlock(2);
        return;
    }

    cmd = (msg & 0x7f00) >> 8;
    val = (msg & 0xff) << 16 >> 16;

    if (cmd >= 0x70 && cmd <= 0x73) {
        int idx           = cmd - 0x70;
        unsigned short pv = val & 0xff;
        short *p          = data_02147f24[idx].ptr;
        if (p != 0) {
            *p = pv;
        }
        data_02147f20[idx].flag = 1;
        val                     = 0;
    } else if (cmd == 0x60) {
        data_02147ee8 = 1;
    } else if (cmd == 0x62) {
        data_02147eec = 1;
    } else if (cmd == 0x67) {
        int *q = gPmWork.fc;
        if (q != 0) {
            *q = val;
        }
        val = 0;
    }

    PMi_CallCallbackAndUnlock(val);
}
