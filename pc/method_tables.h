// The tables of methods that the game's code puts into objects itself.
#ifndef METHOD_TABLES_H
#define METHOD_TABLES_H

// An entity that is about to become something else, as its creator does by hand.
struct BasicEntity : public Entity {
  BasicEntity(char *name) : Entity(name) {}
  int Update(BaseEngine *) { return 0; }
  int Render() { return 0; }
  int HandleMessage(EntityMessage *, int) { return 0; }
  int UpdateFloorHeight() { return 0; }
  int Reset() { return 0; }
};

// The table of a class, taken from an object that is made once and never used.
template <class Class, class... Arguments> const void *const *TableOf(Arguments... arguments) {
  alignas(8) static unsigned char place[sizeof(Class)];
  static const void *const *table = *(const void *const **)new (place, InPlace()) Class(arguments...);
  return table;
}

template <class Class> void RunDestroy(void (Class::*routine)(int), void *object, int free_memory) {
  (((Class *)object)->*routine)(free_memory);
}
template <class Class> void RunDestroy(void (*routine)(Class *, int), void *object, int free_memory) {
  routine((Class *)object, free_memory);
}

// A table with nothing but a routine that ends the object.
template <auto routine> struct DestroyOnly {
#ifdef _MSC_VER
  virtual int Destroy(int free_memory) {
    RunDestroy(routine, this, free_memory);
    return (int)this;
  }
#else
  // Other compilers have two entries in place of the number.
  virtual void Destroy() { RunDestroy(routine, this, 0); }
  virtual void DestroyAndFree() { RunDestroy(routine, this, 1); }
#endif
};

template <auto routine> const void *const *DestroyTable() { return TableOf<DestroyOnly<routine>>(); }

struct EventMethods;
struct ImageFactory;
void FreeState(char *state, int free_memory);
void Player_DestroySecondBase(char *base, int free_memory);
const void *const *NoMethods();
const void *const *SoftwareRendererTable();
const void *const *SkeletalModelTable();
template <> const void *const *TableOf<EventMethods>();
template <> const void *const *TableOf<ImageFactory>();

#define AnimationManager_methods (DestroyTable<&AnimationManager::Delete>())
#define Array4_methods (DestroyTable<&Array4::Destroy2>())
#define Array5_methods (DestroyTable<&Array5::Destroy>())
#define Array_methods (DestroyTable<&Array::DestroyAlternate>())
#define SoundSystem_methods (NoMethods())
#define BoneAnimation_methods (TableOf<BoneAnimation>())
#define BoneClip_methods (TableOf<BoneClip>())
#define BoneList_methods (DestroyTable<&BoneList::Destroy>())
#define BoneNode_methods (TableOf<BoneNode>())
#define Bone_methods (TableOf<Bone>())
#define Buffer_methods (DestroyTable<&Buffer::TextBufferDestroy>())
#define ByteChannel_array_methods (DestroyTable<&ByteChannel_array::Destroy5>())
#define Clip_methods (TableOf<BoneClipBase>())
#define ColourArray_methods (DestroyTable<&ColourArray::Destroy>())
#define Cutscene_methods (TableOf<Cutscene>())
#define EventList_methods (DestroyTable<&EventList::Destroy>())
#define FileManager_methods (TableOf<FileManager>())
#define InputManager_methods (TableOf<InputManager>())
#define IntList_methods (DestroyTable<&IntList::Destroy>())
#define IntList_methods2 (DestroyTable<&ModelList_Destroy>())
#define ItemArray_methods (DestroyTable<&ItemArray::Destroy>())
#define KeyList_methods (DestroyTable<&KeyList::Destroy>())
#define LabelList_methods (DestroyTable<&LabelList::Destroy4>())
#define List10_methods (DestroyTable<&List10::Destroy>())
#define List11_methods (DestroyTable<&List11::Destroy>())
#define List13_methods (DestroyTable<&List13::Destroy2>())
#define List14_methods (DestroyTable<&List14::Destroy3>())
#define List2_methods (DestroyTable<&ProductList::Destroy2>())
#define List4_methods (DestroyTable<&List4::Destroy>())
#define List7_methods (DestroyTable<&List7::Destroy4>())
#define OrientedNode_methods (TableOf<OrientedNode>())
#define OwnedList_methods (TableOf<OwnedList>())
#define PackedChannel_array_methods (DestroyTable<&PackedChannel_array::Destroy>())
#define PointMarker_methods (TableOf<PointMarker>(InPlace()))
#define PtrList_methods (DestroyTable<&PtrList::Destroy3>())
#define RendererBase_methods (TableOf<RendererBase>())
#define SceneNode_methods (TableOf<SceneNode>())
#define SecurityBotStateMachine_methods (DestroyTable<&FreeState>())
#define SecurityBotState_methods (DestroyTable<&FreeState>())
#define SkeletalModel_methods (SkeletalModelTable())
#define SoftwareRenderer_methods (SoftwareRendererTable())
#define SoundManager_methods (TableOf<SoundManager>())
#define StateMachine_methods (DestroyTable<&FreeState>())
#define State_methods (DestroyTable<&FreeState>())
#define StringArray_methods (DestroyTable<&StringArray::Destroy>())
#define StringManager_methods (DestroyTable<&StringManager::Destroy>())
#define TextureManager_methods (DestroyTable<&TextureManager::Destroy>())
#define Timer_methods (TableOf<Timer>())
#define TrackList_methods (DestroyTable<&TrackList::Destroy>())
#define TriggerActionList_methods (DestroyTable<&TriggerActionList::Destroy>())
#define TriggerTargetList_methods (DestroyTable<&TriggerTargetList::Destroy>())
#define TurretStateMachine_methods (DestroyTable<&FreeState>())
#define TurretState_methods (DestroyTable<&FreeState>())
#define Vec3List_methods (DestroyTable<&PointerList::DestroyItems>())
#define VectorChannel_array_methods (DestroyTable<&VectorChannel_array::Destroy>())
#define VendingMachine_methods (TableOf<VendingMachine>(InPlace()))
#define VentList_methods (DestroyTable<&VentList::Destroy>())
#define sequence_methods (TableOf<EventMethods>())
#define table_10 (DestroyTable<&FreeState>())
#define table_11 (DestroyTable<&FreeState>())
#define table_12 (DestroyTable<&FreeState>())
#define table_13 (DestroyTable<&FreeState>())
#define table_14 (DestroyTable<&FreeState>())
#define table_15 (DestroyTable<&FreeState>())
#define table_16 (DestroyTable<&FreeState>())
#define table_17 (DestroyTable<&FreeState>())
#define table_18 (DestroyTable<&Player_DestroySecondBase>())
#define table_19 (NoMethods())
#define table_2 (DestroyTable<&FreeState>())
#define table_3 (DestroyTable<&FreeState>())
#define table_4 (DestroyTable<&FreeState>())
#define table_5 (TableOf<ImageFactory>())
#define table_6 (DestroyTable<&FreeState>())
#define table_7 (NoMethods())
#define table_8 (DestroyTable<&FreeState>())
#define table_9 (DestroyTable<&FreeState>())
#define text_divide_by_zero (NoMethods())

#endif
