#ifndef TONICS_H
#define TONICS_H

#include "common.h"
#include "props.h"

class GeneMachine : public Prop {
public:
  GeneMachine(char *name, int context);
  virtual ~GeneMachine();
  virtual int Update(BaseEngine *engine);
  virtual int Render();
  virtual int HandleMessage(EntityMessage *message, int extra);
  virtual int UpdateFloorHeight();
  virtual int Reset();

  void LoadModel(char *unused_value);

  unsigned char category;
  unsigned char item;
  char reserved_38a[2];
};

struct Shelf {
  char reserved_0[2];
  short unknown_2;
  int reserved_4;
  unsigned short *unknown_8;
};

struct Message4 {
  int reserved_0[2];
  unsigned char unknown_8;
};

#ifndef PC
extern const char GeneMachine_methods[];
extern const char text_onics_improve_your_ability[];
#endif

char *GeneMachine_SetTonic(GeneMachine *, AnyData *, int);
char *TonicType_GetName(int, int);

#endif
