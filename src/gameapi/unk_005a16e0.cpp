// gameapi/unk_005a16e0.cpp: the game camera; file name unproven.

#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/numath/nuinline_scalar_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include <stddef.h>

// FUN_005a1650 stands between the header statics of nuinline_scalar_unk.h and
// those of nuinline_fn_unk.h.
extern NUVEC g_unk029f0bdc;
extern i32 g_unk029f0be8;
extern NUVEC4 g_unk029f0bec;
extern i32 g_unk029f0bfc;
extern i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity);

static void FUN_005a1650(const NUVEC *direction, const NUVEC4 *intensity) {
    if (direction != NULL) {
        g_unk029f0bdc = *direction;
        g_unk029f0be8 = 0;
    } else {
        g_unk029f0be8 = 1;
    }
    if (intensity != NULL) {
        g_unk029f0bec = *intensity;
        g_unk029f0bfc = 1;
    } else {
        g_unk029f0bfc = 0;
    }
    NuRndrSetSpecularLightPS(direction, intensity);
}

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <new>
#include "gameobject_unk.h"

#include "../batman/leveldata_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "../nu2api/nusound/nusound_api.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamepads_unk.h"
#include "playplane_unk.h"
#include "streamstate_unk.h"
#include "timer_unk.h"
#include <string.h>

struct GameObject_s;
struct nucamera_s;

struct NARROWSOCKEXCEPTION {
    const char *level_name; // 0x0
    i16 level_index;        // 0x4
    i16 sock_index;         // 0x6
    f32 start_distance;     // 0x8
    f32 end_distance;       // 0xc
};

extern GAMECAMERA_s g_unk00a95130;

GAMECAMERA_s *GameCam = &g_unk00a95130;
i32 g_unk0095e628 = -1;
i32 g_unk0095e62c = -1;
static i32 g_unk0095e630 = 10;
static i32 g_unk0095e634 = 15;
NUVEC PlayPlaneCorners[4] = {{-0.85f, 0.85f, 1.0f}, {0.85f, 0.85f, 1.0f}, {-0.85f, -0.85f, 1.0f}, {0.85f, -0.85f, 1.0f}};
f32 PP_dist = 5.0f;
f32 GameCamShakeRadius = 0.1f;
f32 GameCamShakeRetarget = 0.025f;
f32 GameCamShakeDirSeek = 10.0f;
f32 GameCamShakeOffsetSeek = 2.0f;
i32 (*g_unk00a95094)(GameObject_s *);
KEEP_SCREEN_PLANE PlayPlane[6];
nucamera_s *pNuCam = 0;
GAMECAMERA_s g_unk00a95130 = {0};
i32 LookAtBoth = 0;
i32 PlayPlanesUseRenderMtx = 0;
static NARROWSOCKEXCEPTION *NarrowSockException = 0;
i32 g_unk00a9537c = 0;

extern i32 MiniCutCam;
extern i32 VehicleArea;
extern GameObject_s *Player[8];

f32 SeekLinearF(f32 current, f32 target, f32 step);

__declspec(noinline) void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration, float speed);

void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
static f32 NuFabs(f32 f);

struct GAMECAMERA_s;
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void CamResetFloats_005a1700(GAMECAMERA_s *cam_) {
    GAMECAMERA_s *cam = cam_;
    if (cam == 0) {
        cam = GameCam;
    }
    cam->adjusted_pitch_offset = 0.0f;
    cam->adjusted_yaw_offset = 0.0f;
    cam->look_pitch = 0.0f;
    cam->look_yaw = 0.0f;
    cam->look_pitch_target = 0.0f;
    cam->look_yaw_target = 0.0f;
    cam->unknown_218[0] = 0.0f;
    cam->unknown_218[1] = 0.0f;
    cam->unknown_218[2] = 0.0f;
    cam->unknown_218[3] = 1.0f;
}

f32 SeekValF(f32 current, f32 target, f32 step);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 qrand(void);
extern u32 g_unk0095e740;
extern u32 g_unk0095e744;
extern u32 g_unk0095e748;
extern u32 g_unk0095e74c;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;
extern f32 g_unk00ab299c[2];
extern f32 g_unk00869d28;
extern f32 g_unk00851084;

void CamPadSway_005a1750(GAMECAMERA_s *cam_) {
    GAMECAMERA_s *cam = cam_;
    if (cam == 0) {
        cam = GameCam;
    }
    cam->look_pitch_target = 0.0f;
    cam->look_yaw_target = 0.0f;
    if (MiniCutCam == 0) {
        f32 n = 0.0f;
        for (i32 i = 0; i < 2; i++) {
            GameObject_s *pl = Player[i];
            if (pl != 0 && (pl->flags1fc & 0x80) && pl->p112c->bound_pad != 0) {
                f32 xv, yv;
                i32 mode = 1;
                if (g_unk00a95094 != 0) {
                    mode = g_unk00a95094(pl);
                }
                if (mode == 2) {
                    GAMEPAD_s *pad = Player[i]->p112c;
                    if (pad->input_mode == 1) {
                        u32 btn = pad->buttons_held;
                        u32 m = btn & (g_unk0095e748 | g_unk0095e74c);
                        if (m == g_unk0095e748) {
                            xv = -1.0f;
                        } else if (m == g_unk0095e74c) {
                            xv = 1.0f;
                        } else {
                            xv = 0.0f;
                        }
                        m = btn & (g_unk0095e740 | g_unk0095e744);
                        if (m == g_unk0095e740) {
                            yv = -1.0f;
                        } else if (m == g_unk0095e744) {
                            yv = 1.0f;
                        } else {
                            yv = 0.0f;
                        }
                    } else {
                        xv = (f32)(Player[i]->p112c->bound_pad->analog_left_x - 127.5);
                        xv = xv * (1.0f / 127.5f);
                        yv = (f32)(Player[i]->p112c->bound_pad->analog_left_y - 127.5);
                        yv = yv * (1.0f / 127.5f);
                    }
                    LEVELDATA_s *wx = WORLD->current_level;
                    cam->look_pitch_target = (f32)((g_unk0095e630 << 16) / 360) * yv * wx->cam_look_rot_mul_x + cam->look_pitch_target;
                    cam->look_yaw_target = (f32)((g_unk0095e634 << 16) / 360) * xv * wx->cam_look_rot_mul_y + cam->look_yaw_target;
                    n = n + 1.0;
                } else if (mode == 1) {
                    FRAME_PAD *raw = Player[i]->p112c->bound_pad;
                    xv = (f32)(raw->analog_right_x - 127.5);
                    xv = xv * (1.0f / 127.5f);
                    yv = (f32)(raw->analog_right_y - 127.5);
                    yv = yv * (1.0f / 127.5f);
                    LEVELDATA_s *wx = WORLD->current_level;
                    cam->look_pitch_target = yv * (f32)((g_unk0095e630 << 16) / 360) * wx->cam_look_rot_mul_x + cam->look_pitch_target;
                    cam->look_yaw_target = (f32)((g_unk0095e634 << 16) / 360) * xv * wx->cam_look_rot_mul_y + cam->look_yaw_target;
                    n = n + 1.0;
                }
            }
            if (n > 1.0f) {
                f32 inv = 1.0f / n;
                cam->look_pitch_target = cam->look_pitch_target * inv;
                cam->look_yaw_target = cam->look_yaw_target * inv;
            }
        }
    }
    {
        f32 c1 = cam->look_pitch_target;
        f32 c2 = cam->look_yaw_target;

        if (NuFabs(cam->look_pitch_target) < 182.0f && NuFabs(cam->look_yaw_target) < 182.0f && g_unk00ab299c[0] >= 10.0f &&
            g_unk00ab299c[1] >= 10.0f) {
            cam->unknown_218[0] = cam->unknown_218[0] + FRAMETIME;
            if (ParticlesPerSecond(0.333f, FRAMETIME) > 0) {
                f32 a = (g_unk0095e630 << 16) / 360;
                cam->unknown_218[1] = qrand() * 1.5259021893143654e-5 * a * 2.0 - a;
                f32 b = (g_unk0095e634 << 16) / 360;
                cam->unknown_218[2] = qrand() * 1.5259021893143654e-5 * b * 2.0 - b;
                if (cam->unknown_218[0] < 10.0f) {
                    f32 s = cam->unknown_218[0] / 10.0;
                    cam->unknown_218[1] = cam->unknown_218[1] * s;
                    cam->unknown_218[2] = cam->unknown_218[2] * s;
                }
            }
            c1 = cam->unknown_218[1];
            c2 = cam->unknown_218[2];
            f32 s3 = FRAMETIME * 3.0;
            cam->unknown_218[3] = SeekLinearF(cam->unknown_218[3], 0.075f, s3);
        } else {
            cam->unknown_218[0] = 0.0f;
            cam->unknown_218[1] = 0.0f;
            cam->unknown_218[2] = 0.0f;
            f32 s3 = FRAMETIME * 1.5;
            cam->unknown_218[3] = SeekLinearF(cam->unknown_218[3], 1.0f, s3);
        }
        f32 s3 = cam->unknown_218[3] * 3.0;
        cam->look_pitch = SeekLinearF(cam->look_pitch, c1, ((g_unk0095e630 << 16) / 360) * FRAMETIME * 2.0f);
        cam->look_yaw = SeekLinearF(cam->look_yaw, c2, ((g_unk0095e634 << 16) / 360) * FRAMETIME * 2.0f);
        cam->adjusted_pitch_offset = SeekValF(cam->adjusted_pitch_offset, cam->look_pitch, s3);
        cam->adjusted_yaw_offset = SeekValF(cam->adjusted_yaw_offset, cam->look_yaw, s3);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/camera.cpp
static void MakePlayPlane(KEEP_SCREEN_PLANE *plane, NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d) {
    NUVEC first_edge;
    NUVEC second_edge;
    plane->point.x = (a->x + b->x + c->x + d->x) * 0.25f;
    plane->point.y = (a->y + b->y + c->y + d->y) * 0.25f;
    plane->point.z = (a->z + b->z + c->z + d->z) * 0.25f;
    NuVecSub(&first_edge, b, a);
    NuVecSub(&second_edge, c, a);
    NuVecCross(&plane->normal, &first_edge, &second_edge);
    NuVecNorm(&plane->normal, &plane->normal);
}

struct PlayCorner {
    NUVEC near_point;
    NUVEC far_point;
};

extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;

void MakePlayPlanes(GAMECAMERA_s *camera) {
    NUVEC ray;
    PlayCorner corners[4];
    i32 i;
    for (i = 0; i < 4; i++) {
        ray.x = PlayPlaneCorners[i].x * PANEL3DMULX;
        ray.y = PlayPlaneCorners[i].y * PANEL3DMULY;
        ray.z = PlayPlaneCorners[i].z;
        NuVecMtxRotate(&ray, &ray, PlayPlanesUseRenderMtx != 0 ? &camera->render_mtx : &camera->target_mtx);
        NuVecAdd(&corners[i].near_point, &ray, &camera->position);
        NuVecNorm(&ray, &ray);
        corners[i].far_point.x = corners[i].near_point.x + PP_dist * ray.x;
        corners[i].far_point.y = (PP_dist * ray.y) + corners[i].near_point.y;
        corners[i].far_point.z = corners[i].near_point.z + PP_dist * ray.z;
    }
    // Plane order is near, left, right, top, bottom, far.
    MakePlayPlane(&PlayPlane[1], &corners->near_point, &corners->far_point, &corners[2].far_point, &corners[2].near_point);
    MakePlayPlane(&PlayPlane[2], &corners[1].far_point, &corners[1].near_point, &corners[3].near_point, &corners[3].far_point);
    MakePlayPlane(&PlayPlane[3], &corners->near_point, &corners[1].near_point, &corners[1].far_point, &corners->far_point);
    MakePlayPlane(&PlayPlane[4], &corners[2].near_point, &corners[2].far_point, &corners[3].far_point, &corners[3].near_point);
    MakePlayPlane(&PlayPlane[0], &corners->near_point, &corners[2].near_point, &corners[3].near_point, &corners[1].near_point);
    MakePlayPlane(&PlayPlane[5], &corners->far_point, &corners[1].far_point, &corners[3].far_point, &corners[2].far_point);
}

void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration, float speed) {
    if (camera == 0) {
        camera = GameCam;
    }
    camera->shake_intensity = amount;
    camera->shake_decay = duration;
    camera->shake_freq = speed;
}

void GameCam_UpdateShake(GAMECAMERA_s *camera, f32 ambient_amount) {
    nuvec_s offset;
    f32 amount;
    f32 rate;
    if (camera == 0) {
        camera = GameCam;
    }
    if (camera->shake_decay > 0.0f) {
        camera->shake_decay -= FRAMETIME;
    }
    if (camera->shake_decay > 0.0f) {
        amount = camera->shake_intensity;
    } else {
        amount = ambient_amount > 0.0f ? ambient_amount : 0.0f;
    }
    camera->shake_amplitude = SeekLinearF(camera->shake_amplitude, amount, FRAMETIME * 2.0f);
    if (NuVecDistSqr(&camera->shake_direction, &camera->shake_target, 0) < GameCamShakeRetarget * GameCamShakeRetarget) {
        camera->shake_target.x = 0.0f;
        camera->shake_target.y = qrand() * (1.0f / 65535.0f) * GameCamShakeRadius;
        camera->shake_target.z = 0.0f;
        NuVecRotateZ(&camera->shake_target, &camera->shake_target, qrand());
        camera->shake_target.x *= 4.0f / 3.0f;
    }
    rate = GameCamShakeDirSeek;
    if (camera->shake_decay > 0.0f) {
        rate = GameCamShakeDirSeek * camera->shake_freq;
    }
    SeekVec(&camera->shake_direction, &camera->shake_direction, &camera->shake_target, rate);
    rate = GameCamShakeOffsetSeek;
    if (camera->shake_decay > 0.0f) {
        rate = GameCamShakeOffsetSeek * camera->shake_freq;
    }
    SeekVec(&camera->shake_offset, &camera->shake_offset, &camera->shake_direction, rate);
    NuVecScale(&offset, &camera->shake_offset, camera->shake_amplitude);
    NuMtxPreRotateX(&camera->render_mtx, (i32)(offset.y / GameCamShakeRadius * (camera->shake_amplitude * 910.0f)));
    NuMtxPreRotateY(&camera->render_mtx, (i32)(offset.x / GameCamShakeRadius * (camera->shake_amplitude * 910.0f)));
}

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source) {
    if (camera == 0) {
        camera = GameCam;
    }
    f32 absolute_amount;
    {
        f32 f = amount;
        *(u32 *)&f &= 0x7fffffff;
        absolute_amount = f;
    }
    if (!(absolute_amount > camera->judder_time)) {
        return;
    }
    if (source != 0) {
        f32 distance = NuVecDist(&camera->position, source, 0);
        f32 maximum_distance = (f32)(u8)WORLD->current_level->reflect_range;
        if (distance < maximum_distance) {
            f32 attenuated_amount = ((maximum_distance - distance) / maximum_distance) * absolute_amount;
            if (attenuated_amount > camera->judder_time) {
                camera->judder_duration = attenuated_amount;
                camera->judder_time = attenuated_amount;
                if (amount < 0.0f) {
                    camera->judder_reverse = 1;
                } else {
                    camera->judder_reverse = 0;
                }
            }
        }
    } else {
        camera->judder_duration = absolute_amount;
        camera->judder_time = absolute_amount;
        if (amount < 0.0f) {
            camera->judder_reverse = 1;
        } else {
            camera->judder_reverse = 0;
        }
    }
    camera->judder_axis = (u8)axis;
}

void GameCam_HitJudder(void) {
    f32 amount = VehicleArea != 0 ? -0.3f : -0.2f;
    if (qrand() < 0x8000) {
        amount = -amount;
    }
    GameCam_Judder(GameCam, amount, qrand() / 0x5556, 0);
}

struct SceNumtx {
    f32 m[4][4];
};

extern "C" nucamera_s global_camera;
i32 Unk_ReturnOne_006ecaf0(SceNumtx *m);

void GameCam_HitRoll(void) {
    f32 amount = qrand() < 0x8000 ? -0.25f : 0.25f;
    GameCam_Judder(GameCam, amount, 2, 0);
}

void SetCameraEffectMatrix(void) {
    SceNumtx effect_matrix;
    nuvec_s scale;
    scale.x = 0.5f;
    scale.y = 0.5f;
    scale.z = 0.5f;
    NuMtxInvR((numtx_s *)&effect_matrix, (numtx_s *)&global_camera);
    NuMtxScale((numtx_s *)&effect_matrix, &scale);
    effect_matrix.m[3][0] = 0.5f;
    effect_matrix.m[3][1] = 0.5f;
    effect_matrix.m[3][2] = 0.0f;
    effect_matrix.m[3][3] = 1.0f;
    effect_matrix.m[2][3] = 0.0f;
    effect_matrix.m[1][3] = 0.0f;
    effect_matrix.m[0][3] = 0.0f;
    Unk_ReturnOne_006ecaf0(&effect_matrix);
}

void SetCameraMatrices(void) {
    FUN_005a1650(0, 0);
    SetCameraEffectMatrix();
}

void CentreTwoPlayerCamera(NUVEC *center, NUVEC *player_a, NUVEC *player_b, NUVEC *reference) {
    f32 distances[2];
    f32 blend;
    distances[0] = NuVecDist(reference, player_a, 0);
    distances[1] = NuVecDist(reference, player_b, 0);
    blend = distances[0] / (distances[1] + distances[0]);
    center->x = (player_b->x - player_a->x) * blend + player_a->x;
    center->y = (player_b->y - player_a->y) * blend + player_a->y;
    center->z = (player_b->z - player_a->z) * blend + player_a->z;
}

LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);

void NarrowSockExceptions_Init(NARROWSOCKEXCEPTION *exceptions) {
    i32 level_index;
    if (exceptions == 0) {
        return;
    }
    NarrowSockException = exceptions;
    for (; exceptions->level_name != 0; ++exceptions) {
        Level_FindByName((char *)exceptions->level_name, &level_index);
        exceptions->level_index = level_index;
    }
}

static i32 NarrowSockPositionAllowed(SOCKSYS_s *system, SOCKPOSITION_s *position, i32 level_index) {
    NARROWSOCKEXCEPTION *exception;
    NARROWSOCKEXCEPTION *list;
    if (system == 0 || position->sock_index == -1) {
        return 0;
    }
    if ((system->socks[position->sock_index].flags & 0x800) == 0) {
        return 0;
    }
    list = NarrowSockException;
    if (list != 0) {
        for (exception = list; exception->level_name != 0; ++exception) {
            if (exception->level_index == -1 || exception->level_index != level_index || position->sock_index != exception->sock_index) {
                continue;
            }
            if (position->distance >= exception->start_distance && position->distance <= exception->end_distance) {
                return 0;
            }
        }
    }
    return 1;
}

struct NarrowSockObj {
    u8 pad0[0x1fc];
    u8 flags_1fc; // 0x1fc
    u8 pad1fd[0x24c - 0x1fd];
    i8 player_index; // 0x24c
    u8 pad24d[0x870 - 0x24d];
    SOCKPOSITION_s sock_position; // 0x870
};

i32 FUN_005a2620(GameObject_s *obj_, SOCKSYS_s *system, i32 level_index) {
    u8 *obj = (u8 *)obj_;
    NarrowSockObj *object = (NarrowSockObj *)obj;
    NarrowSockObj *other = 0;
    if ((WORLD->current_level->flags & 0x200000) == 0 && VehicleArea == 0) {
        return 0;
    }
    if (g_unk00a9537c != 0) {
        return 0;
    }
    if (object->player_index != -1) {
        if ((object->flags_1fc & 0x80) != 0) {
            if (object == (NarrowSockObj *)Player[0]) {
                other = (NarrowSockObj *)Player[1];
            } else if (object == (NarrowSockObj *)Player[1]) {
                other = (NarrowSockObj *)Player[0];
            }
            if (other != 0 && (other->flags_1fc & 0x80) != 0 && !NarrowSockPositionAllowed(system, &other->sock_position, level_index)) {
                return 0;
            }
        }
        if (NarrowSockPositionAllowed(system, &object->sock_position, level_index)) {
            return 1;
        }
    }
    return 0;
}

struct CamResetLevel {
    u8 pad0[0xdb];
    u8 b0db;
    u8 b0dc;
};

struct CamResetWorld {
    u8 pad0[0x12c];
    CamResetLevel *level;
};
struct nugspline_s;
extern struct nugspline_s *ObstacleCamSpl;
extern void FUN_00616360(void);

void GameCam_Reset(GAMECAMERA_s *cam_) {
    GAMECAMERA_s *cam = cam_;
    if (cam == 0) {
        cam = GameCam;
    }
    cam->judder_time = 0.0f;
    cam->previous_mode = -1;
    cam->shake_amplitude = 0.0f;
    cam->mode = -1;
    cam->shake_intensity = 0.0f;
    cam->sock_position.segment = -1;
    cam->shake_decay = 0.0f;
    cam->sock_position.sock_index = -1;
    cam->shake_freq = 1.0f;
    cam->blend_duration = 0.0f;
    cam->blend_time = 0.0f;
    ObstacleCamSpl = 0;
    MiniCutCam = 0;
    cam->position_seek = (f32)((CamResetWorld *)WORLD)->level->b0db;
    cam->angle_seek = (f32)((CamResetWorld *)WORLD)->level->b0dc;
    cam->seek_override = 0;
    cam->pullback = 0.0f;
    cam->pullback_target = 0.0f;
    cam->lateral = 0.0f;
    cam->lateral_target = 0.0f;
    CamResetFloats_005a1700(cam);
    FUN_00616360();
}

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode) {
    if (camera == 0) {
        camera = GameCam;
    }
    if (!(duration > 0.0f) || camera->mode == -1) {
        return;
    }

    camera->blend_start_pitch = camera->desired_pitch;
    camera->blend_start_yaw = camera->desired_yaw;
    camera->blend_start_roll = camera->desired_roll;
    camera->blend_mode = mode == 0 ? 1 : 2;
    camera->previous_camera_mode = camera->previous_mode;
    camera->reset_blend = 1;
    camera->blend_curve = curve;
    camera->blend_time = 0.0f;
    camera->blend_duration = duration;
    camera->blend_start_position = camera->desired_position;
    camera->blend_start_target = camera->target;
    camera->blend_end_position = camera->desired_position;
    camera->blend_end_target = camera->target;
}

u16 GameCam_GetAdjustedYRot(GAMECAMERA_s *camera) {
    if (camera == 0) {
        camera = GameCam;
    }
    return (u16)(camera->input_yaw + (u16)camera->adjusted_yaw_offset);
}

void Unk_005a2910(void) {
}

void Unk_005a2920(void) {
}
