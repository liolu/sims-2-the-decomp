/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 NNSi_G3dGetJointScaleBasic[];
extern u8 NNSi_G3dSendTexSRTMaya[];
extern u8 NNSi_G3dGetJointScaleMaya[];
extern u8 NNSi_G3dSendTexSRTSi3d[];
extern u8 NNSi_G3dGetJointScaleSi3d[];
extern u8 NNSi_G3dSendTexSRT3dsMax[];
extern u8 NNSi_G3dSendTexSRTXsi[];

u32 data_02138614[3] = {(u32) &NNSi_G3dGetJointScaleBasic, (u32) &NNSi_G3dGetJointScaleMaya, (u32) &NNSi_G3dGetJointScaleSi3d};
u32 data_02138620[4] = {(u32) &NNSi_G3dSendTexSRTMaya, (u32) &NNSi_G3dSendTexSRTSi3d, (u32) &NNSi_G3dSendTexSRT3dsMax,
                        (u32) &NNSi_G3dSendTexSRTXsi};
