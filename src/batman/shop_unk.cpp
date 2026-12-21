// batman/shop_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

extern "C" void FUN_00691d10(i32 a, void *s);

// STUB: LEGOBATMAN 0x004e5600
static void FUN_004e5600(i32 x, i32 y, i32 a, i32 b) {
  i32 s[3];
  s[0] = x;
  s[1] = y;
  s[2] = b;
  FUN_00691d10(a, s);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004e5760
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x004e5860
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004e5520
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004e55e0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004e5630
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x004e5660
static void NuMtxRotateXInline(f32 *m, i32 a);

#if 0
#include "../nu2api/nu3d/nuspecial.h"

struct shopitem_s {
    char name[0x40];
    char special_name[0x20];
    i16 item_id;
    u8 type;
    u8 unlocked;
    i32 price;
    nuhspecial_s special;
};

struct GAMESAVE_s Game;

void PlaySfx(char *name, nuvec_s *pos);

static f32 pickedbing;

NUVEC SubShelfPos[7] = {};

#endif
extern i32 g_unk009ccc10;
// FUNCTION: LEGOBATMAN 0x004e5960
bool FUN_004e5960() { return g_unk009ccc10 != 0; }
void PlaySfx(char *name, nuvec_s *pos);
void GameCam_HitJudder(void);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flag);

struct ShopArg {
  char pad0[0x53b0];
  char *p;
};
struct ShopSub {
  char pad0[0x1334];
  i32 mode;
};
struct InteractiveDisplay;
InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);

struct Unk004e59a0Ent {
  i16 id;
  u8 b2;
  char pad3[5];
  u32 f8;
};

extern Unk004e59a0Ent *g_unk009ccd18;
extern i32 g_unk009ccca0;
extern i32 g_unk00ab08fc;
extern i32 COMPLETIONPOINTS;
extern i32 g_unk00ab08c8;

// FUNCTION: LEGOBATMAN 0x004e59a0
void Unk_004e59a0(Unk004e59a0Ent *e) {
  g_unk009ccd18 = e;
  g_unk009ccca0 = 0;
  if (e != 0) {
    while (e->id != -1 && g_unk009ccca0 < 0x40) {
      if (e->f8 == 0) {
        e->b2 = 0;
      }
      if (e->f8 > 0 && e->b2 != 3 && e->b2 != 4) {
        COMPLETIONPOINTS += g_unk00ab08fc;
        g_unk00ab08c8 += g_unk00ab08fc;
      }
      g_unk009ccca0++;
      e++;
    }
  }
}

extern char *g_unk009c59cc;

// FUNCTION: LEGOBATMAN 0x004e5a30
i32 FUN_004e5a30(void) {
  for (i32 i = 0; i < g_unk009ccca0; i++) {
    u8 t = g_unk009ccd18[i].b2;
    if (t != 0 && t != 4) {
      if ((((__int64)1 << (i % 32)) &
           (u64) * (u32 *)(g_unk009c59cc + 0x7b80 + (i / 32) * 4)) == 0)
        return 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004e5ae0
i32 FUN_004e5ae0(ShopArg *a) {
  ShopSub *s = (ShopSub *)a->p;
  if (s == 0) {
    return 0;
  }
  if (s->mode == 3) {
    return 0;
  }
  if (s->mode == 4) {
    return 0;
  }
  return IsDisplayOfClassInteractiveMode("ShopComputer") == 0;
}

// FUNCTION: LEGOBATMAN 0x004e5b30
void Shop_BuyCheatFx() {
  PlaySfx("Shop_BuyCheat", 0);
  GameCam_HitJudder();
  NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
}
struct ShopSrc {
  u16 a;
  char pad2[2];
  u32 b;
  char pad8[0x1c - 8];
};
struct ShopDst {
  char pad0[0x60];
  u16 a;
  char pad62[2];
  u32 b;
  char pad68[0x74 - 0x68];
};
struct ShopObj {
  char pad0[0xc7c];
  ShopDst *dst;
};
extern ShopSrc *g_unk009c58ec;
extern u16 g_unk009c58f2;

// STUB: LEGOBATMAN 0x004e5d80
void FUN_004e5d80(ShopObj *o) {
  i32 i = 0;
  for (; i < g_unk009c58f2; i++) {
    ShopSrc *s = g_unk009c58ec;
    u32 b = s[i].b;
    u16 a = s[i].a;
    o->dst[i].a = a;
    o->dst[i].b = b;
  }
}
int NuSpecialFind(void *scene, void *out, char *name, int flag);
void NuSpecialSetVisibility(void *special, int vis);

i32 NuAtan2D(f32 dx, f32 dy);
void *NuSplineFind(void *scene, char *name);

extern char *CheatSystem;
extern "C" void UnlockCheat(i32 cheat);
extern "C" i32 Cheat_SetOn(void *cheat, i32 on, i32 unused);

// STUB: LEGOBATMAN 0x004e5e80
void __fastcall Shop_Init(char *s) {
  char name[32];
  i32 i;
  i32 off;
  *(i32 *)(s + 0x628) = 0;
  i = 0;
  if (0 < *(i32 *)(CheatSystem + 4)) {
    off = 0;
    do {
      char *ent = *(char **)CheatSystem + off;
      u64 fl = *(u64 *)(*(char **)ent + 8);
      if ((fl & 0x1000000) == 0 && (fl & 0x2000000) == 0) {
        i32 n;
        NuStrCpy(*(i32 *)(s + 0x628) * 0x74 + 0x40 + *(char **)(s + 0xc74),
                 *(char **)(ent + 0x10));
        NuSpecialFind(g_unk00960894->scn140,
                      *(char **)(s + 0xc74) + *(i32 *)(s + 0x628) * 0x74 + 0x68,
                      *(char **)(s + 0xc74) + *(i32 *)(s + 0x628) * 0x74 + 0x40,
                      1);
        *(u16 *)(*(i32 *)(s + 0x628) * 0x74 + 0x60 + *(char **)(s + 0xc74)) =
            (u16)i;
        *(char *)(*(i32 *)(s + 0x628) * 0x74 + 0x62 + *(char **)(s + 0xc74)) =
            2;
        *(char *)(*(i32 *)(s + 0x628) * 0x74 + 0x63 + *(char **)(s + 0xc74)) =
            0;
        n = *(i32 *)(s + 0x628);
        if (((u64)1 << (n % 32)) &
            *(u32 *)(g_unk009c59cc + 0x7b98 + (n / 32) * 4)) {
          *(char *)(n * 0x74 + 0x63 + *(char **)(s + 0xc74)) = 1;
          UnlockCheat(i);
          if ((*(u64 *)(**(char ***)CheatSystem + 8 + off) & 0x4000000) != 0) {
            Cheat_SetOn(*(char **)(*(char **)CheatSystem + off), 1, 1);
          }
        }
        *(u32 *)(*(i32 *)(s + 0x628) * 0x74 + 0x64 + *(char **)(s + 0xc74)) =
            *(u32 *)(*(char **)CheatSystem + off + 4);
        *(u16 *)(*(char **)(s + 0xc78) + *(i32 *)(s + 0x628) * 2) =
            (u16)(10922.0 + qrand() * (1.0 / 65536.0) * 10922.0);
        *(i32 *)(s + 0x628) = *(i32 *)(s + 0x628) + 1;
      }
      off += 0x1c;
      i++;
    } while (i < *(i32 *)(CheatSystem + 4));
  }
  i = 0;
  if (0 < *(i32 *)(s + 0x628)) {
    i32 o2 = 0;
    char *sp = s + 0x2b8;
    do {
      NuStrCpy(name, o2 + 0x40 + *(char **)(s + 0xc74));
      NuStrCat(name, "b");
      NuSpecialFind(g_unk00960894->scn140, sp, name, 1);
      i++;
      o2 += 0x74;
      sp += 0xc;
    } while (i < *(i32 *)(s + 0x628));
  }
  {
    char *spl = (char *)NuSplineFind(g_unk00960894->scn140, "extras_spline");
    *(char **)(s + 0x60c) = spl;
    if (spl != 0) {
      if (*(i16 *)spl == 7) {
        f32 *pts = *(f32 **)(spl + 8);
        *(i16 *)(s + 0x624) =
            NuAtan2D(pts[0xf] - pts[0], pts[0x11] - pts[2]) - 0x4000;
      } else {
        *(char **)(s + 0x60c) = 0;
      }
    }
  }
  *(void **)(s + 0x610) = NuSplineFind(g_unk00960894->scn140, "extras_cam");
  *(void **)(s + 0x614) = NuSplineFind(g_unk00960894->scn140, "extras");
  NuSpecialFind(g_unk00960894->scn140, s + 0x618, "extras_blank", 1);
}

// STUB: LEGOBATMAN 0x004e62b0
void __fastcall FUN_004e62b0(char *s) {
  char name[32];
  i32 i;
  i32 off;
  *(i32 *)(s + 0x9ac) = 0;
  i = 0;
  if (0 < *(i32 *)(CheatSystem + 4)) {
    off = 0;
    do {
      char *ent = *(char **)CheatSystem + off;
      if ((*(u64 *)(*(char **)ent + 8) & 0x2000000) != 0) {
        i32 n;
        NuStrCpy(*(i32 *)(s + 0x9ac) * 0x74 + 0x40 + *(char **)(s + 0xc8c),
                 *(char **)(ent + 0x10));
        NuSpecialFind(g_unk00960894->scn140,
                      *(char **)(s + 0xc8c) + *(i32 *)(s + 0x9ac) * 0x74 + 0x68,
                      *(char **)(s + 0xc8c) + *(i32 *)(s + 0x9ac) * 0x74 + 0x40,
                      1);
        *(u16 *)(*(i32 *)(s + 0x9ac) * 0x74 + 0x60 + *(char **)(s + 0xc8c)) =
            (u16)i;
        *(char *)(*(i32 *)(s + 0x9ac) * 0x74 + 0x62 + *(char **)(s + 0xc8c)) =
            5;
        *(char *)(*(i32 *)(s + 0x9ac) * 0x74 + 0x63 + *(char **)(s + 0xc8c)) =
            0;
        n = *(i32 *)(s + 0x9ac);
        if (((u64)1 << (n % 32)) &
            *(u32 *)(g_unk009c59cc + 0x7ba8 + (n / 32) * 4)) {
          *(char *)(n * 0x74 + 0x63 + *(char **)(s + 0xc8c)) = 1;
          UnlockCheat(i);
          if ((*(u64 *)(**(char ***)CheatSystem + 8 + off) & 0x2000000) != 0) {
            Cheat_SetOn(*(char **)(*(char **)CheatSystem + off), 1, 1);
          }
        }
        *(u32 *)(*(i32 *)(s + 0x9ac) * 0x74 + 0x64 + *(char **)(s + 0xc8c)) =
            *(u32 *)(*(char **)CheatSystem + off + 4);
        *(i32 *)(s + 0x9ac) = *(i32 *)(s + 0x9ac) + 1;
      }
      off += 0x1c;
      i++;
    } while (i < *(i32 *)(CheatSystem + 4));
  }
  i = 0;
  if (0 < *(i32 *)(s + 0x9ac)) {
    i32 o2 = 0;
    char *sp = s + 0x64c;
    do {
      NuStrCpy(name, o2 + 0x40 + *(char **)(s + 0xc8c));
      NuStrCat(name, "b");
      NuSpecialFind(g_unk00960894->scn140, sp, name, 1);
      i++;
      o2 += 0x74;
      sp += 0xc;
    } while (i < *(i32 *)(s + 0x9ac));
  }
  {
    char *spl = (char *)NuSplineFind(g_unk00960894->scn140, "extras_spline");
    *(char **)(s + 0x9a0) = spl;
    if (spl != 0) {
      if (*(i16 *)spl == 7) {
        f32 *pts = *(f32 **)(spl + 8);
        *(i16 *)(s + 0x9a8) =
            NuAtan2D(pts[0xf] - pts[0], pts[0x11] - pts[2]) - 0x4000;
      } else {
        *(char **)(s + 0x9a0) = 0;
      }
    }
  }
  *(void **)(s + 0x9a4) = NuSplineFind(g_unk00960894->scn140, "extras_cam");
}

// STUB: LEGOBATMAN 0x004e6610
void FUN_004e6610(char *obj) {
  i32 c;
  i32 n;
  char *sp;
  void *spline;
  c = 'a';
  sp = obj + 0x104;
  n = 26;
  do {
    char name[16];
    u32 *z = (u32 *)name;
    z[0] = z[1] = z[2] = z[3] = 0;
    NuSPrintf(name, "shop_%c", c);
    if (NuSpecialFind(g_unk00960894->scn140, sp, name, 1)) {
      NuSpecialSetVisibility(sp, 0);
    }
    c++;
    sp += 12;
    n--;
  } while (n != 0);
  c = '0';
  sp = obj + 0x23c;
  n = 10;
  do {
    char name[16];
    u32 *z = (u32 *)name;
    z[0] = z[1] = z[2] = z[3] = 0;
    NuSPrintf(name, "shop_%c", c);
    if (NuSpecialFind(g_unk00960894->scn140, sp, name, 1)) {
      NuSpecialSetVisibility(sp, 0);
    }
    c++;
    sp += 12;
    n--;
  } while (n != 0);
  spline = NuSplineFind(g_unk00960894->scn140, "codes_spline");
  *(void **)(obj + 0xfc) = spline;
  if (spline != 0) {
    if (*(i16 *)spline == 6) {
      f32 *pts = *(f32 **)((char *)spline + 8);
      *(i16 *)(obj + 0x2b4) =
          NuAtan2D(pts[15] - pts[0], pts[17] - pts[2]) - 0x4000;
    } else {
      *(void **)(obj + 0xfc) = 0;
    }
  }
  *(void **)(obj + 0x100) = NuSplineFind(g_unk00960894->scn140, "codes_cam");
}

// STUB: LEGOBATMAN 0x004e6800
void FUN_004e6800(char *obj) {
  int c;
  char *sp = obj + 0x84;
  for (c = '0'; c < '0' + 10; c++) {
    char name[16];
    ((u32 *)name)[0] = 0;
    ((u32 *)name)[1] = 0;
    ((u32 *)name)[2] = 0;
    ((u32 *)name)[3] = 0;
    NuSPrintf(name, "cutscene_%c", c);
    if (NuSpecialFind(g_unk00960894->scn140, sp, name, 1)) {
      NuSpecialSetVisibility(sp, 0);
    }
    sp += 0;
    sp += 0xc;
  }
}
extern "C" void FUN_00691d20(void *m, void *s);
int NuSpecialExistsFn(void *sp);
int NuSpecialDrawAt(void *sp, void *mtx);

struct V3 {
  f32 x, y, z;
};

extern "C" i32 FUN_00640760(i32 id);
extern "C" void NuMtxSetScale(void *m, void *s);
extern "C" void NuMtxTranslate(void *m, void *v);
extern "C" i32 NuSpecialDrawAtAlpha(void *sp, void *m, f32 alpha);
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern char *CDataList;
extern char *WORLD;

// STUB: LEGOBATMAN 0x004e6a00
static void FUN_004e6a00(char *item, f32 *pos, f32 scale, f32 ypush, u16 xrot,
                         u16 yrot, u16 zrot) {
  char *s = *(char **)(WORLD + 0x53b0);
  if (s != 0) {
    pos[2] = (f32)(pos[2] + (f64)0.4f);
    if (*(i32 *)(s + 0x63c) > 0) {
      if (NuSpecialExistsFn(s + 0xc) != 0) {
        i32 id;
        i32 unavail;
        f32 alpha;
        f32 sc[3];
        f32 m[16];
        i32 icon;
        if (item == s + 0xa30) {
          item = *(char **)(s + 0xc7c) -
                 (i32)(NuFmod(g_unk00a96020,
                              (f32)(*(i32 *)(s + 0x63c) * (f64)0.2f)) /
                       (f64)-0.2f) *
                     0x74;
        }
        id = *(u16 *)(item + 0x60);
        unavail = 1;
        if (FUN_00640760(id) != 0 && item[0x63] == 1) {
          unavail = 0;
        }
        alpha = FUN_00640760(id) != 0 ? 1.0f : 0.5f;
        sc[0] = sc[1] = sc[2] = (f32)(scale * 3.0);
        NuMtxSetScale(m, sc);
        pos[0] = (f32)(pos[0] - (f64)0.02f);
        pos[2] = (f32)(pos[2] - (f64)0.4f);
        NuMtxTranslate(m, pos);
        m[13] = m[13] + ypush;
        NuSpecialDrawAtAlpha(s + 0xc, m, 1.0f);
        sc[0] = sc[1] = sc[2] = scale;
        NuMtxSetScale(m, sc);
        NuMtxRotateXInline(m, xrot);
        NuMtxRotateYInline(m, yrot);
        NuMtxRotateZInline(m, zrot);
        pos[0] = (f32)(pos[0] + (f64)0.02f);
        NuMtxTranslate(m, pos);
        m[13] = m[13] + ypush;
        icon = *(i16 *)(CDataList + id * 0x48 + 0x16);
        if (icon != -1) {
          char *q;
          if (unavail != 0) {
            icon = icon + 1;
          }
          q = *(char **)(WORLD + 0x2b04) + icon * 16;
          if (q[0xe] != 0) {
            NuSpecialDrawAtAlpha(q, m, alpha);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004e6c90
static void FUN_004e6c90(void *sp, f32 *pos, f32 scale, f32 ypush, u16 xrot,
                         u16 yrot, u16 zrot, f32 extra) {
  f32 s[3];
  i32 r[3];
  f32 m[16];
  if (pos != 0 && NuSpecialExistsFn(sp) != 0) {
    r[0] = xrot;
    r[1] = yrot;
    r[2] = zrot;
    FUN_00691d10((i32)m, r);
    s[0] = s[1] = s[2] = scale;
    if (extra != 0.0f) {
      s[0] = extra + scale;
    }
    FUN_00691d20(m, s);
    *(V3 *)(m + 12) = *(V3 *)pos;
    m[13] = m[13] + ypush;
    NuSpecialDrawAt(sp, m);
  }
}
#if 0

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legogame/shop.cpp
// STUB: LEGOBATMAN 0x004e6d80
void Shop_DrawItem(shopitem_s *item, NUVEC *position, f32 scale_value, f32 alpha, i32 opaque, f32 ypush, u16 xrot, u16 yrot,
                          u16 zrot) {
    NUVEC scale;
    NUMTX matrix;
    if (item == NULL || position == NULL) {
        return;
    }
    if (NuSpecialExistsFn(&item->special) == 0) {
        return;
    }
    ShopMtxSetRotateXYZ(&matrix, xrot, yrot, zrot);
    scale.x = scale.y = scale.z = scale_value;
    NuMtxScaleVU0(&matrix, &scale);
    matrix.translation = *position;
    matrix.m31 += ypush;
    if (opaque != 0) {
        NuSpecialDrawAt(&item->special, &matrix);
    } else {
        NuSpecialDrawAtAlpha(&item->special, &matrix, alpha);
    }
}

// from saga legoapi/menus/screens/shop.cpp
// STUB: LEGOBATMAN 0x004e8190
// long; u64 bit set via __allshl and many shop/menu fields; not attempted
i32 BuyShopItem(shopitem_s *items, i32 index, i32 charge) {
    shopitem_s *item = &items[index];
    u32 *bits = NULL;
    if (item->type == 0)
        bits = Game.shop_hint_purchased_bits;
    else if (item->type == 1)
        bits = Game.shop_character_purchased_bits;
    else if (item->type == 2)
        bits = Game.extra_unlocked_bits;
    else if (item->type == 4)
        bits = &Game.shop_gold_brick_purchased_bits;
    else if (item->type == 5) {
        PlaySfx("MenuSelect", 0);
        return 1;
    }
    if (bits != NULL)
        bits[index / 32] |= static_cast<u32>(u64(1) << (index % 32));
    if (charge != 0)
        Game.coins -= item->price;
    pickedbing = 0.35f;
    item->unlocked = 1;
    if (charge != 0)
        PlaySfx("Shop_BuyCheat", &SubShelfPos[3]);
    return 1;
}
#endif

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_shop_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_shop_unk(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_004e5660(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

extern i32 g_unk009ccca0;
extern i32 g_unk00943cd4;

extern i32 g_unk009ccce8;

struct Unk4e83f0Obj {
  char pad0[0x60];
  u16 f60;
};
extern "C" i32 FUN_005d5150(void *p);

// FUNCTION: LEGOBATMAN 0x004e83f0
static __declspec(noinline) i32 FUN_004e83f0(Unk4e83f0Obj *o) {
  void *e = g_unk009ccd18 ? &g_unk009ccd18[o->f60] : 0;
  if (e == 0) {
    return 1;
  }
  return FUN_005d5150(e);
}

extern "C" void FUN_004e8190(char *shop, char *items, i32 idx, i32 flag);
extern "C" void FUN_005bde60(i32 pts);
extern "C" i32 FUN_006409e0(i32 id);
extern "C" i32 FUN_0061d770(i32 idx);
extern "C" void FUN_0061d8d0(i32 idx);
extern "C" i32 thunk_FUN_00499cf0(void *world);
typedef int (*Unk4ecaa0Fn)(int);
extern Unk4ecaa0Fn g_unk009ccc38;
extern Unk4ecaa0Fn g_unk009ccd00[];
extern int g_unk009ccc90;
extern void (*g_unk009ccc18[])();
extern int g_unk009ccca4;
extern void (*g_unk009ccc88)();
extern i32 g_unk009ccd14;
extern "C" i32 Collection_Got(i32 id);
extern "C" i32 CheatUnlocked(i32 id);
extern "C" void GameAudio_PlaySfx(i32 id, void *pos, i32 a, i32 b);
extern const f32 g_unk008510f4;
extern f32 g_unk009cca78, g_unk009ccc28;
extern i32 g_unk00acb820, g_unk00acb6c0, g_unk009c96e4;
extern i32 g_unk00ab08d0, g_unk00ab08f8;
extern u32 g_unk00acb6f0[3], g_unk00acb700[3], g_unk00943dd0[3];
extern char *g_unk00ab3960, *g_unk00ab3964;
extern i32 g_unk009ccc94, g_unk009ccc98, g_unk009ccc9c, g_unk009ccc3c,
    g_unk009ccc40, g_unk009ccc44, g_unk009ccc34, g_unk009ccd10, g_unk009ccc0c,
    g_unk009ccc30, g_unk009ccc24, g_unk009ccc8c;

// STUB: LEGOBATMAN 0x004e8430
i32 SelectSubItem(char *shop, char *items, i32 idx) {
  char *world = (char *)WorldInfo_CurrentlyActive();
  char *it = items + idx * 0x74;
  u16 id;
  switch (*(u8 *)(it + 0x62)) {
  case 0:
    id = *(u16 *)(it + 0x60);
    if (it[0x63] == 1 || *(u32 *)(it + 0x64) == 0) {
      return 1;
    }
    if (FUN_004e83f0((Unk4e83f0Obj *)it) == 0) {
      GameAudio_PlaySfx(0x45, 0, 0, 0);
      g_unk009ccc28 = g_unk008510f4;
      return 0;
    }
    if (*(u32 *)(it + 0x64) <= *(u32 *)(g_unk009c59cc + 0x7bd0)) {
      char t = *((char *)g_unk009ccd18 + 2 + id * 0xc);
      if (t != 0 && t != 3 && t != 4) {
        FUN_005bde60(g_unk00ab08fc);
      }
      FUN_004e8190(shop, items, idx, 1);
      return 1;
    }
    break;
  case 1:
    if (it[0x63] == 1) {
      return 0;
    }
    id = *(u16 *)(it + 0x60);
    if (id >= g_unk00acb820 || Collection_Got(id) != 0) {
      return 0;
    }
    if (FUN_00640760(id) == 0) {
      GameAudio_PlaySfx(0x45, 0, 0, 0);
      g_unk009ccc28 = g_unk008510f4;
      return 0;
    }
    if (*(u32 *)(it + 0x64) <= *(u32 *)(g_unk009c59cc + 0x7bd0)) {
      if (FUN_006409e0(id) == 0) {
        return 1;
      }
      FUN_005bde60(g_unk00ab08d0);
      FUN_004e8190(shop, items, idx, 1);
      return 1;
    }
    break;
  case 2:
  case 5:
    id = *(u16 *)(it + 0x60);
    if (it[0x63] == 1 || CheatUnlocked(id) != 0) {
      return 0;
    }
    {
      char a = *(*(char **)CheatSystem + 0xf + id * 0x1c);
      if (a != -1 && (g_unk009c59cc[a * 0xc + 0x77df] & 1) == 0) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
        g_unk009ccc28 = g_unk008510f4;
        return 0;
      }
    }
    if (*(u32 *)(it + 0x64) <= *(u32 *)(g_unk009c59cc + 0x7bd0)) {
      UnlockCheat(id);
      FUN_005bde60(g_unk00ab08f8);
      FUN_004e8190(shop, items, idx, 1);
      return 1;
    }
    break;
  case 4: {
    char *p;
    if (FUN_0061d770(idx) == 0) {
      PlaySfx("MenuNoEntry", 0);
      g_unk009ccc28 = g_unk008510f4;
      return 0;
    }
    g_unk00acb6c0 = (thunk_FUN_00499cf0(world) != 0) + 1;
    p = g_unk00ab3960 ? g_unk00ab3960 + 0x5c : (char *)g_unk00943dd0;
    g_unk00acb6f0[0] = ((u32 *)p)[0];
    g_unk00acb6f0[1] = ((u32 *)p)[1];
    g_unk00acb6f0[2] = ((u32 *)p)[2];
    p = g_unk00ab3964 ? g_unk00ab3964 + 0x5c : (char *)g_unk00943dd0;
    g_unk00acb700[0] = ((u32 *)p)[0];
    g_unk00acb700[1] = ((u32 *)p)[1];
    g_unk00acb700[2] = ((u32 *)p)[2];
    g_unk009ccc94 = (i32)g_unk009ccc18[0];
    g_unk009ccc3c = (i32)g_unk009ccd00[0];
    g_unk009ccc34 = (i32)g_unk009ccc38;
    g_unk009ccc98 = (i32)g_unk009ccc18[1];
    g_unk009ccc40 = (i32)g_unk009ccd00[1];
    g_unk009ccc9c = (i32)g_unk009ccc18[2];
    g_unk009ccc44 = (i32)g_unk009ccd00[2];
    g_unk009ccd10 = (i32)g_unk009ccc88;
    g_unk009ccc0c = g_unk009ccc10;
    g_unk009ccc30 = g_unk009ccce8;
    *(i32 *)(shop + 0x13e0) = *(i32 *)(shop + 0x1104);
    g_unk009ccc24 = g_unk009ccc90;
    *(i32 *)(shop + 0x13e4) = *(i32 *)(shop + 0x10bc);
    g_unk009ccc8c = g_unk009ccca4;
    g_unk009ccc38 = 0;
    g_unk009ccc18[0] = 0;
    g_unk009ccd00[0] = 0;
    g_unk009ccc18[1] = 0;
    g_unk009ccd00[1] = 0;
    g_unk009ccc18[2] = 0;
    g_unk009ccd00[2] = 0;
    g_unk009ccc90 = 0;
    g_unk009ccca4 = 0;
    g_unk009ccd14 = 0;
    FUN_004e8190(shop, items, idx, 0);
    *(i32 *)(shop + 0x13f0) = 0;
    if (world != 0 && *(char **)(world + 0x53c4) != 0) {
      char *saved = *(char **)(world + 0x53c4);
      *(i32 *)(saved + 0x7be4) = *(i32 *)(g_unk009c59cc + 0x7be4);
      if (memcmp(saved, g_unk009c59cc, 0x7e18) != 0) {
        g_unk009c96e4 = 1;
      }
      FUN_0061d8d0(idx);
    }
    return 1;
  }
  default:
    return -1;
  }
  g_unk009cca78 = g_unk008510f4;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x004e8a30
i32 GetUnk009ccce8() { return g_unk009ccce8; }

// FUNCTION: LEGOBATMAN 0x004e8a40
extern i32 g_unk009ccbd4;
i32 GetUnk009ccbd4() { return g_unk009ccbd4; }

extern i16 g_unk009cd940, g_unk009cd724, g_unk009cd948, g_unk009cd944,
    g_unk009cd830, g_unk009cd94c, g_unk009cd6c8;
extern char **TTab;

// FUNCTION: LEGOBATMAN 0x004e8a50
char *FUN_004e8a50(i32 n) {
  if (n == 0) {
    return TTab[g_unk009cd940];
  }
  if (n == 1) {
    return TTab[g_unk009cd724];
  }
  if (n == 2) {
    return TTab[g_unk009cd948];
  }
  if (n == 3) {
    return TTab[g_unk009cd944];
  }
  if (n == 4) {
    return TTab[g_unk009cd830];
  }
  if (n == 5) {
    return TTab[g_unk009cd94c];
  }
  return TTab[g_unk009cd6c8];
}

// FUNCTION: LEGOBATMAN 0x004e8b20
extern i32 g_unk009ccca8;
i32 *GetUnk009ccca8Ptr() { return &g_unk009ccca8; }

// FUNCTION: LEGOBATMAN 0x004e8b30
extern i32 g_unk009ccc48;
i32 *GetUnk009ccc48Ptr() { return &g_unk009ccc48; }

// FUNCTION: LEGOBATMAN 0x004e8b40
extern i32 g_unk00943d74;
i32 *GetUnk00943d74Ptr() { return &g_unk00943d74; }

extern void Unk004e68c0();
extern void (*g_unk009ccc88)();
extern i32 g_unk009ccd2c;
// FUNCTION: LEGOBATMAN 0x004e8b50
i32 FUN_004e8b50() {
  if (g_unk009ccc88 == Unk004e68c0)
    return g_unk009ccd2c;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x004e8d00
i32 Unk004e8d00(i32 kind, char *obj) {
  char *p = *(char **)(obj + 0x53b0);
  if (p == 0) {
    return 0;
  }
  switch (kind) {
  case 0:
    return g_unk009ccca0;
  case 1:
    return *(i32 *)(p + 0x63c);
  case 2:
    return *(i32 *)(p + 0x628);
  case 4:
    return g_unk00943cd4;
  case 5:
    return *(i32 *)(p + 0x9ac);
  }
  return 0;
}

extern i32 g_unk009ccd48;

// FUNCTION: LEGOBATMAN 0x004e8d80
i32 GetUnk009ccd48() { return g_unk009ccd48; }

extern i32 g_unk009ccd14;

typedef int (*Unk4ecaa0Fn)(int);
extern Unk4ecaa0Fn g_unk009ccc38;
extern Unk4ecaa0Fn g_unk009ccd00[];
extern int g_unk009ccc90;
extern void (*g_unk009ccc18[])();
extern int g_unk009ccca4;

extern i32 g_unk009ccd14, g_unk009ccd2c;
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);

extern i32 g_unk009ccce8, g_unk009ccd30, g_unk009ccd34, g_unk009ccd38;
extern f32 g_unk009ccbe4;
extern char g_str00859e14[];
i32 SelectSubItem(void *shop, i32 a, i32 b);

extern char *WORLD;
extern char *CheatSystem;
extern "C" i32 FUN_0061d770(i32 id);
extern "C" i32 FUN_00640760(i32 id);
extern "C" i32 Collection_Got(i32 id);

// STUB: LEGOBATMAN 0x004e8d90
i32 FUN_004e8d90(i32 kind, i32 idx) {
  char *p;
  i32 r = 0;
  if (WORLD == 0) {
    return -1;
  }
  p = *(char **)(WORLD + 0x53b0);
  if (p == 0) {
    return -1;
  }
  char *e;
  switch (kind) {
  case 0:
    e = *(char **)(p + 0xc80) + idx * 0x74;
    if (e[0x63] == 1) {
      r = 0;
    } else {
      r = *(i32 *)(e + 0x64);
    }
    if (!FUN_004e83f0((Unk4e83f0Obj *)e)) {
      r = -1;
    }
    break;
  case 1: {
    i32 o = idx * 0x74;
    e = *(char **)(p + 0xc7c);
    if (e[o + 0x63] != 1 && !Collection_Got(*(u16 *)(e + o + 0x60))) {
      r = *(i32 *)(*(char **)(p + 0xc7c) + o + 0x64);
    } else {
      r = 0;
    }
    if (!FUN_00640760(*(u16 *)(*(char **)(p + 0xc7c) + o + 0x60))) {
      r = -1;
    }
    break;
  }
  case 2:
    e = *(char **)(p + 0xc74);
    goto tail;
  case 3:
    e = *(char **)(p + 0xc88) + idx * 0x74;
    return FUN_0061d770(*(u16 *)(e + 0x60)) ? 0 : -1;
  case 4:
    e = *(char **)(p + 0xc8c);
  tail:
    e += idx * 0x74;
    if (e[0x63] == 1) {
      r = 0;
    } else {
      r = *(i32 *)(e + 0x64);
    }
    {
      u32 id = *(u16 *)(e + 0x60);
      char c = *(char *)(*(char **)CheatSystem + id * 28 + 0xf);
      if (c == (char)-1) {
        return r;
      }
      if (!(*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
        r = -1;
      }
    }
    break;
  default:
    return r;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x004eb810
void FUN_004eb810(char *s) {
  i32 a, b;
  switch (g_unk009ccce8) {
  case 1:
    a = *(i32 *)(s + 0xc7c);
    b = g_unk009ccd34;
    break;
  case 2:
    a = *(i32 *)(s + 0xc74);
    b = g_unk009ccd30;
    break;
  case 4:
    a = *(i32 *)(s + 0xc88);
    b = g_unk009ccd38;
    break;
  case 0:
    a = *(i32 *)(s + 0xc80);
    b = *(i32 *)(s + 0x1344);
    break;
  case 5:
    a = *(i32 *)(s + 0xc8c);
    b = *(i32 *)(s + 0x13d0);
    break;
  default:
    return;
  }
  if (a == 0 || b == -1)
    return;
  i32 r = SelectSubItem(s, a, b);
  if (r == -1) {
    PlaySfx("Shop_NotEnufMuny", 0);
    return;
  }
  if (r == 1)
    g_unk009ccbe4 = 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009ccbd8
extern i32 g_unk009ccbd8;
// GLOBAL: LEGOBATMAN 0x009ccbe0
extern f32 g_unk009ccbe0;
// GLOBAL: LEGOBATMAN 0x00943cd8
extern f32 g_unk00943cd8;
// GLOBAL: LEGOBATMAN 0x00943cdc
extern f32 g_unk00943cdc;
// GLOBAL: LEGOBATMAN 0x00943ce0
extern f32 g_unk00943ce0;
// GLOBAL: LEGOBATMAN 0x00943cf0
extern f32 g_unk00943cf0;
// GLOBAL: LEGOBATMAN 0x00943cf4
extern f32 g_unk00943cf4;
// GLOBAL: LEGOBATMAN 0x009ccbe8
extern f32 g_unk009ccbe8;
// GLOBAL: LEGOBATMAN 0x009ccc00
extern f32 g_unk009ccc00;
// GLOBAL: LEGOBATMAN 0x009ccc04
extern f32 g_unk009ccc04;
// GLOBAL: LEGOBATMAN 0x009ccd0c
extern f32 g_unk009ccd0c;
// GLOBAL: LEGOBATMAN 0x009ccbd0
extern f32 g_unk009ccbd0;
// GLOBAL: LEGOBATMAN 0x00960af4
extern char **g_unk00960af4;
// GLOBAL: LEGOBATMAN 0x00aca894
extern char *g_unk00aca894;
extern "C" i32 CheatUnlocked(i32 id);
i32 FUN_0061d770(i32 id);
void FUN_004e6d80(char *item, f32 *pos, f32 scale, f32 alpha, i32 opaque,
                  f32 ypush, u16 xrot, u16 yrot, u16 zrot);

// name is a pairing hint (saga-pc-guess, DrawSubItems): verify
// STUB: LEGOBATMAN 0x004eb900
void FUN_004eb900(void) {
  f32 bing = 0.0f;
  f32 bing_scale;
  f32 item_scale = 0.0f;
  f32 normal_push = 0.0f;
  f32 scale;
  f32 ypush;
  char *items = 0;
  char *positions = 0;
  i32 *ids = 0;
  u16 rotation = 0;
  i32 slot;
  char *s = *(char **)(WORLD + 0x53b0);
  if (s == 0)
    return;
  if (*(f32 *)(s + 0x13f0) > 0.0f) {
    bing = *(f32 *)(s + 0x13f0) / g_unk00943cd8;
    *(f32 *)(s + 0x13f0) = *(f32 *)(s + 0x13f0) - FRAMETIME;
  } else {
    *(f32 *)(s + 0x13f0) = 0.0f;
  }
  bing_scale =
      (f32)(1.0 - ((f64)NuSinApprox(
                       0x4000 - (i32)((f64) * (f32 *)(s + 0x13f0) * -32768.0)) +
                   1.0) *
                      0.5);
  switch (g_unk009ccce8) {
  case 0:
    items = *(char **)(s + 0xc80);
    item_scale = g_unk00943ce0;
    positions = s + 0x1338;
    ids = (i32 *)(s + 0x1124);
    normal_push = *(f32 *)(s + 0x106c);
    break;
  case 4:
    items = *(char **)(s + 0xc88);
    item_scale = g_unk00943cf0;
    positions = s + 0x13a8;
    ids = (i32 *)(s + 0x1274);
    normal_push = *(f32 *)(s + 0x106c);
    break;
  case 5:
    items = *(char **)(s + 0xc8c);
    item_scale = g_unk00943cf4;
    positions = s + 0x13c4;
    ids = (i32 *)(s + 0x12c8);
    normal_push = *(f32 *)(s + 0x106c);
    break;
  }
  for (slot = 0; slot < 7; slot++) {
    char *item;
    f32 *pos;
    if ((g_unk009ccbd8 == 1 && slot == 6) || (g_unk009ccbd8 == 2 && slot == 0))
      continue;
    rotation = 0;
    if (slot == 0) {
      scale = g_unk009ccbe0 * item_scale * g_unk009ccbe8;
      ypush = normal_push * g_unk009ccbe8;
    } else if (slot == 6) {
      scale = g_unk009ccbe0 * item_scale * g_unk009ccc00;
      ypush = normal_push * g_unk009ccc00;
    } else if (g_unk009ccbd8 == 1 && slot == 5) {
      scale = g_unk009ccbe0 * item_scale * g_unk009ccc00;
      ypush = normal_push * g_unk009ccc00;
    } else if (g_unk009ccbd8 == 2 && slot == 1) {
      scale = g_unk009ccbe0 * item_scale * g_unk009ccbe8;
      ypush = normal_push * g_unk009ccbe8;
    } else if (slot == 2) {
      scale = g_unk009ccc04 * item_scale * g_unk009ccbe0;
      ypush = *(f32 *)(s + 0x1070);
    } else if (slot == 3) {
      if (*(f32 *)(s + 0x13f0) >= 0.0f)
        rotation = (u16)(i32)((f64)(-bing) * 65536.0);
      scale = g_unk009ccd0c * item_scale * g_unk009ccbe0 +
              g_unk00943cdc * bing_scale;
      ypush = *(f32 *)(s + 0x1074);
    } else if (slot == 4) {
      scale = g_unk009ccbd0 * item_scale * g_unk009ccbe0;
      ypush = *(f32 *)(s + 0x1078);
    } else {
      scale = g_unk009ccbe0 * item_scale;
      ypush = normal_push;
    }
    item = items + ids[slot] * 0x74;
    pos = (f32 *)(positions + slot * 12);
    switch (g_unk009ccce8) {
    case 0:
      if (item[0x63] == 1) {
        if (*(f32 *)(s + 0x13f0) > 0.0f) {
          if (slot == 3)
            rotation +=
                (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
          else
            rotation =
                (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
        } else {
          rotation =
              (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
        }
      }
      if (item[0x63] != 1)
        rotation = 0;
      rotation += *(u16 *)(s + 0x13f4);
      if ((items + ids[slot] * 0x74)[0x63] == 1) {
        FUN_004e6c90(s + 0xa24, pos, scale, ypush, 0, rotation, 0, 0.0f);
      } else {
        FUN_004e6c90(s + 0x18, pos, scale, ypush, 0, rotation, 0, 0.0f);
        FUN_004e6c90(s + 0xb80, pos, scale, ypush, 0, rotation, 0, 0.0f);
      }
      break;
    case 4: {
      i32 id = *(u16 *)(item + 0x60);
      char *blank = s + 0x24;
      char *film = s + 0x30;
      if (*(char **)(s + 0x131c) != 0 && FUN_0061d770(id) != 0) {
        i32 episode;
        episode =
            *(i8 *)(g_unk00aca894 +
                    *(i16 *)(**(char ***)(s + 0x131c) + id * 0x48) * 0x150 +
                    0xaa);
        blank = s + 0x48;
        if (episode != -1 && (episode & 1))
          blank = s + 0x54;
        rotation =
            (u16)(id * 0x1555 - (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) *
                                           0.25 * -65536.0));
        film = s + 0x3c;
      }
      if (item[0x63] != 1)
        rotation = 0;
      rotation += *(u16 *)(s + 0x13f4);
      FUN_004e6c90(blank, pos, scale, ypush, 0, rotation, 0, 0.0f);
      FUN_004e6c90(film, pos, scale, ypush, 0, rotation, 0, 0.0f);
      break;
    }
    case 5:
      if (item[0x63] == 1) {
        if (*(f32 *)(s + 0x13f0) > 0.0f) {
          if (slot == 3)
            rotation +=
                (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
          else
            rotation =
                (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
        } else {
          rotation =
              (u16)(i32)((f64)NuFmod(g_unk00a96020, 4.0f) * 0.25 * 65536.0);
        }
      }
      if (item[0x63] != 1)
        rotation = 0;
      rotation += *(u16 *)(s + 0x13f4);
      FUN_004e6c90(s + 0x48, pos, scale, ypush, 0, rotation, 0, 0.0f);
      if (item[0x63] == 1) {
        FUN_004e6d80(item, pos, scale, 1.0f, 1, ypush, 0, rotation, 0);
      } else {
        i32 id = *(u16 *)(item + 0x60);
        i32 area;
        if (CheatUnlocked(id) != 0 ||
            (area = *(u8 *)(*g_unk00960af4 + id * 28 + 0xf)) == 0xff ||
            (g_unk009c59cc[(i32)(i8)area * 12 + 0x77df] & 1) != 0) {
          FUN_004e6d80(item, pos, scale, 1.0f, 1, ypush, 0, rotation, 0);
        } else if (NuSpecialExistsFn(s + (ids[slot] + 0x3a) * 12) != 0) {
          FUN_004e6c90(s + (ids[slot] + 0x3a) * 12, pos, scale, ypush, 0,
                       rotation, 0, 0.0f);
        }
      }
      break;
    }
  }
}

// STUB: LEGOBATMAN 0x004ec310
void FUN_004ec310(void) {
  char *s = *(char **)(WORLD + 0x53b0);
  if (s != 0 && *(char **)(s + 0x640) != 0) {
    V3 pos = **(V3 **)(*(char **)(s + 0x640) + 8);
    i32 n = g_unk009ccd38;
    char *spec;
    pos.z = (f32)(pos.z - (f64)4.4838f);
    pos.y = (f32)(pos.y - (f64)0.1f);
    n++;
    FUN_004e6c90(s + 0x78, &pos.x, 1.375f, 0.0f, 0, 0x8000, 0, 0.201f);
    if (n < 10) {
      if (n == 1) {
        pos.x = (f32)(pos.x + (f64)0.04f);
        spec = s + 0x84 + n * 12;
      } else {
        spec = s + 0x84 + n * 12;
      }
    } else {
      pos.x = (f32)(pos.x - (f64)0.23f);
      FUN_004e6c90(s + 0x84 + (n % 10) * 12, &pos.x, 1.375f, 0.0f, 0, 0x8000, 0,
                   0.0f);
      pos.x = (f32)(pos.x + (f64)0.5f);
      spec = s + 0x84 + (n / 10) * 12;
    }
    FUN_004e6c90(spec, &pos.x, 1.375f, 0.0f, 0, 0x8000, 0, 0.0f);
  }
}

extern "C" i32 CheatUnlocked(i32 cheat);
extern "C" void NuMtxSetRotationY(void *m, i32 a);
extern "C" void NuMtxTranslate(void *m, void *v);
extern f32 g_unk00a96020;

// STUB: LEGOBATMAN 0x004ec4d0
void FUN_004ec4d0(void) {
  char *w = (char *)WorldInfo_CurrentlyActive();
  char *p = *(char **)(WORLD + 0x53b0);
  if (p != 0 && *(short **)(p + 0x614) != 0) {
    i32 n = **(short **)(p + 0x614);
    i32 off = 0;
    i32 ang;
    i32 k;
    if (n > *(i32 *)(p + 0x628)) {
      n = *(i32 *)(p + 0x628);
    }
    ang = (u16)(i32)(NuFmod(g_unk00a96020, 5.0f) / 5.0 * 65536.0);
    for (k = 0; k < n; k++) {
      char *e = *(char **)(p + 0xc74) + off;
      void *sp[2];
      struct M {
        f32 a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, q;
      } mtx;
      u32 id = *(u16 *)(e + 0x60);
      u32 a;
      sp[0] = 0;
      sp[1] = 0;
      if (e[0x63] == 1) {
        sp[0] = e + 0x68;
        sp[1] = p + 0x618;
        a = (u16)ang;
      } else {
        if (!CheatUnlocked(id)) {
          char c = *(char *)(*(char **)CheatSystem + id * 28 + 0xf);
          if (c == (char)-1 ||
              !(*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
            off += 0x74;
            ang += 0xaaa;
            continue;
          }
        }
        sp[0] = &((WORLDINFO_s *)w)->lev_objs[0xb4].special;
        a = *(u16 *)(*(char **)(p + 0xc78) + k * 2);
      }
      NuMtxSetRotationY(&mtx, a);
      NuMtxTranslate(&mtx, (char *)(*(char **)(p + 0x614) + 8) + (i32)w);
      for (i32 j = 0; j < 2; j++) {
        if (sp[j] != 0 && NuSpecialExistsFn(sp[j]) != 0) {
          NuSpecialDrawAt(sp[j], &mtx);
        }
      }
      off += 0x74;
      ang += 0xaaa;
    }
  }
}

extern i32 g_unk009ccd14;

// STUB: LEGOBATMAN 0x004ec710
void FUN_004ec710(void) {
  char *s = *(char **)(WORLD + 0x53b0);
  if (s != 0 && *(i32 *)(s + 0x62c) != 0) {
    i32 n = *(i32 *)(s + 0x63c);
    i32 cur = (n + (g_unk009ccd34 - 3)) % n;
    i32 i = 0;
    i32 off = 0;
    do {
      V3 *pt = (V3 *)(*(char **)(*(char **)(s + 0x62c) + 8) + off);
      V3 pos = *pt;
      i32 mode;
      if (g_unk009ccd14 != 0 && *(f32 *)(s + 0x1328) > 0.0f &&
          ((mode = *(i32 *)(s + 0x1330)) == 1 || mode == 2)) {
        i32 t = (i32)(*(f32 *)(s + 0x1328) / *(f32 *)(s + 0x132c) * -32768.0);
        f32 k = (f32)(1.0 - (1.0 - ((f64)NuSinApprox(0x4000 - t) + 1.0) * 0.5));
        if (mode == 1) {
          V3 *prev;
          if (i == 0) {
            goto next;
          }
          prev = (V3 *)(*(char **)(*(char **)(s + 0x62c) + 8) + off - 12);
          pos.x = (prev->x - pt->x) * k + pt->x;
          pos.y = (prev->y - pt->y) * k + pt->y;
          pos.z = (prev->z - pt->z) * k + pt->z;
        } else {
          V3 *nxt;
          if (i == 6) {
            goto next;
          }
          nxt = (V3 *)(*(char **)(*(char **)(s + 0x62c) + 8) + off + 12);
          pos.x = (nxt->x - pt->x) * k + pt->x;
          pos.y = (nxt->y - pt->y) * k + pt->y;
          pos.z = (nxt->z - pt->z) * k + pt->z;
        }
      } else if (i == 0 || i == 6) {
        goto next;
      }
      FUN_004e6a00(*(char **)(s + 0xc7c) + cur * 0x74, &pos.x, 0.4f, 0.0f, 0,
                   *(u16 *)(s + 0x638), 0);
    next:
      cur = (cur + 1) % *(i32 *)(s + 0x63c);
      i++;
      off += 12;
    } while (off < 0x54);
  }
}

// FUNCTION: LEGOBATMAN 0x004ec9e0
void FUN_004ec9e0(ShopArg *a) {
  char *p = a->p;
  if (p) {
    f32 *f;
    i32 i;
    for (i = 0, f = (f32 *)(p + 0x110c); i < 6; i++, f++) {
      f32 t = (g_unk009ccd14 && i == g_unk009ccd2c) ? 1.0f : 0.0f;
      f32 s = (*f < t) ? 10.0f : 5.0f;
      s = FRAMETIME * s;
      *f = SeekLinearF(*f, t, s);
    }
  }
}

// STUB: LEGOBATMAN 0x004ecaa0
int FUN_004ecaa0(char *p) {
  register int x;
  if (g_unk009ccc38 != 0) {
    switch (g_unk009ccc38(x)) {
    case 0:
      return 1;
    case 1: {
      if (*(int *)(p + 0x1334) != -1)
        return 1;
      int i = g_unk009ccc90;
      Unk4ecaa0Fn f = g_unk009ccd00[i];
      g_unk009ccd00[i] = 0;
      i--;
      g_unk009ccc38 = f;
      g_unk009ccc90 = i;
      if (i < 0)
        g_unk009ccc90 = 0;
      i = g_unk009ccca4;
      void (*q)() = g_unk009ccc18[i];
      g_unk009ccc18[i] = 0;
      i--;
      g_unk009ccc88 = q;
      g_unk009ccc10 = 0;
      g_unk009ccca4 = i;
      if (i < 0)
        g_unk009ccca4 = 0;
    }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004ecb50
void Unk004ecb50() {
  if (g_unk009ccd14 != 0) {
    void (*fn)() = g_unk009ccc88;
    *(u8 *)&g_unk009ccc48 = 0;
    *(u8 *)&g_unk009ccca8 = 0;
    if (fn != 0) {
      fn();
    }
  }
}

extern char *WORLD;

extern i32 g_unk009ccd30;
extern i32 g_unk009ccd34;
extern i32 g_unk009ccd38;
extern u16 g_unk00943d78;

// STUB: LEGOBATMAN 0x004ecb80
i32 __fastcall FUN_004ecb80(char *s) {
  char *e;
  u32 id;
  bool bad;
  switch (g_unk009ccce8) {
  case 1:
    e = *(char **)(s + 0xc7c) + g_unk009ccd34 * 0x74;
    id = *(u16 *)(e + 0x60);
    if (e[0x63] == 1) {
      return false;
    }
    if (*(u32 *)(g_unk009c59cc + 0x7bd0) < *(u32 *)(e + 0x64)) {
      return false;
    }
    if (Collection_Got(id)) {
      return false;
    }
    bad = FUN_00640760(id) == 0;
    break;
  case 0:
    e = *(char **)(s + 0xc80) + *(i32 *)(s + 0x1344) * 0x74;
    if (*(u32 *)(g_unk009c59cc + 0x7bd0) < *(u32 *)(e + 0x64)) {
      return false;
    }
    if (e[0x63] == 1) {
      return false;
    }
    return FUN_004e83f0((Unk4e83f0Obj *)e) != 0;
  case 2:
    e = *(char **)(s + 0xc74) + *(i32 *)(s + 0x137c) * 0x74;
    if (*(u32 *)(g_unk009c59cc + 0x7bd0) < *(u32 *)(e + 0x64)) {
      return false;
    }
    id = *(u16 *)(e + 0x60);
    {
      char c = *(char *)(*(char **)CheatSystem + id * 28 + 0xf);
      if (c != -1 && !(*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
        return false;
      }
    }
    if (CheatUnlocked(id)) {
      return false;
    }
    bad = e[0x63] == 1;
    break;
  default:
    return false;
  case 4:
    bad = FUN_0061d770(*(i32 *)(s + 0x13b4)) == 0;
    break;
  case 5:
    e = *(char **)(s + 0xc8c) + *(i32 *)(s + 0x13d0) * 0x74;
    if (*(u32 *)(g_unk009c59cc + 0x7bd0) < *(u32 *)(e + 0x64)) {
      return false;
    }
    id = *(u16 *)(e + 0x60);
    {
      char c = *(char *)(*(char **)CheatSystem + id * 28 + 0xf);
      if (c != -1 && !(*(u8 *)(g_unk009c59cc + c * 12 + 0x77df) & 1)) {
        return false;
      }
    }
    if (CheatUnlocked(id)) {
      return false;
    }
    bad = e[0x63] == 1;
  }
  if (!bad) {
    return 1;
  }
  return 0;
}

// STUB: LEGOBATMAN 0x004ecdb0
void Unk004ecdb0() {
  g_unk009ccd2c = 0;
  g_unk009ccd30 = 0;
  g_unk009ccd34 = 0;
  g_unk009ccd38 = 0;
  g_unk00943d74 = 0x41414141;
  g_unk00943d78 = (u16)g_unk00943d74;
}

// FUNCTION: LEGOBATMAN 0x004ecea0
void Unk004ecea0(i32 index) {
  char *p = *(char **)(WORLD + 0x53b0);
  if (p != 0) {
    *(u8 *)(*(char **)(p + 0xc74) + index * 0x74 + 0x63) = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x004eced0
void Unk004eced0(i32 index) {
  char *p = *(char **)(WORLD + 0x53b0);
  if (p != 0) {
    *(u8 *)(*(char **)(p + 0xc8c) + index * 0x74 + 0x63) = 1;
  }
}

extern const f32 g_unk008510d4;
extern f32 g_unk009ccbe0;
extern f32 g_unk009ccd1c;
extern i32 g_unk009ccd20;
extern i32 g_unk009ccbd8;

extern char *g_unk009c59cc;

// FUNCTION: LEGOBATMAN 0x004ecf00
void FUN_004ecf00(i32 i) {
  u8 t = g_unk009ccd18[i].b2;
  if (t == 3 || t == 4)
    return;
  *(u32 *)(g_unk009c59cc + 0x7b80 + (i / 32) * 4) |=
      (u32)((__int64)1 << (i % 32));
  char *p = *(char **)(WORLD + 0x53b0);
  if (p)
    *(char *)(*(char **)(p + 0xc80) + i * 0x74 + 0x63) = 1;
}

extern i32 FUN_00640760(i32 id);
extern i32 Collection_Got(i32 id);

static __forceinline i32 Unk004ed1e0Help(char *p, i32 index) {
  if (p == 0) {
    return -1;
  }
  i32 r;
  char *e = *(char **)(p + 0xc7c) + index * 0x74;
  if (*(u8 *)(e + 0x63) == 1 || Collection_Got(*(u16 *)(e + 0x60)) != 0) {
    r = 0;
  } else {
    r = *(i32 *)(*(char **)(p + 0xc7c) + index * 0x74 + 0x64);
  }
  if (FUN_00640760(*(u16 *)(*(char **)(p + 0xc7c) + index * 0x74 + 0x60)) ==
      0) {
    r = -1;
  }
  return r;
}

struct ShopStickEdges {
  u8 pressed[4];
  u8 held[4];
  u8 menu_a;
  u8 menu_b;
};
extern f32 FRAMETIME;
extern i32 g_unkaca68c;
extern i32 g_unkaca690;
extern f32 g_unkaca684;
extern f32 g_unkaca688;
extern f32 g_unk0085d30c;
extern f32 g_unk008510a4;
extern i32 FUN_0040268a(void);

// STUB: LEGOBATMAN 0x004ed010
static void ShopStickEdges_Get(ShopStickEdges *out) {
  static f32 last = 0.0f;
  static f32 timer;
  *(u32 *)out->pressed = 0;
  *(u32 *)out->held = 0;
  *(u16 *)&out->menu_a = 0;
  out->menu_a = g_unkaca68c != 0;
  timer = FRAMETIME + timer;
  out->menu_b = g_unkaca690 != 0;
  f32 x = g_unkaca684;
  f32 y = g_unkaca688;
  if (timer == last || FUN_0040268a() != 0) {
    if (0.0f == x || 0.0f == y) {
      last = 0.0f;
    }
    return;
  }
  do {
    if (x > 0.0f) {
      out->pressed[0] = 1;
      out->held[0] = 1;
    } else if (x < 0.0f) {
      out->pressed[1] = 1;
      out->held[1] = 1;
    } else if (y > 0.0f) {
      out->pressed[3] = 1;
      out->held[3] = 1;
    } else if (y < 0.0f) {
      out->pressed[2] = 1;
      out->held[2] = 1;
    }
  } while (out->pressed[0] || out->pressed[1] || out->pressed[2] ||
           out->pressed[3]);
  last = g_unk008510a4;
  timer = 0.0f;
}

// STUB: LEGOBATMAN 0x004ed1e0
i32 FUN_004ed1e0(i32 index, i32 *out) {
  *out = 0;
  if (WORLD == 0 || *(char **)(WORLD + 0x53b0) == 0) {
    return -1;
  }
  char *p = *(char **)(WORLD + 0x53b0);
  if (*(i32 *)(p + 0xc7c) == 0) {
    return -1;
  }
  *out = (Unk004ed1e0Help(p, index) == 0);
  return *(u16 *)(*(char **)(p + 0xc7c) + index * 0x74 + 0x60);
}

extern f32 g_unk00943d64, g_unk00943d68, g_unk00943d6c, g_unk00943d70;
extern i32 g_unk00ad6974;

// STUB: LEGOBATMAN 0x004eebe0
void FUN_004eebe0(void) {
  char *s = *(char **)(WORLD + 0x53b0);
  if (s != 0 && *(i32 *)(s + 0xfc) != 0) {
    f32 *pf = (f32 *)(s + 0x110c);
    i32 i = 0;
    i32 off = 0;
    i32 idx[6];
    do {
      char c = ((char *)&g_unk00943d74)[i];
      f32 f;
      V3 pos;
      V3 pos2;
      f32 w;
      if (c < '[' && '@' < c) {
        idx[i] = c - 'A';
      } else if (c < ':' && '/' < c) {
        idx[i] = c - 0x16;
      } else {
        idx[i] = 0;
      }
      f = g_unk00943d64 + *pf * (g_unk00943d68 - g_unk00943d64);
      pos = *(V3 *)(*(char **)(*(char **)(s + 0xfc) + 8) + off);
      pos.y = *pf * g_unk00943d70 + pos.y;
      FUN_004e6c90(s + 0x54, &pos.x, f, 0.0f, 0, *(u16 *)(s + 0x2b4), 0, 0.0f);
      FUN_004e6c90(s + 0x104 + idx[i] * 12, &pos.x, f, 0.0f, 0,
                   *(u16 *)(s + 0x2b4), 0, 0.0f);
      if (g_unk009ccd14 != 0 && i == g_unk009ccd2c &&
          g_unk009ccc38 == (Unk4ecaa0Fn)0x4ee0a0 && *(i32 *)(s + 0x13ec) == 0) {
        f32 t;
        pos2 = pos;
        if (*(f32 *)(s + 0x132c) == 0.0f) {
          t = 1.0f;
        } else {
          t = 1.0f - *(f32 *)(s + 0x1328) / *(f32 *)(s + 0x132c);
        }
        if (0.0f <= t && (1.0f < t || 0.0f < t)) {
          w = g_unk00ad6974 != 0 ? 0.005f : 0.0f;
          pos.y = (f32)(pos.y + (f64)0.1f + w);
          FUN_004e6c90(s + 0x6c, &pos.x, g_unk00943d6c, 0.0f, 0,
                       *(u16 *)(s + 0x2b4), 0, 0.0f);
          w = g_unk00ad6974 != 0 ? 0.005f : 0.0f;
          pos.y = (f32)(pos2.y - (f64)0.12f - w);
          FUN_004e6c90(s + 0x6c, &pos.x, g_unk00943d6c, 0.0f, 0,
                       (u16)(*(u16 *)(s + 0x2b4) + 0x8000), 0x8000, 0.0f);
        }
      }
      i++;
      pf++;
      off += 12;
    } while (off < 0x48);
  }
}

// STUB: LEGOBATMAN 0x004ef7a0
i32 FUN_004ef7a0(i32 a) {
  char *p = *(char **)(WORLD + 0x53b0);
  if (p == 0) {
    return 0;
  }
  *(i32 *)(p + 0x1334) = a;
  if (a == -1) {
    return 0;
  }
  g_unk009ccce8 = a;
  g_unk009ccd20 = a;
  g_unk009ccd1c = g_unk008510d4;
  g_unk009ccbe0 = 0.0f;
  i32 i = g_unk009ccc90 + 1;
  *(f32 *)(p + 0x1328) = 0.0f;
  *(i32 *)(p + 0x13e8) = 0;
  g_unk009ccd00[i] = 0;
  g_unk009ccc90 = i;
  i = g_unk009ccca4 + 1;
  g_unk009ccc18[i] = 0;
  g_unk009ccca4 = i;
  g_unk009ccbd8 = 0;
  if (*(u8 *)(p + g_unk009ccce8 * 0x74 + 0xa1e) == 3) {
    if (*(i32 *)(p + 0xfc) == 0) {
      return 0;
    }
    *(i32 *)(p + 0x1320) = 0;
    g_unk009ccd20 = -1;
    g_unk009ccc38 = (Unk4ecaa0Fn)0x4ee0a0;
    g_unk009ccc10 = 0x4eebe0;
    g_unk009ccc88 = (void (*)())0x4e68c0;
    return 1;
  }
  g_unk009ccc38 = (Unk4ecaa0Fn)0x4ed2d0;
  g_unk009ccc10 = 0x4ec990;
  g_unk009ccc88 = (void (*)())0x4e8f50;
  return 1;
}

struct InteractiveDisplayManager {
  static void *IsDisplayOfClassRegistered(char const *name);
};
extern i32 g_unk009ccd14;
extern i32 g_unk009ccce8;
extern i32 g_unk00943ccc, g_unk00943cd0, g_unk00943cc4, g_unk00943cc8;
extern i8 *GameCam;
void FUN_00401c99(char *p, i32 a);
void FUN_004eebe0(void);
void FUN_004ec4d0(void);
void FUN_004ec710(void);
void FUN_004ec310(void);
void SetLevelLights(void *set, f32 scale);

// FUNCTION: LEGOBATMAN 0x004efba0
void FUN_004efba0(char *w) {
  char *p = *(char **)(w + 0x53b0);
  if (p == 0) {
    return;
  }
  if (InteractiveDisplayManager::IsDisplayOfClassRegistered("ShopComputer") !=
      0) {
    return;
  }
  if (g_unk009ccd14 != 0) {
    if (g_unk009ccc10 != 0) {
      ((void (*)())g_unk009ccc10)();
    }
    FUN_00401c99(p, g_unk009ccce8);
  } else if (g_unk00943ccc != -1 && GameCam[1] == g_unk00943ccc) {
    FUN_004eebe0();
  } else if (g_unk00943cd0 != -1 && GameCam[1] == g_unk00943cd0) {
    FUN_004ec4d0();
  } else if (g_unk00943cc4 != -1 && GameCam[1] == g_unk00943cc4) {
    FUN_004ec710();
  } else if (g_unk00943cc8 != -1 && GameCam[1] == g_unk00943cc8) {
    FUN_004ec310();
  }
  SetLevelLights(*(void **)(w + 0x2af4), 1.0f);
}
