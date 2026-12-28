// Small routines that have no C++ source: written for PC from what the original does.

#include "bioshock.h"

// A field of the object that has no name, by its distance from the start.
#define FIELD(type, offset) AT(type, this, offset)
#define SELF(type, offset) AT(type, self, offset)

// ---- Answers that never change

#define ANSWER(name, value)                                                                                            \
  int name(char *) { return value; }

ANSWER(ThuggishSplicer_AlwaysTrue, 1)
ANSWER(Steinman_AlwaysTrue, 1)
ANSWER(TriggerAction_Accept, 1)
ANSWER(TriggerAction_Accept2, 1)
ANSWER(TriggerAction_Accept3, 1)
ANSWER(TriggerAction_Ignore, 0)
ANSWER(NitroSplicer_UpdateNothing, 1)
ANSWER(NitroSplicer_UpdateNothing2, 1)
ANSWER(NitroSplicer_EnterNothing, 1)
ANSWER(NitroSplicer_LeaveState, 1)
ANSWER(LittleSister_LeaveState, 1)
ANSWER(LeadheadSplicer_LeaveState, 1)
ANSWER(LeadheadSplicer_EnterNothing, 1)
ANSWER(LeadheadSplicer_StayInState, 0)
ANSWER(LeadheadSplicer_LeaveNothing, 0)
ANSWER(Machine_LeaveState, 1)
ANSWER(Player_LeaveState, 1)
ANSWER(Player_LeaveRaise, 0)
ANSWER(Player_UpdateCasting, 0)
ANSWER(ThuggishSplicer_LeaveState, 1)
ANSWER(ThuggishSplicer_StayInState, 0)
ANSWER(ThuggishSplicer_StayInState2, 0)
ANSWER(ThuggishSplicer_EnterNothing, 0)
ANSWER(ThuggishSplicer_UpdateDead, 0)
ANSWER(BigDaddy_LeaveState, 1)
ANSWER(BigDaddy_EnterNothing, 0)
ANSWER(BigDaddy_EnterNothing2, 0)
ANSWER(BigDaddy_UpdateNothing, 0)
ANSWER(Steinman_LeaveState, 1)
ANSWER(SecurityCamera_LeaveAlarm, 0)
ANSWER(SecurityCamera_LeaveHackDelay, 0)
ANSWER(SecurityCamera_UpdateDestroyed, 0)
ANSWER(SecurityCamera_UpdateNothing, 0)
ANSWER(SecurityBot_UpdateNothing, 0)
ANSWER(Turret_EnterAttack, 0)
ANSWER(Turret_LeaveAttack, 0)
ANSWER(Turret_UpdateHit, 0)

int Animator::AddEntity(int) { return 1; }
int Animator::Apply(Mesh *, AnimationState *) { return 1; }
int Animator::LoadById(AnyData *) { return 1; }
char *Animator::LoadByName(NameBuffer *) { return (char *)1; }
int PivotAnimator::Accept() { return 1; }
int BoneAnimator::Accept() { return 1; }
int BaseEngine::Method3() { return 0; }
RenderContext *BaseEngine::Shutdown() { return NULL; }
int BufferedImage::DecodeByte(int) { return 1; }
int BufferedImage::PrepareImage() { return 1; }
int BufferedImage::FlipVertically() { return 1; }
int BufferedImage::Method7() { return 1; }
int BufferedImage::GetPixels() { return 0; }
int ImageLoader::FlipVertically() { return 1; }
int OwnedImage::FreePixels() { return 0; }
int Camera::Yaw(CameraNode *) { return 0; }
int Camera::Pitch(CameraNode *) { return 0; }
int Camera::Roll(CameraNode *) { return 0; }
int Camera::Method12() { return 0; }
int SceneNode::Update() { return 0; }
int Flame::Render() { return 0; }
int Flame::Reset() { return 0; }
int Flame::HandleMessage(EntityMessage *, int) { return 0; }
int Flame::UpdateFloorHeight() { return 0; }
int GeneMachine::Reset() { return 0; }
int GeneMachine::UpdateFloorHeight() { return 0; }
int Machine::Reset() { return 0; }
int Machine::UpdateFloorHeight() { return 0; }
int OilSlick::Render() { return 1; }
int OilSlick::Reset() { return 0; }
int OilSlick::UpdateFloorHeight() { return 0; }
int PlayingScreen::Reset() { return 0; }
int PlayingScreen::HandleMessage(EntityMessage *, int) { return 1; }
int PlayingScreen::UpdateFloorHeight() { return 0; }
int TriggerZone::Render() { return 1; }
int TriggerZone::Reset() { return 0; }
int TriggerZone::UpdateFloorHeight() { return 0; }
int VendingMachine::Reset() { return 0; }
int VendingMachine::HandleMessage(EntityMessage *, int) { return 0; }
int VendingMachine::UpdateFloorHeight() { return 0; }
int SecurityBot::CreateBaseModel() { return 0; }
int SecurityBot::CheckDestroyed() { return 0; }
int Telekinesis::StartFiring(int, int) { return 0; }
int Telekinesis::Update() { return 0; }
int Weapon::DrawHud(int, int) { return 0; }
int Weapon::IsReady(int) { return 0; }
int Weapon::Stop() { return 0; }
int Weapon::UseAmmo(int) { return 0; }
int Gun::LoadAmmo(int) { return 0; }
int Gun::PlaySound() { return 0; }
int SoundSystem::SetSlotData(int, int, int) { return 1; }
int SoundSystem::SkipSlotBytes(int, int) { return 1; }
int SoundPlayer::SetSlotData(int, int, int) { return 0; }
int SoundPlayer::SkipSlotBytes(int, int) { return 0; }
int SoundPlayer::UnloadSound(int) { return 0; }
int SoundPlayer::Method9() { return 0; }
int SoundManager::Method9() { return 0; }
int SoundManager::Shutdown() { return 0; }
int SoundManager::Stop() { return 0; }

int BoneNode::GetKind() { return 0; }
int BoneNode::Update(int, int) { return 0; }
int Bone::GetKind() { return 1; }
int Model::GetKind() { return 2; }
int AnimatedModel::GetKind() { return 3; }

int RendererBase::Initialise() { return 1; }
int RendererBase::Shutdown() {
  ((SoftwareRenderer *)this)->FreeLevel();
  return 0;
}
void RendererBase::BeginFrame() {}
int RendererBase::EndFrame() { return 0; }
int RendererBase::Begin2D() { return 0; }
RenderState *RendererBase::End2D() { return NULL; }
int RendererBase::GetWidth() { return 0; }
int RendererBase::GetHeight() { return 0; }
int RendererBase::GetModelMatrix() { return 0; }
int RendererBase::GetViewMatrix() { return 0; }
int RendererBase::Method6() { return 0; }
int RendererBase::Method9() { return 0; }
int RendererBase::Method28() { return 0; }
int RendererBase::Method31() { return 0; }
int RendererBase::SetBlendMode(int) { return 0; }
int RendererBase::SetCulling() { return 0; }
int RendererBase::SetDepthTest(int, int, int, int) { return 0; }
int RendererBase::SetDepthWrite(int) { return 0; }
int RendererBase::SetLighting(int) { return 0; }
int RendererBase::SetNormals(int) { return 0; }
int RendererBase::SetTexture(int) { return 0; }
int RendererBase::SetVertices(int) { return 0; }
void RendererBase::SetMaterial(Material *) {}

// ---- Array elements that need nothing but memory

#define ELEMENT(name, size)                                                                                            \
  int name(char *self) { return self != NULL ? (int)self : (int)operator new(size); }

ELEMENT(CutsceneActor_Create, 44)
ELEMENT(TableRecord_Create, 28)
ELEMENT(CutsceneQuad_Create, 16)
ELEMENT(ColourSlot_Create, 16)
ELEMENT(PivotKey_Create, 16)
ELEMENT(NavNode_Create, 16)
ELEMENT(NavLink_Create, 16)
ELEMENT(MaterialRecord_Create, 84)
ELEMENT(TextureCoord_Create, 8)
ELEMENT(OctreeTriangle_Create, 24)

#define ELEMENT_END(name)                                                                                              \
  int name(char *self, int free_memory) {                                                                              \
    if (free_memory != 0) {                                                                                            \
      operator delete(self);                                                                                           \
    }                                                                                                                  \
    return 0;                                                                                                          \
  }

ELEMENT_END(CutsceneLayer_Destroy)
ELEMENT_END(CutsceneQuad_Destroy)
ELEMENT_END(EffectSlot_Destroy)
ELEMENT_END(MatrixSlot_Destroy)
ELEMENT_END(ColourSlot_Destroy)
ELEMENT_END(PointSlot_Destroy)
ELEMENT_END(MaterialRecord_Destroy)
ELEMENT_END(TextureCoord_Destroy)
ELEMENT_END(SkeletonEntry_Destroy)
ELEMENT_END(PipeLink_Destroy)
ELEMENT_END(PipeNode_Destroy)

// The compiler library's helpers for arrays of objects.
extern "C" int Array_Construct(int first, int end, int step, int constructor) {
  for (; first != end; first += step) {
    ((Function)constructor)(first);
  }
  return first;
}

extern "C" int Array_Destruct(int last, int end, int step, int destructor) {
  for (; last != end; last += step) {
    ((Function)destructor)(last, 0);
  }
  return last;
}

// The number of elements is kept in front of the first one.
extern "C" int Array_New(int count, int size, int, int constructor, int) {
  int *block = (int *)operator new[](count * size + 8);
  int first = (int)&block[2];
  block[0] = size;
  block[1] = count;
  if (constructor != 0) {
    Array_Construct(first, first + count * size, size, constructor);
  }
  return first;
}

extern "C" int Array_Delete(int first, int size, int destructor, int) {
  if (first != 0) {
    int count = ((int *)first)[-1];
    if (destructor != 0) {
      Array_Destruct(first + (count - 1) * size, first - size, -size, destructor);
    }
    operator delete[]((int *)first - 2);
  }
  return 0;
}

extern "C" void CheckDivisor(int) {}

extern "C" void __rt_memclr(void *memory, unsigned int size) { memset(memory, 0, size); }

// ---- Conditions and steps of the state machines

int Player_IsAnimationFinished(char *self) { return SELF(AnimatedModel *, 0x2a8)->IsAnimationFinished(1, 0); }

int NitroSplicer_HasLostTarget(char *self) { return SELF(short, 0x398) <= 0 && SELF(int, 0x314) != 0; }

int NitroSplicer_IsAtLastPatrolPoint(char *self) { return SELF(short, 0x1b8) == SELF(unsigned char, 0x39a); }

int NitroSplicer_LeaveShocked(char *self) {
  if (SELF(int, 0x128) != 0 && SELF(short, 0x390) != 4) {
    SELF(int, 0x2e0) = 0;
  }
  SELF(int, 0x84) = 0;
  SELF(int, 0x2e4) = 30;
  return 1;
}

int NitroSplicer_LeaveEntrance(char *self) {
  SELF(int, 0x8c) = 0;
  return 1;
}

// Is this hand still holding or throwing something?
static int IsHandBusy(int hand) { return AT(int, hand, 0x174) != 0 || AT(int, hand, 0x170) != 0; }

int NitroSplicer_UpdateHold(char *self) {
  if (IsHandBusy(SELF(int, 0x304)) && IsHandBusy(SELF(int, 0x308))) {
    return (int)self;
  }
  return (int)SELF(AnimatedModel *, 0x228)->PlayAnimationSlot(2, 0);
}

int LeadheadSplicer_HasTargetChanged(char *self) {
  int changed = SELF(int, 0x2f0) == 0 || SELF(int, 0x2ec) == SELF(int, 0x2bc);
  SELF(int, 0x2f0) = 1 - changed;
  return changed;
}

int LeadheadSplicer_LeaveShocked(char *self) {
  SELF(int, 0x2cc) = 30;
  SELF(int, 0x84) = 0;
  return 0;
}

int LeadheadSplicer_LeaveBurning(char *self) {
  SELF(int, 0x84) = 0;
  return 0;
}

int LittleSister_EnterScared(char *self) {
  SELF(int, 0x1dc) = 0;
  return 0;
}

int BigDaddy_EnterFirstState(char *self) {
  if (SELF(short, 0x31c) != 3) {
    return 0;
  }
  SELF(int, 0x74) = 1;
  return (int)SELF(AnimatedModel *, 0x228)->PlayAnimationSlot(22, 0);
}

int Steinman_PlayStateAnimation(char *self) {
  int kind = SELF(short, 0x20e);
  if (kind != 1 && kind != 7) {
    return 0;
  }
  return (int)SELF(AnimatedModel *, 0x218)->PlayAnimationSlot(kind == 1 ? 9 : 10, 0);
}

int Steinman_PlayAnimation3(char *self) { return (int)SELF(AnimatedModel *, 0x218)->PlayAnimationSlot(3, 0); }
int Steinman_PlayAnimation4(char *self) { return (int)SELF(AnimatedModel *, 0x218)->PlayAnimationSlot(4, 0); }
int Steinman_PlayAnimation5(char *self) { return (int)SELF(AnimatedModel *, 0x218)->PlayAnimationSlot(5, 0); }

int Steinman_LeaveShocked(char *self) {
  SELF(int, 0x1ec) = 100;
  SELF(int, 0x84) = 0;
  return 0;
}

int Turret_IsActive(char *self) { return SELF(int, 0x3c); }

int Turret_CanSeeTarget(char *self) { return Enemy_CanSeeTarget2((Enemy2 *)self); }

int Turret_UpdateIdle(char *self) {
  if (SELF(int, 0x15c) != 0) {
    SELF(int, 0x3c) = 1;
  }
  return 0;
}

int Turret_EnterDestroyed(char *self) {
  SELF(int, 0x154) = 1;
  return 0;
}

int Turret_LeaveDestroyed(char *self) {
  SELF(int, 0x308) = 0;
  return 0;
}

int SecurityCamera_IsBeingHacked(char *self) { return SELF(unsigned char, 0x149) == 1; }

int SecurityCamera_IsHackOver(char *self) {
  return SELF(int, 0x39c) <= 0 && SELF(int, 0x394) != 0 && SELF(int, 0x40c) == 0;
}

int SecurityCamera_EnterDestroyed(char *self) {
  SELF(int, 0x154) = 100;
  return 0;
}

int SecurityCamera_StartHackDelay(char *self) {
  SELF(int, 0x154) = 15;
  return 0;
}

int SecurityCamera_UpdateHacked(char *self) {
  if (SELF(unsigned char, 0x149) == 2) {
    SELF(int, 0x13c) = 0;
  }
  return 0;
}

int SecurityBot_IsHacked(char *self) { return SELF(unsigned char, 0x149) == 2; }

int SecurityBot_IsHackFinished(char *self) { return SELF(int, 0x40c) == 0; }

int SecurityBot_HasEnemyTarget(char *self) { return SELF(int, 0x368); }

int SecurityBot_EnterFollow(char *self) {
  SELF(int, 0x154) = 100;
  return 0;
}

int SecurityBot_LeaveLastState(char *self) {
  SELF(int, 0x3a4) = 0;
  return 0;
}

// Looks for something to shoot at. A hacked bot takes whatever attacked the player.
int SecurityBot_FindTarget(char *self) {
  int hack_status = SELF(unsigned char, 0x149);
  int attacker;

  if (SELF(int, 0x3a4) != 0) {
    if (SELF(int, 0x2d8) != 0) {
      return SecurityDevice_IsTargetClose((Device *)self, 0, 0);
    }
    if (hack_status == 2) {
      attacker = AT(int, SELF(int, 0x36c), 0x254);
      if (attacker != 0 && AT(unsigned short, attacker, 6) != SELF(unsigned short, 6)) {
        SELF(int, 0x2d8) = attacker;
      }
      return 1;
    }
  }
  if (SELF(int, 0x394) == 0) {
    return 1;
  }
  if (hack_status == 0 || hack_status == 3) {
    return 0;
  }
  if (hack_status == 2 && SELF(int, 0x2d8) == 0) {
    attacker = AT(int, SELF(int, 0x36c), 0x254);
    if (attacker != 0 && AT(int, attacker, 0x78) == 0) {
      SELF(int, 0x2d8) = attacker;
    }
  }
  return 1;
}

int SecurityBot::UpdateLightColour() {
  int hack_status = FIELD(unsigned char, 0x149);
  int frame;

  FIELD(int, 0x13c) = 0;
  if (hack_status == 2) {
    frame = FIELD(int, 0x40c) == 0 ? 0 : 2;
  } else if (FIELD(int, 0x78) != 0 || FIELD(int, 0x394) != 0) {
    frame = 2;
  } else {
    if (AT(unsigned char, AT(int, FIELD(int, 0x33c), 8), 0xb8) != 9) {
      FIELD(int, 0x13c) = 1;
    }
    frame = 1;
  }
  FIELD(AnimatedModel *, 0x140)->SetCurrentFrame(frame);
  return 0;
}

int TriggerAction_ShowLevelExit(char *) {
  GetApp()->game->level->ChangeState(31, 10);
  return 0;
}

// ---- Names read from the level files. A missing one becomes "none".

static void SetName(int place, int text, int shortest) {
  const char *name = (const char *)text;
  strcpy((char *)place, (int)(strlen(name) & 255) < shortest ? "none" : name);
}

void TriggerZone_SetActionName(int zone, int index, int text) { SetName(zone + index * 100 + 0x948, text, 2); }
void TriggerZone_SetTargetName(int zone, int index, int text) { SetName(zone + index * 100 + 0xd30, text, 1); }
void BigDaddy_SetTargetName(int big_daddy, int text) { SetName(big_daddy + 0x2b4, text, 2); }
void Door_SetTextureName(int door, short index, int text) { SetName(door + index * 100 + 0x220, text, 1); }
void Sector_SetModelName(int sector, short index, int text) { SetName(sector + index * 100 + 0x79, text, 1); }

// ---- Skeletons, models and animations

int Skeleton_GetBone(int skeleton, int index) { return AT(int, AT(int, skeleton, 0x1d4), index * 4); }
int Skeleton_GetRootBone(int skeleton) { return AT(int, AT(int, skeleton, 0x1d4), 0); }

int AnimatedModel_GetCurrentAnimation(int model) {
  int part = AT(int, AT(int, model, 0x6c), AT(int, model, 0x10) * 4);
  return AT(int, AT(int, AT(int, part, 0x20), 0), 0x38);
}

int BoneNode::Method2(int, Bone *bone) {
  FIELD(BoneList, 0x6c).Append(bone);
  return 0;
}

int BoneNode::Method3() { return FIELD(int, 0x74); }

int AnimatedModel::Update(int unused, int copy_transform) { return Model::Update(unused, copy_transform); }

int Model::SetRotation(int x, int y, int z) {
  FIELD(int, 0xac) = x;
  FIELD(int, 0xb0) = y;
  FIELD(int, 0xb4) = z;
  return 0;
}

int Model::Rotate(int x, int y, int z) {
  FIELD(int, 0xac) += x;
  FIELD(int, 0xb0) += y;
  FIELD(int, 0xb4) += z;
  return 0;
}

int Model::SetScale(int x, int y, int z) {
  FIELD(int, 0x44) = x;
  FIELD(int, 0x48) = y;
  FIELD(int, 0x4c) = z;
  return 0;
}

int Model::ScaleBy(int x, int y, int z) {
  FIELD(int, 0x44) += x;
  FIELD(int, 0x48) += y;
  FIELD(int, 0x4c) += z;
  return 0;
}

int Model::Move(Vec3 *distance) { return Model::ScaleBy(distance->x, distance->y, distance->z); }

int BoneAnimation::Method2() { return 1; }

int BoneAnimation::Method3() {
  is_paused = 0;
  return 0;
}

int BoneAnimation::Method4() {
  is_paused = 1;
  return 0;
}

int BoneAnimation::Method5(unsigned int clip, int looping, int, int) {
  clip_index = clip;
  is_looping = looping;
  is_finished = 0;
  return 0;
}

int BoneAnimation::Method8() { return 0; }
int BoneAnimation::Method9() { return unknown_70; }

int Quad::Initialise(BaseEngine *engine) {
  FIELD(BaseEngine *, 0xa8) = engine;
  FIELD(int, 0xac) = AT(int, engine, 0x18);
  return 0;
}

int OilSlick::Update(BaseEngine *) {
  if (FIELD(int, 0x1c0) > 0) {
    FIELD(int, 0x1c0)--;
  }
  if (FIELD(int, 0x1c0) <= 0) {
    FIELD(int, 0x88) = 0;
  }
  return 1;
}

// ---- Images

int OwnedImage::GetPixels() { return FIELD(int, 0x5c); }

int OwnedImage::Method7() {
  FIELD(short, 0x16) = 1;
  FIELD(short, 0x18) = 0x1401;
  return 1;
}

int Image::LoadTexture() { return 0; }

void PngDecoder_ReadSignature(int decoder, int data, int size) {
  if (size != 0 && data != 0) {
    ((PngDecoder *)decoder)->ReadHeader((PngFileHeader *)data, size);
  } else {
    AT(int, decoder, 0x7c) = 48;
  }
}

// Halves how often each symbol of a compression context was seen, so that newer ones count for more.
void PpmModel_HalveCounts(int model, int) {
  int context = AT(int, model, 0x11092c);
  int entry = AT(int, context, 8);

  AT(int, context, 12) = 0;
  for (; entry != 0; entry = AT(int, entry, 4)) {
    unsigned char *count = (unsigned char *)entry + 1;
    *count >>= 1;
    if (*count == 0) {
      *count = 1;
    }
    AT(int, context, 12) += *count;
  }
}

// ---- Weapons. Each of a gun's three kinds of ammunition has a reserve in the player's inventory.

struct Ammo {
  short reserve;
  short clip;
};

static Ammo *AmmoOf(Gun *gun, int kind) { return (Ammo *)((int)gun + 0x66 + kind * 16); }
static short &Inventory(Gun *gun, int offset) { return AT(short, AT(int, gun, 0x20), offset); }
static int &AmmoState(Gun *gun, int kind, int offset) { return AT(int, gun, kind * 16 + offset); }

static int LoadGun(Gun *gun, int kind, const int *reserves) {
  AmmoState(gun, kind, 0x6c) = 0;
  if ((unsigned)kind <= 2) {
    AmmoOf(gun, kind)->reserve = reserves[kind] != 0 ? Inventory(gun, reserves[kind]) : 0;
  }
  AmmoState(gun, kind, 0x70) = 1;
  if (AmmoOf(gun, kind)->reserve > 0) {
    AmmoState(gun, kind, 0x6c) = 1;
    AmmoState(gun, kind, 0x70) = 0;
    return gun->Reload();
  }
  return 0;
}

static int ReloadGun(Gun *gun, const int *reserves) {
  int kind = gun->ammo_type;
  int clip_size = AT(unsigned char, gun, 0x95);
  Ammo *ammo = AmmoOf(gun, kind);

  if (kind <= 2) {
    ammo->reserve = reserves[kind] != 0 ? Inventory(gun, reserves[kind]) : 0;
  }
  if (ammo->clip >= clip_size) {
    return 0;
  }
  if (clip_size - ammo->clip <= ammo->reserve) {
    ammo->reserve -= clip_size - ammo->clip;
    ammo->clip = clip_size;
  } else {
    ammo->clip += ammo->reserve;
    ammo->reserve = 0;
  }
  if (kind <= 2 && reserves[kind] != 0) {
    Inventory(gun, reserves[kind]) = ammo->reserve;
  }
  return 0;
}

static int StopGun(Gun *gun, const int *reserves) {
  for (int kind = 0; kind <= 2; kind++) {
    AmmoOf(gun, kind)->reserve = Inventory(gun, reserves[kind]);
    if (AmmoOf(gun, kind)->reserve > 0) {
      AmmoState(gun, kind, 0x6c) = 1;
      AmmoState(gun, kind, 0x70) = 0;
    }
  }
  return 0;
}

static int PlayGunSound(Gun *gun) {
  AmmoState(gun, gun->ammo_type, 0x70) = 1;
  AmmoState(gun, gun->ammo_type, 0x6c) = 0;
  return 0;
}

static int IsOutOfAmmo(Gun *gun, const int *reserves) {
  int kind = gun->ammo_type;
  return kind <= 2 && Inventory(gun, reserves[kind]) <= 0 && AmmoOf(gun, kind)->clip <= 0;
}

// Would a reload help? With empty_only, only if the clip is empty.
static int CanReload(Gun *gun, int empty_only, int reserve, int second_reserve) {
  int clip = AmmoOf(gun, gun->ammo_type)->clip;
  if (empty_only != 0) {
    return clip <= 0 && Inventory(gun, reserve) > 0;
  }
  return clip < AT(unsigned char, gun, 0x95) && Inventory(gun, second_reserve) > 0;
}

static const int pistol_ammo[] = {0x152, 0x154, 0x156};
static const int shotgun_ammo[] = {0x158, 0x15a, 0x15c};
static const int machine_gun_ammo[] = {0x15e, 0x162, 0x160};
static const int machine_gun_load[] = {0x15e, 0x160, 0x162};
static const int grenade_ammo[] = {0x164, 0, 0};

int Pistol::LoadAmmo(int kind) { return LoadGun(this, kind, pistol_ammo); }
int Shotgun::LoadAmmo(int kind) { return LoadGun(this, kind, shotgun_ammo); }
int MachineGun::LoadAmmo(int kind) { return LoadGun(this, kind, machine_gun_load); }
int GrenadeLauncher::LoadAmmo(int kind) { return LoadGun(this, kind, grenade_ammo); }

int Pistol::Reload() { return ReloadGun(this, pistol_ammo); }
int Shotgun::Reload() { return ReloadGun(this, shotgun_ammo); }
int MachineGun::Reload() { return ReloadGun(this, machine_gun_ammo); }
int GrenadeLauncher::Reload() { return ReloadGun(this, grenade_ammo); }

int Pistol::Stop() { return StopGun(this, pistol_ammo); }
int Shotgun::Stop() { return StopGun(this, shotgun_ammo); }
int MachineGun::Stop() { return StopGun(this, machine_gun_ammo); }

int GrenadeLauncher::Stop() {
  AmmoOf(this, 0)->reserve = Inventory(this, 0x164);
  if (AmmoOf(this, 0)->reserve > 0) {
    AmmoState(this, 0, 0x70) = 0;
    AmmoState(this, 0, 0x6c) = 1;
  }
  return 0;
}

int Pistol::PlaySound() { return PlayGunSound(this); }
int Shotgun::PlaySound() { return PlayGunSound(this); }
int MachineGun::PlaySound() { return PlayGunSound(this); }
int GrenadeLauncher::PlaySound() { return PlayGunSound(this); }

int Pistol::SetAmmo() { return IsOutOfAmmo(this, pistol_ammo); }
int Shotgun::SetAmmo() { return IsOutOfAmmo(this, shotgun_ammo); }
int MachineGun::SetAmmo() { return IsOutOfAmmo(this, machine_gun_ammo); }
int GrenadeLauncher::SetAmmo() { return ammo_type == 0 && IsOutOfAmmo(this, grenade_ammo); }

int Pistol::GetAmmo(int empty_only) {
  // The original looks at the second kind's reserve for the third one too.
  return ammo_type <= 2 &&
         CanReload(this, empty_only, pistol_ammo[ammo_type], ammo_type == 2 ? 0x154 : pistol_ammo[ammo_type]);
}

int Shotgun::GetAmmo(int empty_only) {
  return ammo_type <= 2 && CanReload(this, empty_only, shotgun_ammo[ammo_type], shotgun_ammo[ammo_type]);
}

int MachineGun::GetAmmo(int empty_only) {
  if (ammo_type > 2) {
    return 0;
  }
  int reserve = machine_gun_ammo[ammo_type];
  return (ammo_type != 0 && CanReload(this, 1, reserve, reserve)) || CanReload(this, empty_only, reserve, reserve);
}

int GrenadeLauncher::GetAmmo(int empty_only) {
  if (ammo_type == 0) {
    return CanReload(this, empty_only, 0x164, 0x164);
  }
  return ammo_type <= 2 && AmmoOf(this, ammo_type)->clip <= 0;
}

// Tells the player to change ammunition, or that all of it has run out.
int Gun_ShowReloadTip(int gun) {
  Gun *self = (Gun *)gun;
  Ammo *ammo = AmmoOf(self, self->ammo_type);
  int message = 4;

  if (ammo->reserve != 0 || ammo->clip != 0) {
    return 0;
  }
  for (int kind = 0; kind <= 2; kind++) {
    if (AmmoOf(self, kind)->reserve > 0 || AmmoOf(self, kind)->clip > 0) {
      message = 3;
      break;
    }
  }
  int help = AT(int, GetApp()->game->level, 0x34);
  if (AT(int, help, 0x61e4) + 1 == message || AT(int, help, 0x61e0) > 7) {
    return 0;
  }
  GetApp()->game->level->player->StopVoiceLine();
  ((HelpText *)help)->Clear();
  return ((HelpText *)help)->Show(message == 3 ? 60 : 30, message);
}

// ---- Edges of triangles. Each value has its change per row right after it.

static void Advance(char *edge, int steps, int offset) { AT(int, edge, offset) += AT(int, edge, offset + 4) * steps; }

static void AdvanceColour(char *edge, int steps) {
  Advance(edge, steps, 0x20);
  Advance(edge, steps, 0x28);
  Advance(edge, steps, 0x30);
  Advance(edge, steps, 0x38);
}

static void AdvanceDepth(char *edge, int steps) {
  Advance(edge, steps, 0x10);
  Advance(edge, steps, 0x18);
}

static void AdvancePerspective(char *edge, int steps) {
  Advance(edge, steps, 0x50);
  Advance(edge, steps, 0x58);
}

int EdgeStepper_AdvanceColour(char *edge, int steps) {
  AdvanceColour(edge, steps);
  return 0;
}

int EdgeStepper_AdvanceColourAndUv(char *edge, int steps) {
  AdvanceColour(edge, steps);
  Advance(edge, steps, 0x40);
  return 0;
}

int EdgeStepper_AdvanceColourDepth(char *edge, int steps) {
  AdvanceColour(edge, steps);
  AdvanceDepth(edge, steps);
  return 0;
}

int EdgeStepper_AdvanceColourDepth2(char *edge, int steps) { return EdgeStepper_AdvanceColourDepth(edge, steps); }

int EdgeStepper_AdvanceAll(char *edge, int steps) {
  AdvanceColour(edge, steps);
  AdvanceDepth(edge, steps);
  Advance(edge, steps, 0x40);
  return 0;
}

int EdgeStepper_AdvanceAll2(char *edge, int steps) { return EdgeStepper_AdvanceAll(edge, steps); }

int EdgeStepper_AdvanceDepth(char *edge, int steps) {
  AdvanceDepth(edge, steps);
  return 0;
}

int EdgeStepper_AdvanceDepthAlpha(char *edge, int steps) {
  AdvanceDepth(edge, steps);
  Advance(edge, steps, 0x40);
  return 0;
}

int EdgeStepper_AdvancePerspective(char *edge, int steps) {
  AdvancePerspective(edge, steps);
  Advance(edge, steps, 0x48);
  Advance(edge, steps, 0x40);
  AdvanceColour(edge, steps);
  return 0;
}

int EdgeStepper_AdvancePerspectiveDepth(char *edge, int steps) {
  AdvancePerspective(edge, steps);
  return 0;
}

// ---- The software renderer's switches

int SoftwareRenderer::GetWidth() { return SCREEN_WIDTH; }
int SoftwareRenderer::GetHeight() { return SCREEN_HEIGHT; }
int SoftwareRenderer::GetModelMatrix() { return FIELD(int, 0xc8); }
int SoftwareRenderer::GetViewMatrix() { return AT(int, FIELD(int, 0xe0), 8); }

int SoftwareRenderer::Method28() {
  memset(AT(void *, FIELD(int, 0xe0), 8), 0, FIELD(int, 0xb8) * FIELD(int, 0xbc) * FIELD(int, 0xc0));
  return 0;
}

int SoftwareRenderer::Method31() {
  if (FIELD(int, 0xc8) != 0) {
    memset(FIELD(void *, 0xc8), 0, FIELD(int, 0xb8) * FIELD(int, 0xbc) * FIELD(int, 0xc4) / 8);
  }
  return 0;
}

// Draws one dot.
int SoftwareRenderer::Method32(int x, int y, int colour) {
  if (x > 0 && x <= FIELD(int, 0xb8) && y >= 0 && y < FIELD(int, 0xbc)) {
    int blue = (unsigned)(colour << 21) >> 24;
    AT(unsigned char, AT(int, FIELD(int, 0xe0), 8), (FIELD(int, 0xb8) * y + x) * FIELD(int, 0xc0)) = blue;
  }
  return 0;
}

int SoftwareRenderer::SetDepthTest(int red, int green, int blue, int alpha) {
  FIELD(int, 4) = red;
  FIELD(int, 8) = green;
  FIELD(int, 12) = blue;
  FIELD(int, 16) = alpha;
  Effects_SetFadeColor(red, green, blue, alpha);
  return 0;
}

int SoftwareRenderer::SetDepthWrite(int mode) {
  mode &= 255;
  if (FIELD(unsigned char, 0x28) == mode) {
    return 0;
  }
  FIELD(unsigned char, 0x28) = mode;
  switch (mode) {
  case 0:
    Render_Disable(4);
    Render_Disable(0);
    break;
  case 1:
    Render_SetBlendFunction(6, 7, 0);
    Renderer_Enable(4);
    break;
  case 2:
    Render_SetBlendFunction(1, 7, 0);
    Renderer_Enable(4);
    break;
  case 3:
    Render_SetBlendFunction(1, 8, 0);
    Renderer_Enable(4);
    break;
  case 4:
    Render_Disable(0);
    break;
  case 5:
    Effects_SetFadeAmount(4, 0, 0);
    Renderer_Enable(0);
    break;
  }
  return 0;
}

int SoftwareRenderer::SetTexture(int texture) {
  if (FIELD(int, 0x30) != texture) {
    FIELD(int, 0x30) = texture;
    Renderer_BindTexture(1, texture);
  }
  return 0;
}

int SoftwareRenderer::SetVertices(int enabled) {
  FIELD(unsigned char, 0x2c) = enabled;
  if (enabled == 0) {
    Render_DisableClientState(2);
  } else if (enabled == 1) {
    EnableClientState(2);
  }
  return 0;
}

// ---- Sound volumes

int SoundManager::SetVolume(int slot, int volume) {
  int buffer = FIELD(int, slot * 4 + 12);
  if (buffer == 0) {
    return 0;
  }
  int media = AT(int, buffer, 4);
  return ((Function)AT(int, AT(int, media, 0), 16))(media, 4, (volume > 100 ? 100 : volume) & 0xffff, 0);
}

int SoundManager::Method11(int slot) { return AT(unsigned char, FIELD(int, slot * 4 + 12), 12); }

int SoundPlayer::SetVolume(int, int) {
  if (volume > 100) {
    volume = 100;
  }
  return ((Function)AT(int, AT(int, media, 0), 48))(media, volume & 0xffff);
}

int SoundPlayer::Method11(int slot) {
  int buffer = (unsigned)slot < 20 ? FIELD(int, 0x1c) : 0;
  return buffer != 0 ? AT(unsigned char, buffer, 4) : 0;
}

// ---- Keys. Each has its state at 4 and whether it was let go at 0x190.

static unsigned int KeyIndex(int key) { return (key - 0xe020) & 0xffff; }
#define KEY_STATE(index) FIELD(int, 4 + (index) * 4)
#define KEY_LET_GO(index) FIELD(int, 0x190 + (index) * 4)

int InputManager::IsKeyDown(int key) { return KeyIndex(key) <= 0x62 ? KEY_STATE(KeyIndex(key)) : 0; }

int InputManager::ClearKey(unsigned short key) {
  if (KeyIndex(key) <= 0x62) {
    KEY_STATE(KeyIndex(key)) = 0;
  }
  return 0;
}

int InputManager::ClearAllKeys() {
  for (int i = 0; i < 0x62; i++) {
    KEY_STATE(i) = 0;
    KEY_LET_GO(i) = 0;
  }
  FIELD(short, 0x18c) = -1;
  return 0;
}

int InputManager::KeyPressed() {
  for (int i = 0; i < 0x62; i++) {
    KEY_STATE(i) = 0;
  }
  return 0;
}

int InputManager::KeyReleased(int key, int modifiers, int) {
  FIELD(short, 0x18e) = modifiers;
  if (KeyIndex(key) <= 0x62) {
    KEY_STATE(KeyIndex(key)) = 1;
    FIELD(short, 0x18c) = KeyIndex(key);
    KEY_LET_GO(KeyIndex(key)) = 0;
  }
  return 0;
}

int InputManager::Method6(int mask) { return (FIELD(unsigned short, 0x18e) & mask) != 0; }

int InputManager::Method7(int key, int modifiers, int) {
  FIELD(short, 0x18e) = modifiers;
  if (KeyIndex(key) <= 0x62) {
    FIELD(short, 0x18c) = 0x62;
    KEY_LET_GO(KeyIndex(key)) = 1;
  }
  return 0;
}

int InputManager::GetLastKey() { return (FIELD(unsigned short, 0x18c) + 0xe020) & ~0x10000; }

int InputManager::Method9() {
  for (int i = 0; i < 0x62; i++) {
    if (KEY_LET_GO(i) != 0) {
      KEY_STATE(i) = 0;
      KEY_LET_GO(i) = 0;
    }
  }
  return 0;
}

int InputManager::IsAnyKeyDown(int key) { return KeyIndex(key) <= 0x62 && (KEY_LET_GO(KeyIndex(key)) & 15) != 0; }

// ---- The clock

static unsigned int ClockTime() { return AT(Function, GET_HELPER(), 0xac)(); }
static unsigned int UpTime() { return AT(Function, GET_HELPER(), 0xb0)(); }

int Timer::Method3() { return FIELD(int, 8) - FIELD(int, 4); }
int Timer::Method4() { return ClockTime(); }
int Timer::Method5() { return ClockTime() / 1000; }
int Timer::Method6() { return UpTime(); }
int Timer::Method7() { return UpTime() / 1000; }

// ---- Files, through the phone's own file interface

static int CallFile(int file, int method, int first, int second) {
  return ((Function)AT(int, AT(int, file, 0), method))(file, first, second);
}

int FileManager::Read(int file, int data, int size) { return CallFile(file, 12, data, size); }
int FileManager::ReadByte(int file, int data, int size) { return CallFile(file, 12, data, size); }
int FileManager::Write(int file, int data, int size) { return CallFile(file, 20, data, size); }
int FileManager::WriteByte(int file, int data, int size) { return CallFile(file, 20, data, size); }
int FileManager::Seek(int file, int origin, int distance) { return CallFile(file, 28, (signed char)origin, distance); }

int FileManager::GetSize(int file) {
  int info[19];
  CallFile(file, 24, (int)info, 0);
  return info[2];
}

int FileManager::ReadLine(int file) {
  unsigned char value = 0;
  CallFile(file, 12, (int)&value, 1);
  return value;
}

// Reads a word and turns it into a number.
int FileManager::Rewind(int file) {
  String word;
  ((FileManager *)&word)->FileManager::ReadWord(this, file);
  int number = ATOI(word.CStr());
  FREE(word.data);
  return number;
}

int GameEngine::Method3() {
  int object = FIELD(int, 0x58);
  return ((Function)AT(int, AT(int, object, 0), 28))(object);
}
