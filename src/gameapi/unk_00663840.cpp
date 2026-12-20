// gameapi/unk_00663840.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00663840
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006638e0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006638f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00663840(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk663db0Entry {
  void *key;
  char pad[0x34];
};
extern Unk663db0Entry lbl_00ad2198[4];

#include <string.h>

// FUNCTION: LEGOBATMAN 0x00663910
void FUN_00663910(void) { memset(lbl_00ad2198, 0, 0xe0); }

#include "../nu2api/numath/nufloat.h"

struct Unk663ad0Msg {
  char *text;     // 0x00
  void *position; // 0x04
  u32 pad8;
  f32 scale; // 0x0c
  u32 pad10;
  u8 r, g, b; // 0x14
  u8 alpha;   // 0x17
  u32 flags;  // 0x18
  u32 pad1c[12];
  u16 w4c;
  u8 b4e;
  u8 b4f;
};
struct Unk663ad0Vec {
  f32 x, y, z;
};
struct Unk663ad0Obj {
  char pad0[0x5c];
  Unk663ad0Vec pos;
  char pad68[0xa8 - 0x68];
  f32 fa8;
  char padac[0x17c - 0xac];
  f32 f17c;
  char pad180[0x188 - 0x180];
  f32 f188;
  char pad18c[0x1dc - 0x18c];
  f32 f1dc;
  char pad1e0[0x259 - 0x1e0];
  u8 b259;
  char pad25a[0x1524 - 0x25a];
  f32 f1524;
};

// GLOBAL: LEGOBATMAN 0x00960c98
extern Unk663ad0Msg AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 GameTimeElapsed;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
int NuStrCpy(char *dst, const char *src);
void *AddGameMsg(Unk663ad0Msg *message);

// STUB: LEGOBATMAN 0x00663ad0
void FUN_00663ad0(Unk663ad0Obj *obj, f32 scale, f32 intensity) {
  Unk663ad0Vec v;
  f32 s;
  f32 m;
  u32 ang;
  u32 a;
  Unk663ad0Msg msg;
  u32 buf[32];
  v = obj->pos;
  u8 b = obj->b259;
  v.y = (obj->f188 - obj->f17c) + obj->f1524 * obj->fa8 + obj->pos.y;
  s = obj->f1dc * 0.05;
  b = b & 7;
  a = (u16)(b << 13);
  ang = (u16)(i32)(NuFmod(GameTimeElapsed, 1.5f) / 1.5 * 65536.0);
  v.x = NuSinApprox(ang + a) * s + v.x;
  ang = (u16)(i32)(NuFmod(GameTimeElapsed, 1.174f) / 1.174f * 65536.0);
  v.y = s * 0.75 * NuSinApprox(ang + a) + v.y;
  ang = (u16)(i32)(NuFmod(GameTimeElapsed, 1.259f) / 1.259f * 65536.0);
  v.z = NuSinApprox(ang + a) * s + v.z;
  NuStrCpy((char *)buf, g_unk00a95800);
  msg = AddGameMsg_Default;
  msg.scale = scale;
  msg.text = (char *)buf;
  msg.position = &v;
  m = NuFmod(g_unk00a96028, 0.5f);
  ang = (u16)(i32)((m + m) * 65536.0);
  msg.flags = 0x1083;
  msg.b4f = 4;
  msg.alpha = (u8)(i32)((NuSinApprox(ang) * 24.0 + 104.0) * intensity);
  AddGameMsg(&msg);
}

// FUNCTION: LEGOBATMAN 0x00663db0
Unk663db0Entry *FUN_00663db0(void *key) {
  i32 i;
  if (key != 0) {
    for (i = 0; i < 4; i++) {
      if (lbl_00ad2198[i].key == key) {
        return &lbl_00ad2198[i];
      }
    }
  }
  return 0;
}

struct Unk663df0Entry {
  char pad0[8];
  void *key;
  char pad[0x2c];
};

// FUNCTION: LEGOBATMAN 0x00663df0
Unk663db0Entry *FUN_00663df0(void *key) {
  i32 i;
  if (key != 0) {
    for (i = 0; i < 4; i++) {
      if (((Unk663df0Entry *)lbl_00ad2198)[i].key == key) {
        return &lbl_00ad2198[i];
      }
    }
  }
  return 0;
}

struct Unk663e30Id {
  short pad0;
  unsigned short val;
};
struct Unk663e30Node {
  Unk663e30Node *next;
  char pad4[0x20];
  Unk663e30Id *id;
};
struct Unk663e30Mid {
  char pad0[0x24];
  Unk663e30Node *list;
};
struct Unk663e30Ref {
  char pad0[0x34];
  Unk663e30Mid *mid;
};
struct Unk663e30Ent {
  Unk663e30Ref *ref;
  char pad4[4];
  int f8;
  char padc[0x18];
  char f24;
  char f25;
  char pad26[0x12];
};
struct Unk663e30Obj {
  char pad0[0x24a];
  unsigned short id;
};

// FUNCTION: LEGOBATMAN 0x00663e30
Unk663db0Entry *FUN_00663e30(Unk663e30Obj *obj, int flag) {
  int i;
  for (i = 0; i < 4; i++) {
#define E ((Unk663e30Ent *)lbl_00ad2198)[i]
    if (E.ref && E.f24 == 1 && E.f8 == 0) {
      Unk663e30Node *n = E.ref->mid->list;
      if (n) {
        unsigned short id = obj->id;
        do {
          if ((short)id != -1 && id == n->id->val) {
            if (flag == 0 || E.f25 != 0)
              return &lbl_00ad2198[i];
          }
          n = n->next;
        } while (n);
      }
    }
  }
  return 0;
}

struct Unk664920Vec {
  f32 x, y, z;
};
struct Unk664920Mtx {
  char pad0[0x30];
  f32 x, y, z;
};
struct Unk664920Ent {
  char pad0[0x10];
  f32 radius;
  void *special;
  char pad18[0x2c - 0x18];
  Unk664920Vec off;
};
struct Unk664920Obj {
  char pad0[0x80];
  Unk664920Vec pos;
  char pad8c[0x1fc - 0x8c];
  unsigned int flags;
};
extern int MiniCutCam;
Unk664920Mtx *NuSpecialGetDrawMtx(void *sp);
f32 NuVecDistSqr(Unk664920Vec *a, Unk664920Vec *b, Unk664920Vec *d);

struct Ent00663ec0 {
  void *key;
  char pad4[4];
  void *owner;
  char pad0c[0x14 - 0xc];
  void *special;
  char pad18[0x2c - 0x18];
  Unk664920Vec off;
};
struct Obj00663ec0 {
  char pad0[0x5c];
  Unk664920Vec p5c;
  char pad68[0x80 - 0x68];
  Unk664920Vec p80;
  char pad8c[0x98c - 0x8c];
  f32 f98c;
  char pad990[0x9bc - 0x990];
  void *f9bc;
  char pad9c0[0x9d9 - 0x9c0];
  u8 b9d9;
  char pad9da;
  char b9db;
  char pad9dc[0x1608 - 0x9dc];
  Unk664920Vec p1608;
};
extern char g_unk00960594;

// FUNCTION: LEGOBATMAN 0x00663ec0
Ent00663ec0 *FUN_00663ec0(Obj00663ec0 *obj, void *key) {
  i32 i = 0;
  Ent00663ec0 *e = (Ent00663ec0 *)lbl_00ad2198;
#define A ((Ent00663ec0 *)lbl_00ad2198)
  for (; (i32)e < (i32)(A + 4); e++, i++) {
    if (e->key != 0 && e->owner == 0 && key == e->key) {
      Unk664920Mtx *m;
      obj->b9db = g_unk00960594;
      obj->f9bc = A[i].key;
      obj->f98c = 0.0f;
      obj->b9d9 = 2;
      m = NuSpecialGetDrawMtx(A[i].special);
      obj->p1608.x = obj->p5c.x = obj->p80.x = A[i].off.x + m->x;
      obj->p1608.y = obj->p5c.y = obj->p80.y = A[i].off.y + m->y;
      obj->p1608.z = obj->p5c.z = obj->p80.z = A[i].off.z + m->z;
      A[i].owner = obj;
      return &A[i];
#undef A
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00664920
int FUN_00664920(void *unused, Unk663e30Obj *o) {
  Unk664920Obj *obj = (Unk664920Obj *)o;
  f32 d;
  Unk664920Ent *e = (Unk664920Ent *)FUN_00663e30(o, 1);
  if ((obj->flags & 0x80) && e && MiniCutCam == 0) {
    Unk664920Mtx *m = NuSpecialGetDrawMtx(e->special);
    Unk664920Vec v;
    Unk664920Vec dd;
    v.x = m->x + e->off.x;
    v.y = m->y + e->off.y;
    v.z = m->z + e->off.z;
    d = NuVecDistSqr(&v, &obj->pos, &dd);
    if (d < e->radius) {
      return 1;
    }
  }
  return 0;
}
