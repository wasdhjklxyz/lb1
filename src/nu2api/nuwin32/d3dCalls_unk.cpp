// nu2api/nuwin32/d3dCalls_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api_types.h"
#include "../nu3d/pc/devicestatecache_unk.h"
#include "../nu3d/pc/cd3dcore_pc_unk.h"
#include "../nu3d/pc/pc_types.h"
#include "../nu3d/pc/pcframestats.h"
#include "../nucore/common.h"
#include "../nucore/nufile.h"

// Invalidate stands before the header statics. noinline: the start-up stub
// jumps here.
__declspec(noinline) void PC_DEVICE_STATE_CACHE::Invalidate() {
    vertex_declaration = (void *)-1;
    index_buffer = (void *)-1;
    vertex_buffer = (void *)-1;
    stream_stride = (u32)-1;
    stream_number = (u32)-1;
    stream_offset = (u32)-1;
    for (i32 stage = 0; stage < 5; ++stage) {
        textures[stage] = (void *)-1;
    }
    for (i32 index = 0; index < 8 * 14; ++index) {
        sampler_states[0][index] = -1;
    }
    state_key = -1;
    render_states[0] = -1;
    render_states[1] = -1;
    render_states[2] = -1;
    render_states[3] = -1;
    render_states[4] = -1;
    render_states[5] = -1;
    render_states[6] = -1;
    render_states[7] = -1;
    render_states[8] = -1;
    render_states[9] = -1;
    render_states[10] = -1;
    render_states[11] = -1;
}

#include "../numath/nuinline_unk.h"
#include <d3d9.h>
#include <stddef.h>
#include <stdio.h>
#include <windows.h>

struct CpuVendorWords {
    i32 word0;
    i32 word1;
    i32 word2;
};

// Declared here so the extern "C" functions below name the C++ objects.
u8 PCDeviceStateCacheEnabled = 1;

// Unreferenced: a 640x480 screen quad.
struct ScreenVertex_unk {
    f32 x, y, z, rhw;
    u32 colour;
    f32 u, v;
};

ScreenVertex_unk g_unk0094d328[4] = {{0.0f, 0.0f, 0.01f, 0.1f, 0xffffffff, 0.0f, 0.0f},
                                     {640.0f, 0.0f, 0.01f, 0.1f, 0xffffffff, 1.0f, 0.0f},
                                     {0.0f, 480.0f, 0.01f, 0.1f, 0xffffffff, 0.0f, 1.0f},
                                     {640.0f, 480.0f, 0.01f, 0.1f, 0xffffffff, 1.0f, 1.0f}};
CpuVendorWords CpuVendorAmd = {1752462657, 1769238117, 1145913699};
CpuVendorWords CpuVendorCyrix = {1769109827, 1936607608, 1684104564};
CpuVendorWords CpuVendorName = {1061109567, 1061109567, 1061109567};
CpuVendorWords CpuVendorNoCpuid = {1867407199, 1431323487, 1600078921};
CpuVendorWords CpuVendorIntel = {0x756e6547, 0x49656e69, 0x6c65746e};
i32 PCDeviceLastResult = 0;
PC_DEVICE_STATE_CACHE g_unk009d5978;
i32 CpuVendor = 0;
u32 CpuHas3dNow = 0;
i32 CpuHasSse = 0;
u32 CpuHasSse2 = 0;
u32 CpuExtendedLeafMax = 0;
u32 CpuExtendedFeatures = 0;
u32 CpuUnk9d5c78 = 0;
i32 CpuHasCpuid = 0;
i32 CpuBasicLeafMax = 0;
u32 CpuProcessorType = 0;
u32 CpuFamily = 0;
u32 CpuModel = 0;
u32 CpuStepping = 0;
u8 CpuBrandIndex = 0;
u32 CpuUnk9d5c98 = 0;
u32 CpuHasFpu = 0;
u32 CpuHasVme = 0;
u32 CpuHasDe = 0;
u32 CpuHasPse = 0;
u32 CpuHasTsc = 0;
u32 CpuHasMsr = 0;
u32 CpuHasPae = 0;
u32 CpuHasMce = 0;
u32 CpuHasCx8 = 0;
u32 CpuHasApic = 0;
u32 CpuHasMtrr = 0;
u32 CpuHasPge = 0;
u32 CpuHasMca = 0;
u32 CpuHasCmov = 0;
u32 CpuHasMmx = 0;
u32 CpuUnk9d5cd8 = 0;
u32 CpuUnk9d5cdc = 0;
u32 CpuUnk9d5ce0 = 0;
u32 CpuUnk9d5ce4 = 0;
i32 CpuFeaturesDetected = 0;

// Header static: this TU's copy (body in nuinline_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i32 PCDeviceSamplerInvalidation[][2];

struct Unk_0052fe40_s {
    i32 value; // 0x0
    i32 Get();
};

i32 Unk_0052fe40_s::Get() {
    return value;
}

struct Unk_0052fe50_s {
    u8 unk_00[0x178];
    i32 value; // 0x178
    i32 *Get();
};

i32 *Unk_0052fe50_s::Get() {
    return &value;
}

struct Unk_0052fe60_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

i32 Unk_0052fe60_s::Get() {
    return value;
}

extern i32 PCDeviceHardwareVertexProcessingPC;

i32 Unk_0052fe70(void) {
    return PCDeviceHardwareVertexProcessingPC;
}

void *Unk_0052fe80(void) {
    return g_d3dCoreGrab.device;
}

i32 Unk_0052fe90(void) {
    return ((i32)g_d3dCoreGrab.d3d);
}

i32 GetUnk009cf8d0() {
    return ((i32)g_d3dCoreGrab.f0);
}

void Unk_0052feb0(void) {
}

i32 FUN_0052fec0() {
    return g_d3dCoreGrab.device == 0;
}

void FUN_0052fed0() {
    g_unk009d5978.Invalidate();
    ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052af40();
}

void Unk_0052fef0(void) {
}

extern "C" void PCDeviceClear(u32 count, const RECT *rectangles, u32 flags, u32 colour, f32 depth, u32 stencil) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->Clear(count, (const D3DRECT *)rectangles, flags, colour, depth, stencil);
}

extern "C" void PCDeviceColorFill(IDirect3DSurface9 *surface, const RECT *rect, u32 colour) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->ColorFill(surface, rect, colour);
}

extern "C" void PCDeviceCreateAdditionalSwapChain(D3DPRESENT_PARAMETERS *parameters, IDirect3DSwapChain9 **swap_chain) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->CreateAdditionalSwapChain(parameters, swap_chain);
}

extern "C" void PCDeviceCreateCubeTexture(u32 edge_length, u32 levels, u32 usage, i32 format, i32 pool, void **texture, HANDLE *shared) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult =
        device->CreateCubeTexture(edge_length, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DCubeTexture9 **)texture, shared);
}

// does not compile yet: C2061: syntax error : identifier 'PC_TEXTURE_RESOURCE'
extern "C" void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format, i32 multisample, u32 quality, BOOL discard, void **surface,
                                           HANDLE *shared_handle) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->CreateDepthStencilSurface(width, height, (D3DFORMAT)format, (D3DMULTISAMPLE_TYPE)multisample, quality,
                                                           discard, (IDirect3DSurface9 **)surface, shared_handle);
}

extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format, i32 pool, void **resource, HANDLE *shared_handle) {
    extern i32 PCDeviceHardwareVertexProcessingPC;
    extern i32 PCDeviceLastResult;
    if (PCDeviceHardwareVertexProcessingPC == 0) {
        usage |= 0x10;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult =
        device->CreateIndexBuffer(size, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DIndexBuffer9 **)resource, shared_handle);
}

extern "C" void PCDeviceCreateOffscreenPlainSurface(u32 width, u32 height, i32 format, i32 pool, void **surface, HANDLE *shared) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult =
        device->CreateOffscreenPlainSurface(width, height, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DSurface9 **)surface, shared);
}

extern "C" void PCDeviceCreatePixelShader(const DWORD *function, IDirect3DPixelShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreatePixelShader(function, shader);
}

extern "C" void PCDeviceCreateQuery(D3DQUERYTYPE type, IDirect3DQuery9 **query) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateQuery(type, query);
}

extern "C" void PCDeviceCreateStateBlock(D3DSTATEBLOCKTYPE type, IDirect3DStateBlock9 **block) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateStateBlock(type, block);
}

extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels, u32 usage, i32 format, i32 pool, void **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult =
        device->CreateTexture(width, height, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool, (IDirect3DTexture9 **)texture, NULL);
}

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format, i32 pool, void **resource) {
    extern i32 PCDeviceHardwareVertexProcessingPC;
    extern i32 PCDeviceLastResult;
    if (PCDeviceHardwareVertexProcessingPC == 0) {
        usage |= 0x10;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateVertexBuffer(size, usage, vertex_format, (D3DPOOL)pool, (IDirect3DVertexBuffer9 **)resource, NULL);
}

extern "C" void PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements, IDirect3DVertexDeclaration9 **decl) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateVertexDeclaration(elements, decl);
}

extern "C" void PCDeviceCreateVertexShader(const DWORD *function, IDirect3DVertexShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateVertexShader(function, shader);
}

extern "C" void PCDeviceCreateVolumeTexture(u32 width, u32 height, u32 depth, u32 levels, u32 usage, i32 format, i32 pool, void **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateVolumeTexture(width, height, depth, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool,
                                                     (IDirect3DVolumeTexture9 **)texture, NULL);
}

void Unk_005301f0(void) {
}

extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex, u32 minimum_vertex, u32 vertex_count, u32 start_index,
                                             u32 primitive_count) {
    IDirect3DDevice9 *device;
    extern i32 PCDeviceLastResult;
    device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    ++PcFrameStats.indexed_primitive_calls;
    PCDeviceLastResult =
        device->DrawIndexedPrimitive((D3DPRIMITIVETYPE)type, base_vertex, minimum_vertex, vertex_count, start_index, primitive_count);
}

extern "C" void PCDeviceDrawIndexedPrimitiveUPPc(i32 type, u32 minimum_vertex, u32 vertex_count, u32 primitive_count, const void *indices,
                                                 i32 index_format, const void *vertices, u32 stride) {
    extern i32 PCDeviceLastResult;
    ++PcFrameStats.indexed_primitive_up_calls;
    g_unk009d5978.vertex_buffer = NULL;
    g_unk009d5978.index_buffer = NULL;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->DrawIndexedPrimitiveUP((D3DPRIMITIVETYPE)type, minimum_vertex, vertex_count, primitive_count, indices,
                                                        (D3DFORMAT)index_format, vertices, stride);
}

extern "C" void PCDeviceDrawPrimitive(D3DPRIMITIVETYPE type, u32 start, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PcFrameStats.primitive_calls++;
    PCDeviceLastResult = device->DrawPrimitive(type, start, count);
}

extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, const void *vertices, u32 stride) {
    extern i32 PCDeviceLastResult;
    ++PcFrameStats.primitive_up_calls;
    g_unk009d5978.vertex_buffer = NULL;
    g_unk009d5978.index_buffer = NULL;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->DrawPrimitiveUP((D3DPRIMITIVETYPE)type, count, vertices, stride);
}

void Unk_00530310(void) {
}

void Unk_00530320(void) {
}

void FUN_00530330() {
    ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052af90();
}

extern "C" void PCDeviceEndStateBlock(IDirect3DStateBlock9 **block) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->EndStateBlock(block);
}

extern "C" void PCDeviceEvictManagedResources() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->EvictManagedResources();
}

extern "C" i32 PCDeviceGetAvailableTextureMem() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetAvailableTextureMem();
    return 0;
}

extern "C" void PCDeviceGetClipPlane(u32 index, f32 *plane) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetClipPlane(index, plane);
}

extern "C" void PCDeviceGetClipStatus(D3DCLIPSTATUS9 *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetClipStatus(status);
}

extern "C" void PCDeviceGetCreationParameters(D3DDEVICE_CREATION_PARAMETERS *parameters) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetCreationParameters(parameters);
}

extern "C" void PCDeviceGetCurrentTexturePalette(u32 *palette) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetCurrentTexturePalette((UINT *)palette);
}

extern "C" void PCDeviceGetDepthStencilSurface(IDirect3DSurface9 **surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetDepthStencilSurface(surface);
}

extern "C" HRESULT PCDeviceCheckFormat(i32 format, i32 resource_type, u32 usage) {
    D3DCAPS9 caps;
    D3DDISPLAYMODE mode;
    ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->GetDeviceCaps(&caps);
    ((IDirect3D9 *)((i32)g_d3dCoreGrab.d3d))->GetAdapterDisplayMode(caps.AdapterOrdinal, &mode);
    return ((IDirect3D9 *)((i32)g_d3dCoreGrab.d3d))
        ->CheckDeviceFormat(caps.AdapterOrdinal, caps.DeviceType, mode.Format, usage, (D3DRESOURCETYPE)resource_type, (D3DFORMAT)format);
}

extern "C" void PCDeviceGetDisplayMode(u32 swap_chain, D3DDISPLAYMODE *mode) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetDisplayMode(swap_chain, mode);
}

extern "C" void PCDeviceGetFrontBufferData(u32 swap_chain, IDirect3DSurface9 *surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetFrontBufferData(swap_chain, surface);
}

extern "C" void PCDeviceGetFVFPc(u32 *fvf) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetFVF((DWORD *)fvf);
}

extern "C" void PCDeviceGetIndices(IDirect3DIndexBuffer9 **indices) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetIndices(indices);
}

extern "C" void PCDeviceGetLight(u32 index, D3DLIGHT9 *light) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetLight(index, light);
}

extern "C" void PCDeviceGetLightEnable(u32 index, BOOL *enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetLightEnable(index, enable);
}

extern "C" void PCDeviceGetMaterial(D3DMATERIAL9 *material) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetMaterial(material);
}

f32 FUN_00530590(void) {
    return 0.0f;
}

extern "C" i32 PCDeviceGetNumberOfSwapChains() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetNumberOfSwapChains();
    return 0;
}

extern "C" void PCDeviceGetPaletteEntries(u32 palette, PALETTEENTRY *entries) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetPaletteEntries(palette, entries);
}

extern "C" void PCDeviceGetPixelShader(IDirect3DPixelShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetPixelShader(shader);
}

extern "C" void PCDeviceGetPixelShaderConstantBPc(u32 start, BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetPixelShaderConstantB(start, data, count);
}

extern "C" void PCDeviceGetPixelShaderConstantFPc(u32 start, f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetPixelShaderConstantF(start, data, count);
}

extern "C" void PCDeviceGetPixelShaderConstantIPc(u32 start, i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetPixelShaderConstantI(start, (int *)data, count);
}

extern "C" void PCDeviceGetRasterStatus(u32 swap_chain, D3DRASTER_STATUS *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetRasterStatus(swap_chain, status);
}

extern "C" void PCDeviceGetRenderState(u32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetRenderState((D3DRENDERSTATETYPE)state, (DWORD *)value);
}

extern "C" void PCDeviceGetRenderTarget(u32 index, IDirect3DSurface9 **surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetRenderTarget(index, surface);
}

extern "C" void PCDeviceGetRenderTargetData(IDirect3DSurface9 *target, IDirect3DSurface9 *dest) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetRenderTargetData(target, dest);
}

extern "C" void PCDeviceGetSamplerState(u32 stage, i32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetSamplerState(stage, (D3DSAMPLERSTATETYPE)state, (DWORD *)value);
}

extern "C" void PCDeviceGetScissorRect(RECT *rect) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetScissorRect(rect);
}

extern "C" i32 PCDeviceGetSoftwareVertexProcessing() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetSoftwareVertexProcessing();
    return 0;
}

extern "C" void PCDeviceGetStreamSource(u32 stream, void **buffer, u32 *offset, u32 *stride) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetStreamSource(stream, (IDirect3DVertexBuffer9 **)buffer, offset, stride);
}

extern "C" void PCDeviceGetStreamSourceFreq(u32 stream, u32 *setting) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetStreamSourceFreq(stream, (UINT *)setting);
}

extern "C" void PCDeviceGetSwapChain(u32 index, IDirect3DSwapChain9 **swap_chain) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetSwapChain(index, swap_chain);
}

extern "C" void PCDeviceGetTexture(u32 stage, IDirect3DBaseTexture9 **texture) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetTexture(stage, texture);
}

extern "C" void PCDeviceGetTextureStageState(u32 stage, i32 state, u32 *value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetTextureStageState(stage, (D3DTEXTURESTAGESTATETYPE)state, (DWORD *)value);
}

extern "C" void PCDeviceGetTransform(D3DTRANSFORMSTATETYPE state, D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetTransform(state, matrix);
}

extern "C" void PCDeviceGetVertexDeclaration(IDirect3DVertexDeclaration9 **declaration) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetVertexDeclaration(declaration);
}

extern "C" void PCDeviceGetVertexShader(IDirect3DVertexShader9 **shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetVertexShader(shader);
}

extern "C" void PCDeviceGetVertexShaderConstantBPc(u32 start, BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetVertexShaderConstantB(start, data, count);
}

extern "C" void PCDeviceGetVertexShaderConstantFPc(u32 start, f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetVertexShaderConstantF(start, data, count);
}

extern "C" void PCDeviceGetVertexShaderConstantIPc(u32 start, i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->GetVertexShaderConstantI(start, (int *)data, count);
}

extern "C" void NuPs2GetViewport(PC_VIEWPORT *viewport) {
    if (viewport != NULL) {
        viewport->x = g_d3dCoreGrab.viewport.x;
        viewport->y = g_d3dCoreGrab.viewport.y;
        viewport->width = g_d3dCoreGrab.viewport.width;
        viewport->height = g_d3dCoreGrab.viewport.height;
        memcpy(&viewport->min_z, &g_d3dCoreGrab.viewport.min_z, sizeof(viewport->min_z));
        memcpy(&viewport->max_z, &g_d3dCoreGrab.viewport.max_z, sizeof(viewport->max_z));
    }
}

extern "C" void PCDeviceLightEnable(u32 index, i32 enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->LightEnable(index, enable);
}

extern "C" void PCDeviceMultiplyTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->MultiplyTransform(state, matrix);
}

extern "C" void PCDeviceProcessVertices(u32 source_start, u32 destination_index, u32 vertex_count, void *destination, void *declaration,
                                        u32 flags) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->ProcessVertices(source_start, destination_index, vertex_count, (IDirect3DVertexBuffer9 *)destination,
                                                 (IDirect3DVertexDeclaration9 *)declaration, flags);
}

extern "C" void PCDeviceSetClipPlane(u32 index, const f32 *plane) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetClipPlane(index, plane);
}

extern "C" void PCDeviceSetClipStatus(const D3DCLIPSTATUS9 *status) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetClipStatus(status);
}

extern "C" void PCDeviceSetCurrentTexturePalette(u32 palette) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetCurrentTexturePalette(palette);
}

extern "C" void PCDeviceSetCursorPositionEx(i32 x, i32 y, u32 flags) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    device->SetCursorPosition(x, y, flags);
}

extern "C" void PCDeviceSetCursorProperties(u32 x_hot_spot, u32 y_hot_spot, IDirect3DSurface9 *bitmap) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetCursorProperties(x_hot_spot, y_hot_spot, bitmap);
}

extern "C" void PCDeviceSetDepthStencilSurface(IDirect3DSurface9 *surface) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetDepthStencilSurface(surface);
}

extern "C" void PCDeviceSetDialogBoxMode(i32 enable) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetDialogBoxMode(enable);
}

extern "C" void PCDeviceSetFVFPc(DWORD fvf) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    g_unk009d5978.vertex_declaration = NULL;
    PCDeviceLastResult = device->SetFVF(fvf);
}

extern "C" void PCDeviceSetIndices(IDirect3DIndexBuffer9 *indices) {
    if (PCDeviceStateCacheEnabled) {
        if (g_unk009d5978.index_buffer == indices) {
            return;
        }
        g_unk009d5978.index_buffer = indices;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetIndices(indices);
}

extern "C" void PCDeviceSetLight(u32 index, const D3DLIGHT9 *light) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetLight(index, light);
}

extern "C" void PCDeviceSetMaterial(const D3DMATERIAL9 *material) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetMaterial(material);
}

extern "C" void PCDeviceSetNPatchMode(f32 segments) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetNPatchMode(segments);
}

extern "C" void PCDeviceSetPaletteEntries(u32 palette, const PALETTEENTRY *entries) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetPaletteEntries(palette, entries);
}

extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetPixelShader(shader);
}

extern "C" void PCDeviceSetPixelShaderConstantBPc(u32 start, const BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetPixelShaderConstantB(start, data, count);
}

extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetPixelShaderConstantF(reg, data, count);
}

extern "C" void PCDeviceSetPixelShaderConstantIPc(u32 start, const i32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetPixelShaderConstantI(start, (const int *)data, count);
}

// does not compile yet: C2065: 'PCDeviceStateCacheEnabled' : undeclared
// identifier
extern "C" void PCDeviceSetRenderState(i32 state, u32 value) {
    extern u8 PCDeviceStateCacheEnabled;
    extern i32 PCDeviceLastResult;
    i16 cache_index;

    if (PCDeviceStateCacheEnabled != 0) {
        switch (state) {
            case D3DRS_COLORWRITEENABLE:
                cache_index = 0;
                break;
            case D3DRS_COLORWRITEENABLE1:
                cache_index = 1;
                break;
            case D3DRS_COLORWRITEENABLE2:
                cache_index = 2;
                break;
            case D3DRS_COLORWRITEENABLE3:
                cache_index = 3;
                break;
            case D3DRS_ZENABLE:
                cache_index = 4;
                break;
            case D3DRS_ZWRITEENABLE:
                cache_index = 5;
                break;
            case D3DRS_ZFUNC:
                cache_index = 6;
                break;
            case D3DRS_CULLMODE:
                cache_index = 7;
                break;
            case D3DRS_ALPHATESTENABLE:
                cache_index = 8;
                break;
            case D3DRS_ALPHABLENDENABLE:
                cache_index = 9;
                break;
            case D3DRS_SRCBLEND:
                cache_index = 10;
                break;
            case D3DRS_DESTBLEND:
                cache_index = 11;
                break;
            default:
                goto submit;
        }
        if ((u32)g_unk009d5978.render_states[cache_index] == value) {
            return;
        }
        g_unk009d5978.render_states[cache_index] = (i32)value;
    }

submit:
    g_unk009d5978.state_key = -1;
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->SetRenderState((D3DRENDERSTATETYPE)state, value);
}

// does not compile yet: C2065: 'PCDeviceSamplerInvalidation' : undeclared
// identifier
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value) {
    extern i32 PCDeviceSamplerInvalidation[][2];
    extern u8 PCDeviceStateCacheEnabled;
    extern i32 PCDeviceLastResult;
    PCDeviceSamplerInvalidation[stage][0] = -1;
    PCDeviceSamplerInvalidation[stage][1] = -1;
    if (PCDeviceStateCacheEnabled != 0 && stage < 8 && state < 14 && state != 4) {
        if ((u32)g_unk009d5978.sampler_states[stage][state] == value) {
            return;
        }
        g_unk009d5978.sampler_states[stage][state] = (i32)value;
    }
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->SetSamplerState(stage, (D3DSAMPLERSTATETYPE)state, value);
}

extern "C" void PCDeviceSetScissorRect(const RECT *rect) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetScissorRect(rect);
}

extern "C" void PCDeviceSetSoftwareVertexProcessing(BOOL software) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetSoftwareVertexProcessing(software);
}

// does not compile yet: C2061: syntax error : identifier 'PC_BUFFER_RESOURCE'
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride) {
    extern u8 PCDeviceStateCacheEnabled;
    extern i32 PCDeviceLastResult;
    if (PCDeviceStateCacheEnabled != 0) {
        if (g_unk009d5978.vertex_buffer == buffer && g_unk009d5978.stream_stride == stride && g_unk009d5978.stream_number == stream &&
            g_unk009d5978.stream_offset == offset) {
            return;
        }
        g_unk009d5978.vertex_buffer = buffer;
        g_unk009d5978.stream_number = stream;
        g_unk009d5978.stream_stride = stride;
        g_unk009d5978.stream_offset = offset;
    }
    PCDeviceLastResult =
        ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->SetStreamSource(stream, (IDirect3DVertexBuffer9 *)buffer, offset, stride);
}

extern "C" void PCDeviceSetStreamSourceFreq(u32 stream, u32 setting) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetStreamSourceFreq(stream, setting);
}

extern "C" void PCDeviceSetTexture(u32 stage, void *texture) {
    extern u8 PCDeviceStateCacheEnabled;
    extern i32 PCDeviceLastResult;
    if (PCDeviceStateCacheEnabled != 0 && stage < 5) {
        if (g_unk009d5978.textures[stage] == texture) {
            return;
        }
        g_unk009d5978.textures[stage] = texture;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetTexture(stage, (IDirect3DBaseTexture9 *)texture);
}

extern "C" void PCDeviceSetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE type, DWORD value) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetTextureStageState(stage, type, value);
}

extern "C" void PCDeviceSetTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetTransform(state, matrix);
}

extern "C" void PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl) {
    if (PCDeviceStateCacheEnabled) {
        if (g_unk009d5978.vertex_declaration == decl) {
            return;
        }
        g_unk009d5978.vertex_declaration = decl;
    }
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetVertexDeclaration(decl);
}

extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetVertexShader(shader);
}

extern "C" void PCDeviceSetVertexShaderConstantBPc(u32 start, const BOOL *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetVertexShaderConstantB(start, data, count);
}

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetVertexShaderConstantF(reg, data, count);
}

extern "C" void PCDeviceSetVertexShaderConstantI(u32 reg, const i32 *data, u32 count) {
    extern i32 PCDeviceLastResult;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->SetVertexShaderConstantI(reg, data, count);
}

extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);

extern "C" void NuVpSubmit(const void *viewport) {
    if (viewport != NULL) {
        ((CD3DCore *)&g_d3dCoreGrab)->SetViewport((const D3DVIEWPORT9 *)viewport);
    }
}

extern "C" i32 PCDeviceShowCursor(i32 show) {
    extern i32 PCDeviceLastResult;
    if (g_d3dCoreGrab.device != NULL) {
        NudxFw_D3DBeginCriticalSection();
        IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
        PCDeviceLastResult = device->ShowCursor(show);
        NudxFw_D3DEndCriticalSection();
    }
    return 0;
}

extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    device->SetCursorPosition(x, y, 0);
    return 0;
}

extern "C" void PCDeviceStretchRect(IDirect3DSurface9 *src, const RECT *src_rect, IDirect3DSurface9 *dst, const RECT *dst_rect,
                                    D3DTEXTUREFILTERTYPE filter) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->StretchRect(src, src_rect, dst, dst_rect, filter);
}

extern "C" i32 PCDeviceTestCooperativeLevel() {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    return device->TestCooperativeLevel();
}

extern "C" void PCDeviceUpdateSurface(IDirect3DSurface9 *src, const RECT *src_rect, IDirect3DSurface9 *dst, const POINT *dst_point) {
    extern i32 PCDeviceLastResult;
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->UpdateSurface(src, src_rect, dst, dst_point);
}

extern "C" void PCDeviceUpdateTexture(IDirect3DBaseTexture9 *src, IDirect3DBaseTexture9 *dst) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->UpdateTexture(src, dst);
}

extern "C" void PCDeviceValidateDevice(DWORD *passes) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->ValidateDevice(passes);
}

extern "C" i32 __stdcall D3DXCreateTextureFromFileInMemoryEx(void *device, const void *data, u32 size, u32 width, u32 height, u32 levels,
                                                             u32 usage, i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
                                                             void *information, void *palette, void **resource);

extern "C" i32 __stdcall D3DXCreateTextureFromFileInMemory(void *device, const void *data, u32 size, void **texture);

__int64 NuFileSize(char *filepath);
void *NuFileLoad(char *filepath);
extern "C" void NuMemFreeFn(void *p, const char *file, i32 line);

extern "C" void PCDeviceLoadFileLockedUnk(char *path, void *c) {
    NudxFw_D3DBeginCriticalSection();
    u32 size = (u32)NuFileSize(path);
    if (size > 0) {
        void *data = NuFileLoad(path);
        if (data != NULL) {
            PCDeviceLastResult = D3DXCreateTextureFromFileInMemory(g_d3dCoreGrab.device, data, size, (void **)c);
            NuMemFreeFn(data, ".\\d3dCalls.cpp", 0x41c);
        }
    }
    NudxFw_D3DEndCriticalSection();
}

extern "C" i32 __stdcall D3DXCreateRenderToSurface(void *device, u32 width, u32 height, i32 format, i32 depth_stencil,
                                                   i32 depth_stencil_format, void **render);
extern "C" i32 __stdcall D3DXCreateFontA(void *device, i32 height, u32 width, u32 weight, u32 mip_levels, i32 italic, u32 char_set,
                                         u32 output_precision, u32 quality, u32 pitch_and_family, const char *face_name, void **font);
extern "C" i32 __stdcall D3DXCreateEffectFromFileA(void *device, const char *path, const void *defines, void *include, u32 flags,
                                                   void *pool, void **effect, void **errors);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateRenderToSurface(u32 width, u32 height, i32 format, i32 depth_stencil, i32 depth_stencil_format,
                                              void **render) {
    PCDeviceLastResult =
        D3DXCreateRenderToSurface(g_d3dCoreGrab.device, width, height, format, depth_stencil, depth_stencil_format, render);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateFont(i32 height, u32 width, u32 weight, u32 mip_levels, i32 italic, u32 char_set, u32 output_precision,
                                   u32 quality, u32 pitch_and_family, const char *face_name, void **font) {
    PCDeviceLastResult = D3DXCreateFontA(g_d3dCoreGrab.device, height, width, weight, mip_levels, italic, char_set, output_precision,
                                         quality, pitch_and_family, face_name, font);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateEffectFromFile(const char *path, const void *defines, void *include, u32 flags, void *pool, void **effect,
                                             void **errors) {
    PCDeviceLastResult = D3DXCreateEffectFromFileA(g_d3dCoreGrab.device, path, defines, include, flags, pool, effect, errors);
}

extern "C" void d3dxCreateTextureFromFileInMemory(int data, int size, void *out) {
    PCDeviceLastResult = D3DXCreateTextureFromFileInMemory(g_d3dCoreGrab.device, (const void *)data, size, (void **)out);
}

extern "C" void PCDeviceUnk00531350(u32 a, u32 b, u32 c) {
    PCDeviceLastResult = D3DXCreateTextureFromFileInMemory(g_d3dCoreGrab.device, (const void *)a, b, (void **)c);
}

extern "C" void PCDeviceCreateTextureFromMemoryEx(const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage, i32 format,
                                                  i32 pool, u32 filter, u32 mip_filter, u32 colour_key, void *information, void *palette,
                                                  void **resource) {
    PCDeviceLastResult = D3DXCreateTextureFromFileInMemoryEx(g_d3dCoreGrab.device, data, size, width, height, levels, usage, format, pool,
                                                             filter, mip_filter, colour_key, information, palette, resource);
}

extern "C" i32 __stdcall D3DXCreateCubeTextureFromFileInMemory(void *device, const void *data, u32 size, void **texture);

extern "C" void PCDeviceUnk005313d0(u32 a, u32 b, u32 c) {
    PCDeviceLastResult = D3DXCreateCubeTextureFromFileInMemory(g_d3dCoreGrab.device, (const void *)a, b, (void **)c);
}

extern "C" void NuMemFreeFn(void *p, const char *file, i32 line);

extern "C" void PCDeviceLoadFileUnk(char *path, void *c) {
    u32 size = (u32)NuFileSize(path);
    if (size > 0) {
        void *data = NuFileLoad(path);
        if (data != NULL) {
            PCDeviceLastResult = D3DXCreateCubeTextureFromFileInMemory(g_d3dCoreGrab.device, data, size, (void **)c);
            NuMemFreeFn(data, ".\\d3dCalls.cpp", 0x470);
        }
    }
}

extern "C" i32 __stdcall D3DXCreateEffect(void *device, const void *data, u32 size, const void *defines, void *include, u32 flags,
                                          void *pool, void **effect, void **errors);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateEffect(const void *data, u32 size, const void *defines, void *include, u32 flags, void *pool, void **effect,
                                     void **errors) {
    PCDeviceLastResult = D3DXCreateEffect(g_d3dCoreGrab.device, data, size, defines, include, flags, pool, effect, errors);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceReleaseResource(IDirect3DResource9 *resource) {
    PCDeviceLastResult = resource->Release();
}

extern "C" void PCDeviceReleaseTexture(IDirect3DBaseTexture9 **texture) {
    if (*texture != NULL) {
        (*texture)->Release();
        *texture = NULL;
    }
}

struct Unk_VtObj {
    struct Unk_Vt *vt;
};

struct Unk_Vt {
    char pad[0x30];
    i32(__stdcall *fn)(Unk_VtObj *);
};

struct Unk_Vt2 {
    char pad[0x2c];
    i32(__stdcall *fn)(void *, i32, i32, i32, i32);
};

struct Unk_VtObj2 {
    struct Unk_Vt2 *vt;
};

void d3dVBLock(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o) {
    PCDeviceLastResult = o->vt->fn(o, a, b, c, d);
}

i32 FUN_00531500(Unk_VtObj *o) {
    return o->vt->fn(o);
}

void FUN_00531510(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o) {
    PCDeviceLastResult = o->vt->fn(o, a, b, c, d);
}

i32 FUN_00531540(Unk_VtObj *o) {
    return o->vt->fn(o);
}

void Unk_00531550(void) {
}

extern "C" void PCDeviceSetVertexShaderMatrix(u32 start, const f32 *matrix) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = device->SetVertexShaderConstantF(start, matrix, 4);
}

extern "C" void PCDeviceSetVertexShaderRows(u32 start, const f32 *rows) {
    extern i32 PCDeviceLastResult;
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->SetVertexShaderConstantF(start, rows, 1);
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->SetVertexShaderConstantF(start + 1, rows + 3, 1);
    PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->SetVertexShaderConstantF(start + 2, rows + 6, 1);
}

extern "C" void PCDeviceSetGammaRamp(const D3DGAMMARAMP *ramp) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    device->SetGammaRamp(0, D3DSGR_CALIBRATE, ramp);
}

extern "C" void PCDeviceGetGammaRamp(D3DGAMMARAMP *ramp) {
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    device->GetGammaRamp(0, ramp);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceToggleStateCache(void) {
    PCDeviceStateCacheEnabled = PCDeviceStateCacheEnabled == 0;
}

extern "C" const char *WINAPI DXGetErrorString9A(HRESULT hr);
int NuFileWrite(int file, void *data, int size);

extern "C" void NuPCSaveSurfaceToFile(const char *prefix, IDirect3DSurface9 *surface) {
    IDirect3DSurface9 *copy;
    IDirect3DTexture9 *texture;
    D3DSURFACE_DESC desc;
    D3DLOCKED_RECT locked;
    BITMAPFILEHEADER file_header;
    BITMAPINFOHEADER info_header;
    char path[256];
    IDirect3DDevice9 *device;
    int file;
    u8 *row;
    i32 width;
    i32 height;
    i32 pitch;
    i32 index;
    i32 y;

    NudxFw_D3DBeginCriticalSection();
    surface->GetDesc(&desc);
    width = desc.Width;
    height = desc.Height;
    device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->CreateTexture(width, height, 1, 0, desc.Format, D3DPOOL_SYSTEMMEM, &texture, NULL);
    texture->GetSurfaceLevel(0, &copy);
    index = 0;
    sprintf(path, "%s_pc%03d.bmp", prefix, index++);
    while (NuFileSize(path) > 0) {
        sprintf(path, "%s_pc%03d.bmp", prefix, index++);
    }
    device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    DXGetErrorString9A(device->GetRenderTargetData(surface, copy));
    file_header.bfType = 0x4d42;
    file_header.bfSize = width * height * 4 + 0x36;
    file_header.bfReserved1 = 0;
    file_header.bfReserved2 = 0;
    file_header.bfOffBits = 0x36;
    info_header.biSize = 0x28;
    info_header.biWidth = width;
    info_header.biHeight = height;
    info_header.biPlanes = 1;
    info_header.biBitCount = 0x20;
    info_header.biCompression = 0;
    info_header.biSizeImage = width * height * 4;
    info_header.biXPelsPerMeter = 1;
    info_header.biYPelsPerMeter = 1;
    info_header.biClrUsed = 0;
    info_header.biClrImportant = 0;
    copy->LockRect(&locked, NULL, D3DLOCK_READONLY);
    file = NuFileOpen(path, 1);
    NuFileWrite(file, &file_header, sizeof(file_header));
    NuFileWrite(file, &info_header, sizeof(info_header));
    pitch = locked.Pitch;
    row = (u8 *)locked.pBits + (height - 1) * pitch;
    for (y = 0; y < height; y++) {
        NuFileWrite(file, row, width * 4);
        row -= pitch;
    }
    NuFileClose(file);
    copy->UnlockRect();
    if (texture != NULL) {
        texture->Release();
        texture = NULL;
    }
    if (copy != NULL) {
        copy->Release();
        copy = NULL;
    }
    NudxFw_D3DEndCriticalSection();
}

inline PC_DEVICE_STATE_CACHE::PC_DEVICE_STATE_CACHE() {
    Invalidate();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void CpuDetectFeatures(void) {
    __asm {
    pushfd
    pop eax
    mov ecx, eax
    xor eax, 0x200000
    push eax
    popfd
    pushfd
    pop eax
    xor eax, ecx
    jne has_cpuid
    mov CpuHasCpuid, 0
    mov CpuBasicLeafMax, 0
    mov ebx, CpuVendorNoCpuid.word0
    mov edx, CpuVendorNoCpuid.word1
    mov ecx, CpuVendorNoCpuid.word2
    mov CpuVendorName.word0, ebx
    mov CpuVendorName.word1, edx
    mov CpuVendorName.word2, ecx
    jmp done
  has_cpuid:
    mov CpuHasCpuid, 1
    mov eax, 0
    cpuid
    mov CpuBasicLeafMax, eax
    mov CpuVendorName.word0, ebx
    mov CpuVendorName.word1, edx
    mov CpuVendorName.word2, ecx
    cmp ebx, CpuVendorIntel.word0
    jne not_intel
    cmp edx, CpuVendorIntel.word1
    jne not_intel
    cmp ecx, CpuVendorIntel.word2
    jne not_intel
    mov CpuVendor, 1
    jmp vendor_known
  not_intel:
    cmp ebx, CpuVendorAmd.word0
    jne not_amd
    cmp edx, CpuVendorAmd.word1
    jne not_amd
    cmp ecx, CpuVendorAmd.word2
    jne not_amd
    mov CpuVendor, 2
    jmp vendor_known
  not_amd:
    cmp ebx, CpuVendorCyrix.word0
    jne not_cyrix
    cmp edx, CpuVendorCyrix.word1
    jne not_cyrix
    cmp ecx, CpuVendorCyrix.word2
    jne not_cyrix
    mov CpuVendor, 3
    jmp vendor_known
  not_cyrix:
    mov CpuVendor, 0
  vendor_known:
    cmp eax, 0
    je done
    mov eax, 1
    cpuid
    mov edi, eax
    and edi, 0x3000
    shr edi, 12
    mov CpuProcessorType, edi
    mov edi, eax
    and edi, 0xf00
    shr edi, 8
    mov CpuFamily, edi
    mov edi, eax
    and edi, 0xf0
    shr edi, 4
    mov CpuModel, edi
    mov edi, eax
    and edi, 0xf
    shr edi, 0
    mov CpuStepping, edi
    mov CpuBrandIndex, bl
    mov edi, edx
    and edi, 0x1
    shr edi, 0
    mov CpuHasFpu, edi
    mov edi, edx
    and edi, 0x2
    shr edi, 1
    mov CpuHasVme, edi
    mov edi, edx
    and edi, 0x1
    shr edi, 0
    mov CpuHasFpu, edi
    mov edi, edx
    and edi, 0x4
    shr edi, 2
    mov CpuHasDe, edi
    mov edi, edx
    and edi, 0x8
    shr edi, 3
    mov CpuHasPse, edi
    mov edi, edx
    and edi, 0x10
    shr edi, 4
    mov CpuHasTsc, edi
    mov edi, edx
    and edi, 0x20
    shr edi, 5
    mov CpuHasMsr, edi
    mov edi, edx
    and edi, 0x40
    shr edi, 6
    mov CpuHasPae, edi
    mov edi, edx
    and edi, 0x80
    shr edi, 7
    mov CpuHasMce, edi
    mov edi, edx
    and edi, 0x100
    shr edi, 8
    mov CpuHasCx8, edi
    mov edi, edx
    and edi, 0x200
    shr edi, 9
    mov CpuHasApic, edi
    mov edi, edx
    and edi, 0x1000
    shr edi, 12
    mov CpuHasMtrr, edi
    mov edi, edx
    and edi, 0x2000
    shr edi, 13
    mov CpuHasPge, edi
    mov edi, edx
    and edi, 0x4000
    shr edi, 14
    mov CpuHasMca, edi
    mov edi, edx
    and edi, 0x8000
    shr edi, 15
    mov CpuHasCmov, edi
    mov edi, edx
    and edi, 0x800000
    shr edi, 23
    mov CpuHasMmx, edi
    mov eax, CpuVendor
    cmp eax, 1
    je intel_features
    cmp eax, 2
    je amd_features
    cmp eax, 3
    je cyrix_features
    jmp done
  intel_features:
    mov edi, edx
    and edi, 0x2000000
    shr edi, 25
    mov CpuHasSse, edi
    mov edi, edx
    and edi, 0x4000000
    shr edi, 26
    mov CpuHasSse2, edi
    jmp done
  amd_features:
    mov edi, edx
    and edi, 0x2000000
    shr edi, 25
    mov CpuHasSse, edi
    mov eax, 0x80000000
    cpuid
    mov CpuExtendedLeafMax, eax
    test eax, eax
    je done
    mov eax, 0x80000001
    cpuid
    mov CpuExtendedFeatures, edx
    mov edi, edx
    and edi, 0x80000000
    shr edi, 31
    mov CpuHas3dNow, edi
    jmp done
  cyrix_features:
    mov eax, 0x80000000
    cpuid
    mov CpuExtendedLeafMax, eax
    cmp eax, 0x80000000
    jl done
    mov eax, 0x80000001
    cmp eax, CpuExtendedLeafMax
    ja done
    cpuid
    mov CpuExtendedFeatures, edx
    jmp done
  done:
    }
    // The OS must also save the SSE registers: probe with an SSE instruction that
    // faults without that support.
    if (CpuVendor == 2 && CpuHasSse != 0) {
        __try {
            __asm orps xmm0, xmm0
        } __except (1) { // EXCEPTION_EXECUTE_HANDLER
            CpuHasSse = 0;
        }
    }
    CpuFeaturesDetected = 1;
}

#define CPU_ENSURE_DETECTED()                                                                                                              \
    if (!CpuFeaturesDetected) {                                                                                                            \
        CpuDetectFeatures();                                                                                                               \
        CpuFeaturesDetected = 1;                                                                                                           \
    }

i32 Unk_00531c10(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasCpuid;
}

u32 Unk_00531c30(void) {
    CPU_ENSURE_DETECTED();
    return CpuFamily;
}

u32 Unk_00531c50(void) {
    CPU_ENSURE_DETECTED();
    return CpuProcessorType;
}

u32 Unk_00531c70(void) {
    CPU_ENSURE_DETECTED();
    return CpuModel;
}

u32 Unk_00531c90(void) {
    CPU_ENSURE_DETECTED();
    return CpuStepping;
}

u32 Unk_00531cb0(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d5c78;
}

i32 Unk_00531cd0(void) {
    CPU_ENSURE_DETECTED();
    return CpuBasicLeafMax;
}

u32 Unk_00531cf0(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d5c98;
}

u32 Unk_00531d10(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasFpu;
}

u32 Unk_00531d30(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasMmx;
}

u32 Unk_00531d50(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasTsc;
}

u32 Unk_00531d70(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasDe;
}

u32 Unk_00531d90(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasApic;
}

u32 Unk_00531db0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasCmov;
}

u32 Unk_00531dd0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasVme;
}

u32 Unk_00531df0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasPse;
}

u32 Unk_00531e10(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasMsr;
}

u32 Unk_00531e30(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasPae;
}

u32 Unk_00531e50(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasMce;
}

u32 Unk_00531e70(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasCx8;
}

u32 Unk_00531e90(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasMtrr;
}

u32 Unk_00531eb0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasPge;
}

u32 Unk_00531ed0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasMca;
}

u32 Unk_00531ef0(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d5cd8;
}

u32 Unk_00531f10(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d5cdc;
}

u32 Unk_00531f30(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d5ce0;
}

u32 Unk_00531f50(void) {
    CPU_ENSURE_DETECTED();
    return CpuUnk9d5ce4;
}

u32 Unk_00531f70(void) {
    CPU_ENSURE_DETECTED();
    return CpuHas3dNow;
}

u32 Unk_00531f90(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasSse;
}

u32 Unk_00531fb0(void) {
    CPU_ENSURE_DETECTED();
    return CpuHasSse2;
}

// Keeps the header-inline copies above alive until their real callers are
// matched.
#pragma inline_depth(0)
#pragma inline_depth()
