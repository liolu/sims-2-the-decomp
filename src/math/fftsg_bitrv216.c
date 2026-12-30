#include "m2c.h"

struct S {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2c;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3c;
    u32 unk_40;
    u32 unk_44;
    u32 unk_48;
    u32 unk_4c;
    u32 unk_50;
    u32 unk_54;
    u32 unk_58;
    u32 unk_5c;
    u32 unk_60;
    u32 unk_64;
    u32 unk_68;
    u32 unk_6c;
    u32 unk_70;
    u32 unk_74;
};

/* Bit reverses the sixteen complex results of a small forward FFT by plain swaps in data. 8.24 fixed point Ooura
 * library. */
void fftsg_bitrv216(struct S *data) {
    u32 v08 = data->unk_08;
    u32 v0c = data->unk_0c;
    u32 v10 = data->unk_10;
    u32 v14 = data->unk_14;
    u32 v18 = data->unk_18;
    u32 v1c = data->unk_1c;
    u32 v20 = data->unk_20;
    u32 v24 = data->unk_24;
    u32 v28 = data->unk_28;
    u32 v2c = data->unk_2c;
    u32 v38 = data->unk_38;
    u32 v3c = data->unk_3c;
    u32 v40 = data->unk_40;
    u32 v44 = data->unk_44;
    u32 v50 = data->unk_50;
    u32 v54 = data->unk_54;
    u32 v58 = data->unk_58;
    u32 v5c = data->unk_5c;
    u32 v60 = data->unk_60;
    u32 v64 = data->unk_64;
    u32 v68 = data->unk_68;
    u32 v6c = data->unk_6c;
    u32 v70 = data->unk_70;
    u32 v74 = data->unk_74;

    data->unk_08 = v40;
    data->unk_0c = v44;
    data->unk_10 = v20;
    data->unk_14 = v24;
    data->unk_18 = v60;
    data->unk_1c = v64;
    data->unk_20 = v10;
    data->unk_24 = v14;
    data->unk_28 = v50;
    data->unk_2c = v54;
    data->unk_38 = v70;
    data->unk_3c = v74;
    data->unk_40 = v08;
    data->unk_44 = v0c;
    data->unk_50 = v28;
    data->unk_54 = v2c;
    data->unk_58 = v68;
    data->unk_5c = v6c;
    data->unk_60 = v18;
    data->unk_64 = v1c;
    data->unk_68 = v58;
    data->unk_6c = v5c;
    data->unk_70 = v38;
    data->unk_74 = v3c;
}
