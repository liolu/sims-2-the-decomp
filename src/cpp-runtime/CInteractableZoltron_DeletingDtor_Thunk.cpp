/* compiler: 1.2/sp2p3 */
/* thunkobj: CInteractableZoltron_DeletingDtor_Thunk -> CInteractableZoltron_DeletingDtor */
/* CInteractableZoltron_DeletingDtor_Thunk: this-adjusting thunk (this -= 76) of the override CInteractableZoltron_DeletingDtor
   in the vtable of the second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched
   in its own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void CInteractableZoltron_DeletingDtor(void);

struct ThunkB0_CInteractableZoltron_DeletingDtor_Thunk {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_CInteractableZoltron_DeletingDtor_Thunk {
    virtual void Target();
};
struct Thunk_CInteractableZoltron_DeletingDtor_Thunk : ThunkB0_CInteractableZoltron_DeletingDtor_Thunk,
                                                       ThunkB1_CInteractableZoltron_DeletingDtor_Thunk {
    virtual void Key();
    void Target();
};

void Thunk_CInteractableZoltron_DeletingDtor_Thunk::Key() {}
