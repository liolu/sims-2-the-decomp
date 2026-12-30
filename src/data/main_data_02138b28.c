#include "m2c.h"
extern u8 NNSi_G3dGetJointScaleSi3d[];
extern u8 NNSi_G3dGetJointScaleMaya[];
extern u8 NNSi_G3dGetJointScaleBasic[];
u32 data_02138b28[3] = {(u32) &NNSi_G3dGetJointScaleBasic, (u32) &NNSi_G3dGetJointScaleMaya, (u32) &NNSi_G3dGetJointScaleSi3d};
