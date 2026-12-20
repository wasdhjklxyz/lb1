// batman/unk_004ff120.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004ff120
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004ff140
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004ff180
static i32 NuASin(f32 sin);

// STUB: LEGOBATMAN 0x004ff310
short FUN_004ff310(f32 c) {
  i32 r = 0x4000;
  r -= NuASin(c);
  return (short)r;
}

// FUNCTION: LEGOBATMAN 0x004ff340
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004ff400
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004ff420
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004ff120(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004ff180(f32 a) { return NuASin(a); }

#include "../gameapi/gameobject_unk.h"
#include <stddef.h>

struct TfGameCharData {
  char pad0[0x13c];
  u32 flags_13c;
};
struct TfCharData {
  char pad0[0x24];
  TfGameCharData *game_character;
};
struct TfObject {
  char pad0[0x54];
  TfCharData *character_data;
  char pad58[0x1fc - 0x58];
  u32 flags_1fc;
  char pad200[0x257 - 0x200];
  char dead;
  char pad258[0xb64 - 0x258];
  void *glow_object;
  f32 glow_radius_unused;
  f32 glow_alpha;
  char pad_tail[0x1648 - 0xb70];
};

struct Unk4fff00Obj {
  char pad0[0xb58];
  nuvec_s v58;
  i32 i64;
  char pad68[0xb6c - 0xb68];
  f32 f6c;
  char pad70[0xb78 - 0xb70];
  f32 f78;
  char pad7c[0xb83 - 0xb7c];
  u8 b83;
};

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

struct FzItem {
  char pad0[0x28];
  nuvec_s pos;
  struct {
    char pad0[0x18];
    i32 f18;
  } *f34;
  char pad38[0x94 - 0x38];
  u8 f94;
  char pad95[0xc8 - 0x95];
  u32 flags;
  char padcc[0xcc - 0xcc];
};
struct FzList {
  FzItem *items;
  char pad4[4];
  u16 count;
};
struct FzWorld {
  char pad0[0x47b4];
  FzList *list;
};
struct FzChar {
  char pad0[0x237];
  u8 f237;
};
struct FzObj {
  char pad0[0x54];
  struct {
    char pad0[0x24];
    FzChar *ch;
  } *f54;
  char pad58[0x5a - 0x58];
  u16 f5a;
  char pad5c[0x80 - 0x5c];
  nuvec_s v80;
};
extern i8 g_unk009ce749;
extern "C" void NuVecRotateY(nuvec_s *out, nuvec_s *v, i32 a);
extern "C" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern "C" int NuSPrintf(char *buf, char *fmt, ...);
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x009451c8
extern i16 g_unk009451c8;

// STUB: LEGOBATMAN 0x004ff6d0
FzItem *Transform_FindFreezeObstacleTarget(FzWorld *world, FzObj *obj, f32 *out,
                                           f32 radius) {
  FzItem *found;
  FzItem *item;
  nuvec_s dir;
  nuvec_s d;
  nuvec_s lo;
  nuvec_s hi;
  f32 dist;
  i32 i;
  char buf[32];
  found = 0;
  if (out == 0) {
    return 0;
  }
  radius = *out;
  item = world->list->items;
  NuVecRotateY(&dir, &v001, obj->f5a);
  NuVecNorm(&dir, &dir);
  i = 0;
  lo.x = obj->v80.x - radius;
  lo.y = obj->v80.y - radius;
  lo.z = obj->v80.z - radius;
  hi.x = radius + obj->v80.x;
  hi.y = obj->v80.y + radius;
  hi.z = radius + obj->v80.z;
  if (world->list->count != 0) {
    do {
      if ((item->flags & 1) != 0 && (item->flags & 2) != 0 &&
          (item->f94 & 2) != 0 && obj->f54->ch->f237 == g_unk009ce749 &&
          item->f34->f18 != 2 && item->pos.x >= lo.x && item->pos.x <= hi.x &&
          item->pos.z >= lo.z && item->pos.z <= hi.z && item->pos.y >= lo.y &&
          item->pos.y <= hi.y) {
        dist = NuVecDistSqr(&item->pos, &obj->v80, &d);
        d.y = 0.0f;
        NuVecNorm(&d, &d);
        if (dist < *out) {
          if (FUN_004ff310(dir.x * d.x + dir.z * d.z) < g_unk009451c8) {
            NuSPrintf(buf, "%p [%p]", FUN_004ff310(dir.x * d.x + dir.z * d.z),
                      g_unk009451c8);
            *out = dist;
            found = item;
          } else {
            NuSPrintf(buf, "%p [%p]", FUN_004ff310(dir.x * d.x + dir.z * d.z),
                      g_unk009451c8);
          }
        }
      }
      i++;
      item = (FzItem *)((char *)item + 0xcc);
    } while (i < (i32)world->list->count);
  }
  return found;
}

struct DrawBeamP8 {
  char pad0[0x348];
  i32 e348;
  char pad1[0x5dc - 0x34c];
  i32 e5dc;
  char pad2[0x870 - 0x5e0];
  i32 e870;
};
struct DrawBeamP138 {
  char pad0[8];
  DrawBeamP8 *p8;
};
struct DrawBeamWorld {
  char pad0[0x138];
  DrawBeamP138 *p138;
};
struct DrawBeamChar {
  char pad0[0x1f0];
  i8 f1f0;
  char pad1[0x237 - 0x1f1];
  u8 f237;
};
struct DrawBeamObj {
  char pad0[0x54];
  struct {
    char pad0[0x24];
    DrawBeamChar *ch;
  } *f54;
  char pad58[0x80 - 0x58];
  nuvec_s v80;
  char pad8c[0x246 - 0x8c];
  u16 f246;
};
extern "C" f32 NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuVecMag(nuvec_s *v);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
void NuMtxSetRotationX(void *m, i32 a);
void NuMtxRotateY(void *m, i32 a);
void AddVariableShotDebrisEffectTimed5(i32 effect, nuvec_s *position,
                                       nuvec_s *momentum, nuvec_s *delta,
                                       i32 count, f32 duration, void *emitter,
                                       void *particle, u16 priority, i8 flags);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 GetSfxId(const char *name);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
// GLOBAL: LEGOBATMAN 0x00960894
extern DrawBeamWorld *WORLD;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00851400
extern f32 g_unk00851400;
// GLOBAL: LEGOBATMAN 0x009ce749
extern i8 g_unk009ce749;
// GLOBAL: LEGOBATMAN 0x009ce74a
extern i8 g_unk009ce74a;

// STUB: LEGOBATMAN 0x004ffbf0
void Transform_DrawBeam(DrawBeamObj *obj, nuvec_s *target) {
  nuvec_s v;
  nuvec_s w;
  f32 m[16];
  nuvec_s *from;
  i32 kind;
  u16 ang;
  i8 c = obj->f54->ch->f1f0;
  if (c != -1) {
    from = (nuvec_s *)((char *)obj + c * 0x40 + 0xbc8);
  } else {
    from = &obj->v80;
  }
  NuVecDist(target, from, &v);
  kind = obj->f54->ch->f237;
  if (kind == g_unk009ce749) {
    w = v;
    w.y = 0.0f;
    i16 s = 0x4000;
    s -= NuASin(
        (f32)((f64)NuVecDot(&w, &v) / ((f64)NuVecMag(&v) * (f64)NuVecMag(&w))));
    ang = s;
    if (v.y > 0.0f) {
      ang = -ang;
    }
    NuMtxSetRotationX(&m, ang + 0x4000);
    NuMtxRotateY(&m, obj->f246);
    AddVariableShotDebrisEffectTimed5(WORLD->p138->p8->e870, from, &v, &v, 0x40,
                                      FRAMETIME, &m, 0, 20000, 0);
    AddVariableShotDebrisEffectTimed5(WORLD->p138->p8->e870, from, &v, &v, 0x40,
                                      FRAMETIME, &m, 0, 20000, 0);
    AddVariableShotDebrisEffectTimed1(WORLD->p138->p8->e5dc, target, 0x12,
                                      FRAMETIME, 0, 0, 0);
    if (ParticlesPerSecond(g_unk00851400, FRAMETIME) != 0) {
      PlaySfxById(GetSfxId("FreezeGun_Shoot"), target);
    }
  } else if (kind == g_unk009ce74a) {
    AddVariableShotDebrisEffectTimed5(WORLD->p138->p8->e348, from, &v, 0, 5,
                                      FRAMETIME, 0, 0, 0, 0);
    if (ParticlesPerSecond(g_unk00851400, FRAMETIME) != 0) {
      PlaySfxById(GetSfxId("Jump"), target);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004fff00
void Unk_ResetGlowState(Unk4fff00Obj *o) {
  if (o->b83 == 0x25 || o->b83 == 0x24) {
    o->b83 = 0xff;
    o->f6c = 0.0f;
    o->v58 = v000;
    o->f78 = 0.0f;
    o->i64 = 0;
  }
}

struct TdEffects {
  char pad0[0x5b4];
  i32 snow[15];
  i32 leaf[15];
};
struct TdInner {
  char pad0[8];
  TdEffects *effects;
};
struct TdWorld {
  char pad0[0x138];
  TdInner *inner;
};

extern "C" TdWorld *WorldInfo_CurrentlyActive(void);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
extern "C" f32 NuFloatRand(void *rand);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
extern "C" void AddVariableShotDebrisEffectTimed3(i32 effect, nuvec_s *pos,
                                                  void *momentum, i32 count,
                                                  f32 time, void *emitter,
                                                  void *particle);
extern "C" void *AddGameMessage(char *text, nuvec_s *position, f32 scale,
                                nuvec_s *target, f32 target_scale, u8 r, u8 g,
                                u8 b, u32 flags, f32 f);
extern char *pNuCam;
extern char *GameCam;
extern char GAMERAND[];
extern f32 FRAMETIME;
extern f32 g_unk009451cc;
extern f32 g_unk00ab3708;
extern f32 g_unk00ab370c;
extern signed char g_unk009ce749;
extern signed char g_unk009ce74a;

// STUB: LEGOBATMAN 0x004fff70
void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b) {
  TdWorld *world = WorldInfo_CurrentlyActive();
  f32 d2;
  nuvec_s p;
  nuvec_s dir;
  NuVecSub(&dir, pos, (nuvec_s *)(pNuCam + 0x30));
  d2 = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
  NuFsqrt(d2);
  NuVecNorm(&dir, &dir);
  NuVecScale(&dir, &dir, g_unk009451cc);
  NuVecSub(&p, pos, &dir);
  if (type == g_unk009ce749) {
    if (g_unk00ab3708 < 1.0f) {
      AddVariableShotDebrisEffectTimed1(world->inner->effects->snow[0], &p,
                                        (i32)((1.0f - g_unk00ab3708) * 67.0),
                                        FRAMETIME, 0, 0, 0);
    }
    if (g_unk00ab3708 > 0.0f) {
      if (flag == 0) {
        AddVariableShotDebrisEffectTimed1(world->inner->effects->snow[5], &p,
                                          (i32)(FRAMETIME * 60.0), FRAMETIME, 0,
                                          0, 0);
      } else {
        AddVariableShotDebrisEffectTimed3(world->inner->effects->snow[10], &p,
                                          0, (i32)(FRAMETIME * 120.0),
                                          FRAMETIME, GameCam + 0xb8, 0);
      }
    }
    if (world->inner->effects->snow[0] == -1 &&
        world->inner->effects->snow[5] == -1 &&
        world->inner->effects->snow[10] == -1) {
      p.x = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->x;
      p.y = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->y;
      p.z = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->z;
      AddGameMessage("!!snow!!!", &p, 1.0f, 0, 0.0f, 200, 200, 200, 0x87, 0.0f);
    }
  } else if (type == g_unk009ce74a) {
    if (g_unk00ab370c < 1.0f) {
      AddVariableShotDebrisEffectTimed1(world->inner->effects->leaf[0], &p,
                                        (i32)((1.0f - g_unk00ab370c) * 14.0),
                                        FRAMETIME, 0, 0, 0);
    }
    if (g_unk00ab370c > 0.0f) {
      if (flag == 0) {
        AddVariableShotDebrisEffectTimed1(world->inner->effects->leaf[5], &p,
                                          (i32)(FRAMETIME * 9.0), FRAMETIME, 0,
                                          0, 0);
      } else {
        AddVariableShotDebrisEffectTimed3(world->inner->effects->leaf[10], &p,
                                          0, (i32)(FRAMETIME * 120.0),
                                          FRAMETIME, GameCam + 0xb8, 0);
      }
    }
    if (world->inner->effects->leaf[0] == -1 &&
        world->inner->effects->leaf[5] == -1 &&
        world->inner->effects->leaf[10] == -1) {
      p.x = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->x;
      p.y = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->y;
      p.z = (NuFloatRand(GAMERAND) - 0.5) * 0.15 + pos->z;
      AddGameMessage("!!leaf!!!", &p, 1.0f, 0, 0.0f, 0, 200, 0, 0x87, 0.0f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005004f0
GameObject_s *Transform_TargettedByObj(void *target) {
  TfObject *object = (TfObject *)Obj;
  i32 count = HIGHGAMEOBJECT;
  i32 index;
  for (index = 0; index < count; ++index, ++object) {
    if ((object->flags_1fc & 1) && (object->flags_1fc & 0x1000) &&
        object->dead == 0 &&
        (object->character_data->game_character->flags_13c & 0x1000000) != 0 &&
        object->glow_alpha > 0.0f && object->glow_object == target) {
      return (GameObject_s *)object;
    }
  }
  return NULL;
}
