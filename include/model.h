#ifndef MODEL_H
#define MODEL_H

#include "common.h"
#include "matrices.h"

struct ModelHolder {
  int methods;
  AnimatedModel *model;
};

struct Model {
  MethodOffsets *methods;
  int reserved_4[16];
  CameraNode *position;
  int position_y;
  int result;
  int reserved_50[3];
  int scale_x;
  int scale_y;
  int scale_z;
  int reserved_68[3];
  int unknown_74;
  int reserved_78[2];
  int unknown_80;
  int reserved_84;
  unsigned int mesh_count;
  TrackEntries *materials;
  TrackEntries *meshes;
  Engine *engine;
  ResourceManager *resources;
  Log *log;
  int reserved_a0;
  unsigned int material_count;
  int reserved_a8;
  CameraNode *angle_x;
  int angle_y;
  CameraNode *angle_z;
  int unknown_b8;
  int reserved_bc[2];
  int unknown_c4;
  int reserved_c8[34];
  int unknown_150;
  Camera *camera;
  int reserved_158[2];
  short duration;
  char reserved_162[2];
  Actors **actors;
  char owns_text[16];
  Steps2 *steps;
  char file_name[1];
  char reserved_17d[3];
};

struct Holder2 {
  int old_skip_name;
};

struct Record2 {
  int properties;
  int unknown_4;
};

struct Box2 {
  int has_alpha;
  int has_normals;
  int box_high_x;
  int box_high_y;
  int reserved_10[53];
};

struct Header3 {
  unsigned char unknown_0;
  signed char unknown_1;
  signed char unknown_2;
  signed char unknown_3;
  int has_normals;
  int unknown_8;
};

struct Message2 {
  int reserved_0[64];
  int green;
  int alpha;
  int green_2;
  int blue;
};

struct Resource {
  ResourceManager *resource_manager;
  int reserved_4[3];
  AnyData *angle_x;
};

struct ModelFile {
  int reserved_0[34];
  int mesh_count;
  int reserved_8c;
  Meshes2 *meshes;
  Engine *engine;
  int reserved_98;
  Log *log;
  int reserved_a0[6];
  int scale_shift;
  unsigned char flags;
  char reserved_bd[3];
  int has_bad_mesh;
};

struct NamePointer {
  int reserved_0[68];
};

struct MeshBuffers {
  TrackEntries *positions;
  int *unknown_4;
  MeshBuffers *mesh_buffers;
};

struct ModelNode {
  int reserved_0;
  Matrix transform;
};

struct ReflectionMatrix {
  int m;
  int m_2;
  int m_3;
  int reserved_c;
  int m_4;
  int m_5;
  int m_6;
  int reserved_1c;
  int m_7;
  int m_8;
  int m_9;
};

struct FrameData {
  int reserved_0[6];
  int toggled;
};

struct Holder3 {
  int reserved_0[138];
  int *unknown_228;
};

struct VertexBindings {
  int reserved_0[2];
};

struct Meshes {
  int reserved_0[160914];
};

struct Block100 {
  int reserved_0[5];
  ResourceManager *resource_manager;
};

struct Meshes2 {
  int reserved_0;
};

extern const char ModelHolder_methods[];
extern const char Model_methods[];

Model *Model_Create(Model *, Engine *);
int Model_ApplyToAllParts(AnimatedModel *, AnyData *);
int Model_ForwardCall(Holder3 *, int, int, int);
int Model_Load(ModelView *, char *);
Model *Model_SetYaw(Model *, int);
int Model_ToggleMeshFrames(AnimatedModel *, int);
int Model_Update(AnimatedModel *, int, int);
Matrix *Model_Destroy(Model *, int);
ModelHolder *ModelHolder_CreateFromFile(ModelHolder *, char *);
ModelHolder *ModelHolder_CreateFromResource(ModelHolder *, int);
int ModelHolder_ResetPose(ModelHolder *);
AnimatedModel *ModelHolder_Destroy(ModelHolder *, int);
MeshBuffers *MeshBuffers_Create(MeshBuffers *);
MeshBuffers *MeshBuffers_Destroy(MeshBuffers *, int);
int DrawSingleModel(Holder *);
int ModelFile_LoadMeshes(ModelFile *, char *);
int ModelLoader_Parse(AnimatedModel *, char *);
void ModelNode_UpdateTransform(ModelNode *);
void ReflectionMatrix_ComputeCoords(Vec3 *, int *, int, ReflectionMatrix *);

#endif
