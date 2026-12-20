// nu2api/nu3d/nudisplaylist_unk.cpp: between nuanim_gen.cpp (0x0072c750) and
// job_occlusion.cpp (0x0073bbc0); NuSpecialDrawAt sits next to the display
// list renderer it calls.

#include "../nu2api_types.h"
#include "nu3d_types.h"
#include "nuspecial.h"

int NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *mtx, int a, int b,
                             int c);

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
struct vufnt_s {                              // size 0x4c
  u8 unknown_0000[6];                         // 0x00
  u16 flags;                                  // 0x06
  i32 size;                                   // 0x08
  i32 glyph_count;                            // 0x0c
  i32 unicode_count;                          // 0x10
  f32 height;                                 // 0x14
  f32 baseline;                               // 0x18
  f32 space_width;                            // 0x1c
  i32 mode;                                   // 0x20
  f32 ic_gap;                                 // 0x24
  void *legacy_font;                          // 0x28
  f32 *x_scale;                               // 0x2c
  f32 *y_scale;                               // 0x30
  VUFNTCHAR *glyphs;                          // 0x34
  VUCHARIDX *unicode_map;                     // 0x38
  void *hdr;                                  // 0x3c
  struct numtl_s *material;                   // 0x40
  u32 *color_abgr;                            // 0x44
  struct nuqfnt_render_data_s *platform_data; // 0x48
};

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct font_stream_anchor_s { // size 0x5
  u8 prefix[4];                       // 0x0
  u8 stream_anchor;                   // 0x4
} FONT_STREAM_ANCHOR;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

f32 NuQFntPrintJustifiedRSW(void *, VUFNT *, u16 *, f32, f32, f32, f32, f32,
                            f32, f32, u32, NUMTX *);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00739f90
f32 NuQFntPrintJustifiedW(VUFNT *font, u16 *text, f32 x, f32 y, f32 z, f32 sx,
                          f32 sy, f32 width, f32 line_spacing, u32 colour,
                          NUMTX *matrix) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return NuQFntPrintJustifiedRSW(
      &((FONT_STREAM_ANCHOR *)font->material)->stream_anchor, font, text, x, y,
      z, sx, sy, width, line_spacing, colour, matrix);
}

struct Unk0073a5b0 {
  char pad[0x180];
  char sub[6][0x2d0];
  Unk0073a5b0 *Init();
};
struct Unk00738fb0 {
  void Init();
};

// FUNCTION: LEGOBATMAN 0x0073a5b0
Unk0073a5b0 *Unk0073a5b0::Init() {
  char *p = sub[0];
  for (int i = 5; i >= 0; i--) {
    ((Unk00738fb0 *)p)->Init();
    p += 0x2d0;
  }
  return this;
}

struct Src007395c0;
struct Dst007396f0;
struct Src007396f0;
struct Unk707840Light;
struct Unk707840Dest;

// Light description read by the display list builder.
struct Unk73a5e0Light {
  i32 type; // 0x00: 0 point/dir, 1, 2 spot
  u8 b4;    // 0x04
  u8 b5;    // 0x05
  u8 b6;    // 0x06
  u8 pad7[9];
  nuvec_s pos; // 0x10
  u32 pad1c;
  nuvec_s dir; // 0x20
  u32 pad2c;
  f32 f30;     // 0x30
  f32 f34;     // 0x34
  f32 f38;     // 0x38
  f32 f3c;     // 0x3c
  f32 f40;     // 0x40
  i32 i44;     // 0x44
  i32 i48;     // 0x48
  i32 i4c;     // 0x4c
  i32 i50;     // 0x50
  f32 f54;     // 0x54
  f32 f58;     // 0x58
  f32 f5c;     // 0x5c
  numtx_s m60; // 0x60
  numtx_s me0; // 0xe0
  numtx_s m120;
};

struct Unk73a5e0Out {
  i32 type; // 0x00
  u8 b4;    // 0x04
  u8 b5;    // 0x05
  u8 pad6[2];
  nuvec_s pos;  // 0x08
  nuvec_s dir;  // 0x14
  nuvec_s tpos; // 0x20
  u32 pad2c;
  nuvec_s tdir; // 0x30
  u32 pad3c;
  f32 f40;     // 0x40
  f32 f44;     // 0x44
  f32 f48;     // 0x48
  f32 f4c;     // 0x4c
  f32 f50;     // 0x50
  i32 i54;     // 0x54
  numtx_s inv; // 0x58
  u8 b98;      // 0x98
  u8 pad99[3];
  i32 i9c;      // 0x9c
  i32 ia0;      // 0xa0
  i32 ia4;      // 0xa4
  f32 fa8;      // 0xa8
  f32 fac;      // 0xac
  f32 fb0;      // 0xb0
  nuvec_s v_b4; // 0xb4
  f32 fc0;      // 0xc0
  f32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
  numtx_s sm; // 0xe4
  char padx[0x23c - 0x124];
};

// GLOBAL: LEGOBATMAN 0x00adf718
extern i32 g_unk00adf718;
// GLOBAL: LEGOBATMAN 0x00adf71c
extern i32 g_unk00adf71c;
// GLOBAL: LEGOBATMAN 0x0094c0a4
extern char g_unk0094c0a4;
// GLOBAL: LEGOBATMAN 0x0094c09c
extern i32 g_shadowMethod;

void FUN_00739020(Unk73a5e0Light *light, char **cursor, i32 arg, void **arr,
                  i32 *out);
void FUN_007395c0(Src007395c0 *src, char **cursor, int arg, void **arr,
                  int *out);
void FUN_007396f0(Dst007396f0 *self, Src007396f0 *src, char **cursor, int arg);
void FUN_00707840(Unk707840Light *light, Unk707840Dest *dest, i32 face);
extern "C++" int NuCameraSphereCulled(nuvec_s *v, f32 r, numtx_s *m);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxInv(numtx_s *m, numtx_s *m0);
void NuMtxTranspose(numtx_s *m, numtx_s *m0);

// STUB: LEGOBATMAN 0x0073a5e0
void FUN_0073a5e0(Unk73a5e0Light *light, char **cursor, i32 arg, void **arr,
                  i32 *out) {
  __declspec(align(16)) nuvec_s a;
  nuvec_s b;
  Unk73a5e0Out *d;
  if (light->b4 == 0) {
    *out = 0;
    return;
  }
  i32 type = light->type;
  if (type == 0 && light->b6 == 0) {
    *out = type;
    return;
  }
  if (type == 1) {
    FUN_00739020(light, cursor, arg, arr, out);
    return;
  }
  if (type == 0 && g_unk00adf718 != 0 && g_unk00adf71c != 0) {
    FUN_007395c0((Src007395c0 *)light, cursor, arg, arr, out);
    return;
  }
  if (type == 2) {
    f32 r = light->f34 * 0.5;
    f32 ox = r * light->dir.x;
    f32 oy = light->dir.y * r;
    f32 oz = r * light->dir.z;
    a.x = light->pos.x + ox;
    a.y = light->pos.y + oy;
    a.z = light->pos.z + oz;
    b = a;
    if (NuCameraSphereCulled(&b, 0.5 * light->f34, &numtx_identity) != 0)
      return;
  }
  d = (Unk73a5e0Out *)(((u32)*cursor + 0xf) & 0xfffffff0);
  *cursor = (char *)d + 0x23c;
  d->type = light->type;
  d->b4 = light->b5;
  d->b5 = light->b6;
  d->pos = light->pos;
  d->dir = light->dir;
  NuVecMtxTransform(&d->tpos, &light->pos, &light->m60);
  NuVecMtxRotate(&d->tdir, &light->dir, &light->m60);
  d->f40 = light->f30;
  d->f44 = light->f34;
  if (light->type == 2) {
    d->f48 = light->f38;
    d->f50 = light->f40;
    d->f4c = light->f3c;
    d->i54 = light->i44;
  }
  d->i9c = light->i48;
  d->ia0 = light->i4c;
  d->ia4 = light->i50;
  d->fa8 = light->f54;
  d->fac = light->f58;
  d->b98 = 0;
  d->fb0 = light->f5c;
  if (light->type == 2)
    NuMtxInv(&d->inv, &light->me0);
  if (light->b5 != 0) {
    d->v_b4 = d->tpos;
    d->fc0 = 1.0f / (d->f44 - d->f40);
    d->fc4 = d->i9c;
    d->fc8 = d->ia0;
    d->fcc = d->ia4;
    d->fd0 = d->f40;
    d->fd4 = d->fb0;
    d->fd8 = d->fa8;
    d->fdc = d->fac;
    d->fe0 = 0.0f;
    if (light->type == 2) {
      NuMtxInv(&d->sm, &light->m60);
      NuMtxMulH(&d->sm, &d->sm, &light->me0);
      NuMtxMulH(&d->sm, &d->sm, &light->m120);
      NuMtxTranspose(&d->sm, &d->sm);
    }
  }
  if (g_unk0094c0a4 != 0 && g_shadowMethod == 2 && light->b6 != 0) {
    FUN_007396f0((Dst007396f0 *)d, (Src007396f0 *)light, cursor, arg);
    FUN_00707840((Unk707840Light *)light, (Unk707840Dest *)d, -1);
  }
  *arr = d;
  *out = 1;
}

struct Unk0073a920Item {
  char pad0[5];
  char flag5;
};
extern int g_unk00b09808[32];
struct Unk0073a920 {
  char pad0[0xc];
  int f0c;
  int f10;
  int f14;
  char pad18[0x30];
  Unk0073a920Item *f48;
  Unk0073a920Item **list;
  int count;
  void FUN_00739780(Unk0073a920Item *item);
  void FUN_0073b9c0();
  void FUN_007082f0(Unk0073a920Item *item, bool first, int a, int b);
  int Run(int a, int b);
};

// STUB: LEGOBATMAN 0x0073a920
int Unk0073a920::Run(int a, int b) {
  int i;
  int n;
  int total;
  int *g;
  for (g = &g_unk00b09808[1]; g != &g_unk00b09808[33]; g += 2) {
    g[-1] = -1;
    g[0] = -1;
  }
  Unk0073a920Item *first = f48;
  total = 0;
  if (first) {
    total = 1;
  }
  if (count != 0) {
    Unk0073a920Item **pp = list;
    int c = count;
    do {
      if ((*pp)->flag5) {
        total++;
      }
      pp++;
      c--;
    } while (c != 0);
  }
  f14 = (total % 2) ? f0c : f10;
  n = 0;
  if (first) {
    FUN_00739780(first);
    FUN_007082f0(f48, 1, a, b);
    n = 1;
  }
  for (i = 0; i != count; i++) {
    if (list[i]->flag5) {
      FUN_00739780(list[i]);
      FUN_007082f0(list[i], n == 0, a, b);
      n++;
    }
  }
  return n > 0;
}

// FUNCTION: LEGOBATMAN 0x0073aa10
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx) {
  if (sp && sp->scene && sp->display_special)
    return NuDisplayListRndrSpecial(sp, mtx, 0, 0, 0);
  return 0;
}

#include "../numath/nuvec4.h"

#include "nugscn_unk.h"

void NuDisplaySceneRndr(struct nudisplay_list_s *);

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
int NuRndrGobj(void *object, numtx_s *matrix);

// FUNCTION: LEGOBATMAN 0x0073aaa0
i32 NuSpecialDrawWith(nuhspecial_s *special, NUMTX *matrix) {
  NUMTX combined;
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special != NULL) {
    NuMtxMul(&combined, &special->display_special->instance_mtx, matrix);
    return NuDisplayListRndrSpecial(special, &combined, 0, 0, 0);
  }
  NuMtxMul(&combined, (numtx_s *)special->special, matrix);
  return NuRndrGobj(
      special->scene->objects[special->special->instance->object_index],
      &combined);
}

struct Unk73b110Entry {
  char pad0[0xb8];
  u8 flags;
  char padb9[7];
  i32 idx;
  i32 handle;
  char pad[0xd0 - 0xc8];
};

struct Unk73b110Item {
  char pad0[0x48];
  u8 *bits;
  char pad4c[0x20];
  i32 count;
  Unk73b110Entry *entries;
  char pad74[2];
  u8 flags;
  char pad77;
  void *vis;
};

struct Unk73b110Vis {
  char pad0[0x18];
  i32 f18;
  u8 *bits;
};

struct Unk73b110Local {
  i32 pad0[0x44];
  Unk73b110Item *item;
  i32 pad114[0x52];
};

extern i32 g_unk009a7270;
extern i32 g_unk029f4618;
extern i32 nuspecial_shadow_manager;
void *FUN_007380a0(void *a, void *b);
int NuDisplayListRndrSpecial(void *sp, void *mtx, int a, int b, int c);

// STUB: LEGOBATMAN 0x0073b110
void FUN_0073b110(Unk73b110Item *item, Unk73b110Vis *vis, i32 param3) {
  i32 a, b, i;
  Unk73b110Local local;
  void *p;
  Unk73b110Entry *e;
  struct {
    void *scene;
    void *special;
    void *e;
  } h;

  vis = (Unk73b110Vis *)FUN_007380a0(item->vis, &param3);
  a = (vis != 0 && g_unk009a7270 != 0 && vis->f18 != 0 && g_unk009a7214 != 0);
  b = (g_unk029f2b68 != 0 && nuspecial_shadow_manager != 0);
  if ((item->flags & 1) == 0 && g_unk029f4618 == 0) {
    p = item->vis;
    if (p == 0) {
      local.item = item;
      p = &local;
    }
    h.scene = p;
    for (i = 0; i < item->count; i++) {
      if ((item->entries[i].flags & 2) == 0) {
        continue;
      }
      e = &item->entries[i];
      h.e = e;
      if (b != 0 && (item->bits[e->idx] & 0x20) == 0) {
        continue;
      }
      if (a != 0 && (item->bits[e->idx] & 8) == 0 &&
          ((vis->bits[e->idx >> 3] >> (e->idx & 7)) & 1) == 0) {
        continue;
      }
      if (e != 0 && e->handle != -1 && e->handle != 0) {
        NuDisplayListRndrSpecial(&h, (void *)e->handle, 0, 0, 0);
      } else {
        NuDisplayListRndrSpecial(&h, (char *)e + 0x40, 0, 0, 0);
      }
    }
  }
}

struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct PCEffectTexView;
struct Unk006fe540Shaders;
struct DeferredItemList {
  char pad0[0x4c];
  void FUN_00708c80(i32 a, i32 b, i32 c);
  void FUN_00708a40(i32 a, i32 b, i32 c);
};

// GLOBAL: LEGOBATMAN 0x009d0fbc
extern PCEffectTexView *g_unk009d0fbc;
// GLOBAL: LEGOBATMAN 0x009d0fc0
extern UnkRenderTexFilter *g_unk009d0fc0;
// GLOBAL: LEGOBATMAN 0x009d0fc4
extern UnkRenderTexFilter *g_unk009d0fc4;
// GLOBAL: LEGOBATMAN 0x009d0fc8
extern UnkRenderTexFilter *g_unk009d0fc8;
// GLOBAL: LEGOBATMAN 0x009d0ff8
extern UnkRenderTexFilter *g_unk009d0ff8;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x029f3e2c
extern Unk006fe540Shaders *g_unk029f3e2c;

void NuMovieGrabClear(u32 flags, u32 color, f32 z);
void FUN_006f49e0(i32 mode);
void Nu3dSetShaders(Unk006fe540Shaders *shaders);
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
void FUN_006e84a0();
void Unk_006ea580(i32 *width, i32 *height);
i32 PCGraphicsEffectTextureWidth(UnkGraphicsRenderTexture *texture);
i32 PCGraphicsEffectTextureHeight(UnkGraphicsRenderTexture *texture);
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture,
                                            i32 first, i32 second, i32 third);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// STUB: LEGOBATMAN 0x0073b9c0
void Unk0073a920::FUN_0073b9c0() {
  PCEffectTexView *tex = g_unk009d0fbc;
  UnkRenderTexFilter *b = g_unk009d0fc4;
  i32 mode = g_unk029dcc24;
  UnkRenderTexFilter *a = g_unk009d0fc0;
  UnkRenderTexFilter *c = g_unk009d0ff8;
  if (c == 0) {
    c = g_unk009d0fc8;
  }
  NuMovieGrabClear(0x800, 0, 1.0f);
  char ok = (char)Run((i32)a, (i32)c);
  FUN_006f49e0(mode);
  if (mode == 3) {
    Nu3dSetShaders(g_unk029f3e2c);
    if (tex != 0) {
      u32 *s = PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex);
      if (g_unk00b09808[0] != (i32)s[0] || g_unk00b09808[1] != (i32)s[1]) {
        PCGraphicsSetSamplerTuple(
            0, PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex));
      }
    }
    PCGraphicsBindEffectTexture(tex, 0);
    FUN_006e84a0();
  }
  i32 w = 0;
  i32 h = 0;
  Unk_006ea580(&w, &h);
  i32 filter;
  if (PCGraphicsEffectTextureWidth((UnkGraphicsRenderTexture *)b) == w &&
      PCGraphicsEffectTextureHeight((UnkGraphicsRenderTexture *)b) == h) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields(a, 1, 1, 0);
  PCGraphicsEffectTextureSetFilterFields(b, filter, filter, 0);
  PCGraphicsEffectTextureSetFilterFields(c, 1, 1, 0);
  ((DeferredItemList *)this)->FUN_00708c80((i32)b, (i32)a, (i32)c);
  if (ok != 0) {
    ((DeferredItemList *)this)->FUN_00708a40((i32)b, (i32)a, (i32)c);
  }
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 6);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCDeviceSetRenderState(0x34, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073bb60
void NuGScnRndr(NUGSCN *scene) {
  if (scene->additional_scenes != NULL && scene->frame_reset_marker > 0) {
    NuDisplaySceneRndr(
        scene->additional_scenes[scene->frame_reset_marker - 1]->display_list);
  } else {
    NuDisplaySceneRndr(scene->display_list);
  }
  ++scene->frame_reset_marker;
}
