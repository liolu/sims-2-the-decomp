/* compiler: 1.2/sp2p3  */
/* func_02011648 from children-of-mana/src/auto/func_02011648.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK ClassTypeInfo_BaseDtor();
extern M2C_UNK VmiClassTypeInfo_vtable;

/* Deleting destructor of the multiple or virtual inheritance type description (VmiClassTypeInfo_vtable). */
M2C_UNK **VmiClassTypeInfo_DeletingDtor(M2C_UNK **self) {
    *self = &VmiClassTypeInfo_vtable;
    ClassTypeInfo_BaseDtor();
    Mem_Delete(self);
    return self;
}
