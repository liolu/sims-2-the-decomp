/* compiler: 1.2/sp2p3 */
/* thunkobj: CInteractableCouch_DeletingDtor_Thunk -> CInteractableCouch_DeletingDtor */
/* CInteractableCouch_DeletingDtor_Thunk: this-adjusting thunk (this -= 76) of the override CInteractableCouch_DeletingDtor in
   the vtable of the second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in
   its own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CInteractableCouch_DeletingDtor(void);

struct ThunkB0_CInteractableCouch_DeletingDtor_Thunk {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_CInteractableCouch_DeletingDtor_Thunk {
    virtual void Target();
};
struct Thunk_CInteractableCouch_DeletingDtor_Thunk : ThunkB0_CInteractableCouch_DeletingDtor_Thunk,
                                                     ThunkB1_CInteractableCouch_DeletingDtor_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CInteractableCouch_DeletingDtor_Thunk::Key() {}
