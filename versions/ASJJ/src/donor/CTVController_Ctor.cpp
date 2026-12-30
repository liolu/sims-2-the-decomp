/* compiler: 1.2/sp2p3  */
/* func_02030c94 from sims-2-the/src/auto/func_02030c94.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef long s32;
typedef s32 M2C_UNK;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32);
};
extern "C" {
extern void CController_Ctor(...);
extern void ControllerParams_SetType(...);
extern void ControllerParams_Ctor(...);
extern s8 Random_GetRange(...);
extern M2C_UNK CTVController_vtable;

/* Constructs controller 64: television off (+0x28), no sound (+0x2C), frame 0 (+0x30) and a random channel from 0
 * to 4 (+0x31). */
void *CTVController_Ctor(void *self, void *createInfo) {
    u8 *p = (u8 *) self;
    void *params;
    CController_Ctor(self, createInfo, p + 0x18);
    params                                = p + 0x18;
    (*(M2C_UNK **) ((s8 *) (self) + (0))) = &CTVController_vtable;
    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0x40);
    (*(s16 *) ((s8 *) (self) + (0x10))) = 0x40;
    ((VA *) self)->f3((*(s32 *) ((s8 *) (createInfo) + (4))));
    (*(s8 *) ((s8 *) (self) + (0x28)))  = 0;
    (*(s8 *) ((s8 *) (self) + (0x29)))  = 0;
    (*(s32 *) ((s8 *) (self) + (0x2C))) = 0;
    (*(s8 *) ((s8 *) (self) + (0x30)))  = 0;
    (*(s8 *) ((s8 *) (self) + (0x31)))  = Random_GetRange(0, 4);
    (*(s32 *) ((s8 *) (self) + (0x34))) = 0;
    return self;
}
}
