// The tables of methods that the game's code puts into objects itself.

#include "bioshock.h"

// Calls a method with room for 12 arguments, and tidies up no matter how many of them it takes.
#ifdef _MSC_VER
__declspec(naked) int CallMethod(void *, void *, const int *) {
  __asm {
    push ebp
    mov ebp, esp
    push esi
    push edi
    sub esp, 48
    mov esi, [ebp + 16]
    mov edi, esp
    mov ecx, 12
    cld
    rep movsd
    mov ecx, [ebp + 12]
    call dword ptr [ebp + 8]
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret
  }
}
#else
int CallMethod(void *method, void *object, const int *a) {
  typedef int (*Routine)(void *, int, int, int, int, int, int, int, int, int, int, int, int);
  return ((Routine)method)(object, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]);
}
#endif

// States and their machines hold nothing that must be cleaned up.
void FreeState(char *state, int free_memory) {
  if (free_memory != 0) {
    operator delete(state);
  }
}

// The player has a second base in the middle, whose end is the end of the whole player.
void Player_DestroySecondBase(char *base, int free_memory) {
  char *player = base - 320;
  VCALL(player, OBJECT_DESTROY)(player, free_memory);
}

// For objects that have already ended.
const void *const *NoMethods() {
  static const void *const none[40] = {};
  return none;
}

// Sets up an animation event.
struct EventMethods {
  virtual int SetFrame(int frame) {
    ((Sequence *)this)->unknown_14 = frame;
    return 0;
  }
#ifndef _MSC_VER
  virtual void Unused() {}
#endif
  virtual int SetName(char *name) {
    ((String *)&((Sequence *)this)->unknown_4)->AssignText(name);
    return 0;
  }
};

template <> const void *const *TableOf<EventMethods>() {
  static EventMethods methods;
  return *(const void *const **)&methods;
}

// Makes and ends images for the engine.
struct ImageFactory {
  virtual void Destroy(int free_memory) {
    if (free_memory != 0) {
      operator delete(this);
    }
  }
#ifndef _MSC_VER
  virtual void DestroyAndFree() { operator delete(this); }
#endif
  virtual Image *Create() { return new Image(engine); }
  virtual void Delete(Image *image) { delete image; }

  GameEngine *engine;
};

template <> const void *const *TableOf<ImageFactory>() {
  static ImageFactory factory;
  return *(const void *const **)&factory;
}

// A copy of a class's table with some entries changed.
static void CopyTable(const void **table, int size, const void *const *from, const void *const *end) {
  memcpy(table, from, size * sizeof(void *));
  memcpy(table, end, (EXTRA_ENTRIES + 1) * sizeof(void *));
}

const void *const *SoftwareRendererTable() {
  static const void *table[40];
  if (table[0] == NULL) {
    CopyTable(table, 33 + EXTRA_ENTRIES, TableOf<SoftwareRenderer>(), DestroyTable<&SoftwareRenderer_Destroy>());
  }
  return table;
}

SoftwareRenderer::~SoftwareRenderer() {}

struct SkeletalModelKind : public BoneNode {
  virtual int GetKind() { return 4; }
};

const void *const *SkeletalModelTable() {
  static const void *table[10];
  if (table[0] == NULL) {
    CopyTable(table, 6 + EXTRA_ENTRIES, TableOf<SkeletalModelKind>(), DestroyTable<&SkeletalModel_Destroy>());
  }
  return table;
}
