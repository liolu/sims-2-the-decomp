/* compiler: 1.2/sp2p3 */
/* thunkobj: CInteractableDanishDresser_DeletingDtor_Thunk -> CInteractableDanishDresser_DeletingDtor */
/* CInteractableDanishDresser_DeletingDtor_Thunk: this-adjusting thunk (this -= 76) of the override
   CInteractableDanishDresser_DeletingDtor in the vtable of the second base, emitted by mwcc with the vtable (TU of the key
   function). The override itself is matched in its own file: it stays external here. Build step: thunkgen.thunkobj (keep the
   thunk, rename it). */
extern "C" void CInteractableDanishDresser_DeletingDtor(void);

struct ThunkB0_CInteractableDanishDresser_DeletingDtor_Thunk {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_CInteractableDanishDresser_DeletingDtor_Thunk {
    virtual void Target();
};
struct Thunk_CInteractableDanishDresser_DeletingDtor_Thunk : ThunkB0_CInteractableDanishDresser_DeletingDtor_Thunk,
                                                             ThunkB1_CInteractableDanishDresser_DeletingDtor_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CInteractableDanishDresser_DeletingDtor_Thunk::Key() {}
