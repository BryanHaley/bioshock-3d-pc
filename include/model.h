#ifndef MODEL_H
#define MODEL_H

#include "common.h"
#include "scene_node.h"

class ModelHolder {
public:
  ModelHolder(char *file_name);
  ModelHolder(int resource_id);
  virtual ~ModelHolder();

  int ResetPose();

  AnimatedModel *model;
  int reserved_8;
};

class Model : public BoneNode {
public:
  Model(GameEngine *engine);
  virtual ~Model();
  virtual int GetKind();
  virtual int Update(int unused0, int copy_transform);
  virtual int LoadMeshes(char *data);
  virtual int ReadTexturedRecordList(char *data);
  virtual void UpdateTransform();
  virtual int SetRotation(int argument1, int argument2, int argument3);
  virtual int Rotate(int argument1, int argument2, int argument3);
  virtual void SetTranslation(Vec3 *translation);
  virtual int SetScale(int argument1, int argument2, int argument3);
#ifdef PC
  virtual int Move(Vec3 *distance);
#else
  virtual int Move();
#endif
#ifdef PC
  virtual int ScaleBy(int x, int y, int z);
#else
  virtual int ScaleBy();
#endif

  int GetCurrentFrame(int animation_type, int part_index);
  int GetFrameCount(int animation_type, int part_index);
  int Load(char *file_name);
  int PauseAnimation(int animation_type, int part_index);
  int OpenPrompt(int first_value, int second_value);
  int ApplyToAllParts(AnyData *value);
  int ForwardCall(int first, int second, int third);
  Model *SetYaw3(int yaw);
  int ToggleMeshFrames(int detail);
  void AddTransition(int condition, SecurityBotState *next_state);

  unsigned int part_count;
  Block119 *materials;
  Meshes2 *meshes;
  GameEngine *engine;
  ResourceManager *resources;
  Log *log;
  int reserved_a0;
  unsigned int resource_count;
  AnyData *file_name;
  CameraNode *yaw;
  CameraNode *pitch;
  CameraNode *roll;
  int scale_shift;
  unsigned char flags;
  char reserved_bd[3];
  int has_bad_mesh;
  int animation_speed;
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

struct NamePointer {
  int reserved_0[68];
};

class MeshBuffers {
public:
  MeshBuffers();
  ~MeshBuffers();

  TrackEntries *positions;
  int *unknown_4;
  MeshBuffers *mesh_buffers;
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

#ifndef PC
extern const char ModelHolder_methods[];
extern const char Model_methods[];
#endif

int Model_Load(ModelView *, char *);

#endif
