// gameapi/unk_00631020.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00631020
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00631020(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct GCData00631be0 {
  char pad0[0x13c];
  u32 flags13c;
  char pad1[0x14c - 0x140];
  u32 flags14c;
  char pad2[0x1b6 - 0x150];
  u16 sfx;
  char pad3[0x240 - 0x1b8];
};

extern GCData00631be0 *GCDataList;
i32 GameAudio_GetSfxId(i32 id);

struct Unk631040Inner {
  char pad0[0x20];
  f32 f20, f24, f28, f2c;
};
struct Unk631040Mid {
  char pad0[0x24];
  Unk631040Inner *inner;
};
struct Unk631040Obj {
  char pad0[0x54];
  Unk631040Mid *mid;
  char pad58[0x19c - 0x58];
  f32 pos[3];
  char pad1a8[0x246 - 0x1a8];
  u16 rot;
};
struct nuvec_s {
  f32 x, y, z;
};
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

// STUB: LEGOBATMAN 0x00631040
void Unk631040(Unk631040Obj *obj, f32 *m, nuvec_s *out) {
  f32 local[12];
  if (m == 0)
    m = local;
  m[0] = -obj->mid->inner->f20;
  m[1] = 0.0f;
  m[2] = obj->mid->inner->f24;
  m[3] = obj->mid->inner->f20;
  m[4] = 0.0f;
  m[5] = obj->mid->inner->f24;
  m[6] = obj->mid->inner->f28;
  m[7] = 0.0f;
  m[8] = obj->mid->inner->f2c;
  m[9] = -obj->mid->inner->f28;
  m[10] = 0.0f;
  m[11] = obj->mid->inner->f2c;
  if (out != 0) {
    i32 off = (i32)m - (i32)out;
    for (i32 i = 4; i != 0; i--) {
      NuVecRotateY(out, (nuvec_s *)(off + (i32)out), obj->rot);
      NuVecAdd(out, out, (nuvec_s *)obj->pos);
      out++;
    }
  }
}

struct nupad_s;
struct Unk631670Rec {
  char pad0[0xbc];
  f32 fbc;
  char pad0c0[0x13c - 0xc0];
  u32 f13c;
  char pad140[0x14c - 0x140];
  u32 f14c;
};
struct Unk631670Mid {
  char pad0[0x24];
  Unk631670Rec *inner;
};
struct Unk631670Tab {
  char pad0[0xc];
  i32 *slots;
};
struct Unk631670Obj {
  char pad0[0x50];
  Unk631670Tab *tab;
  Unk631670Mid *mid;
  u16 f58;
  u16 f5a;
  char pad5c[0x68 - 0x5c];
  f32 f68;
  char pad6c[0x70 - 0x6c];
  f32 f70;
  char pad74[0x80 - 0x74];
  nuvec_s pos;
  char pad8c[0x1fc - 0x8c];
  u32 flags1fc;
  char pad200[0x246 - 0x200];
  u16 f246;
  char pad248[0x24c - 0x248];
  i8 b24c;
  u8 b24d;
  char pad24e[0x254 - 0x24e];
  u8 b254;
  char pad255[0x98c - 0x255];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9a8 - 0x99c];
  Unk631670Obj *f9a8;
  char pad9ac[0x9d0 - 0x9ac];
  i16 f9d0;
  char pad9d2[0x9d9 - 0x9d2];
  u8 b9d9;
  char pad9da;
  i8 b9db;
  char pad9dc[0x112c - 0x9dc];
  nupad_s **pads;
  char pad1130[0x11e4 - 0x1130];
  f32 f11e4;
  char pad11e8[0x131c - 0x11e8];
  u8 b131c;
  char pad131d[0x140c - 0x131d];
  u32 f140c;
  char pad1410[0x1464 - 0x1410];
  f32 f1464;
  char pad1468[4];
  f32 f146c;
};

extern i32 g_unk009604ac;
extern i32 g_unk00960488;
extern i32 g_unk00960590;
extern i32 g_unk009604f8;
extern i16 g_unk00961ad0;
extern i16 g_unk009618d0;
void Player_ClearContext(Unk631670Obj *o, i32 mode);
void Player_ResetContexts(Unk631670Obj *o);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 mode);
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);
void PlayHurtSfx(Unk631670Obj *o);
void FUN_0043eab0(Unk631670Obj *o, i32 a, f32 b);
void KillPlayer(Unk631670Obj *o, i32 a, i32 b, nuvec_s *c);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
i32 NuAtan2D(f32 dx, f32 dy);
i32 qrand(void);

// STUB: LEGOBATMAN 0x00631670
i32 FUN_00631670(Unk631670Obj *a, Unk631670Obj *b) {
  Unk631670Rec *rec;
  Unk631670Mid *mid;
  u32 fl = a->flags1fc;
  if ((i8)fl < 0 && (b->flags1fc & 0x80) == 0 &&
      (g_unk009604ac == -1 || a->b9db != g_unk009604ac || a->f9a8 != b) &&
      (b->f140c & 0x80000000) == 0 &&
      (g_unk00960488 == -1 || b->b9db != g_unk00960488) &&
      (g_unk00960590 == -1 || b->b9db != g_unk00960590) &&
      (g_unk009604f8 == -1 || b->b9db != g_unk009604f8)) {
    Unk631670Mid *mid = b->mid;
    rec = mid->inner;
    if ((rec->f13c & 0x40) == 0 && (rec->fbc == 0.0f || b->b131c != 1) &&
        (fl & 4) == 0 && b->b24d != 0) {
      if (b->mid->inner->f14c & 0x10) {
        NewBuzzFrames(*a->pads, 1, 0);
        if (b->b254 != 0) {
          FUN_0043eab0(b, 1, 0.0f);
        }
        KillPlayer(b, 2, 1, 0);
      } else {
        if ((g_unk00961ad0 != -1 && b->tab->slots[g_unk00961ad0] != 0) ||
            (g_unk009618d0 != -1 && b->tab->slots[g_unk009618d0] != 0)) {
          nuvec_s d;
          u16 ang;
          i16 id;
          Player_ClearContext(b, 0);
          Player_ResetContexts(b);
          b->b9db = (i8)g_unk00960590;
          if (g_unk00961ad0 == -1 || b->tab->slots[g_unk00961ad0] == 0) {
            id = g_unk009618d0;
          } else {
            id = g_unk00961ad0;
          }
          b->f9d0 = id;
          b->f68 = b->f68 * 0.5;
          b->f70 = 0.5 * b->f70;
          b->f98c = 0.0f;
          b->f998 = (f32)qrand() * 1.5259021893143654e-05 + 1.0;
          if (b->b24c == -1) {
            b->f998 = (f32)qrand() * 1.5259021893143654e-05 + b->f998;
          }
          NuVecSub(&d, &b->pos, &a->pos);
          ang = NuAtan2D(d.x, d.z);
          if (b->f1464 * d.x + b->f146c * d.z >= 0.0) {
            b->b9d9 = 0;
          } else {
            ang += 0x8000;
            b->b9d9 = 1;
          }
          if (g_unk00961ad0 == -1 || b->f9d0 != g_unk00961ad0) {
            b->f246 = ang;
            b->f58 = ang;
            b->f5a = ang;
          }
          b->f11e4 = 0.0f;
          NewBuzzFrames(*a->pads, 1, 0);
          PlayHurtSfx(b);
          NewBuzz(*b->pads, 0.1f, 0);
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00631be0
i32 GCData_GetSfxId(i32 index) {
  if ((i16)GCDataList[index].sfx != -1) {
    return (i16)GCDataList[index].sfx;
  }
  if ((GCDataList[index].flags13c & 0x100000) &&
      !(GCDataList[index].flags14c & 0x100)) {
    return GameAudio_GetSfxId(0x6e);
  }
  return 0;
}

extern i32 g_unk009605ac;
extern i32 g_unk00960574;
struct Unk631c30Obj {
  char pad0[0x9d9];
  u8 b9d9;
  char pad9da;
  signed char b9db;
};

// FUNCTION: LEGOBATMAN 0x00631c30
i32 FUN_00631c30(Unk631c30Obj *o) {
  if (o->b9db != -1) {
    if (o->b9db == g_unk009605ac) {
      return 1;
    }
    if (o->b9db == g_unk00960574 && o->b9d9 == 2) {
      return 1;
    }
  }
  return 0;
}

struct Anim631c70 {
  u8 n;
  char pad1[0x13];
  i32 a[5];
  i32 b[16];
};
struct Obj631c70 {
  char pad0[0x58];
  u16 f58;
  u16 f5a;
  char pad5c[0x246 - 0x5c];
  u16 f246;
  char pad248[0x114c - 0x248];
  Anim631c70 *anim;
  char pad1150[0x1254 - 0x1150];
  f32 f1254;
  char pad1258[0x1304 - 0x1258];
  u16 f1304;
  u16 f1306;
  u16 f1308;
  char pad130a[6];
  u32 flags;
};
// FUNCTION: LEGOBATMAN 0x00631c70
void FUN_00631c70(Obj631c70 *obj) {
  obj->flags &= ~8u;
  obj->f58 = obj->f5a = obj->f246 = obj->f58 + 0x8000;
  if (obj->anim) {
    for (i32 i = 0; i < obj->anim->n; i++) {
      obj->anim->a[i] += 0x8000;
      i32 *q = &obj->anim->a[i];
      obj->anim->b[i] = 0x8000 - obj->anim->b[i];
    }
  }
  obj->flags &= ~0x10u;
  obj->f1254 = 1.0f;
  obj->f1306 = 0;
  obj->f1304 = 0;
  obj->f1308 = 0;
}
