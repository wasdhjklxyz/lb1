// batman/wavreader_unk.cpp: WavReader, the reader of .wav files; file name
// unproven.

#include "wavreader_unk.h"
#include "../nu2api/nucore/common.h"

// Debug report, compiled out. It stands before the header statics.
static void WavDebugUnk0053a460(...) {
}

#include "../nu2api/numath/nuinline_unk.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Raw view of the dat header: only the archive file name is evidenced.
struct nudathdr_s {
    u8 pad00[0xbc];
    char *file_name; // 0xbc
};

// Looks a file up in the dat; returns its offset and size.
int NuDatGetFileInfo(struct NUDATHDR *header, char *name, union _LARGE_INTEGER *offset, int *length);

WavReader::WavReader() {
    file = 0;
}

HRESULT WavReader::Open(char *name, WAVEFORMATEX *wfx) {
    return E_FAIL;
}

WAVEFORMATEX *WavReader::GetFormat() {
    return &format;
}

u32 WavReader::MakeFourCC(char *s) {
    return ((((s[3] << 8) | s[2]) << 8 | s[1]) << 8) | s[0];
}

u32 WavReader::GetSize() {
    if (file != 0) {
        return (data_end - data_start) * format.nBlockAlign;
    }
    return 0;
}

HRESULT WavReader::ResetFile() {
    if (file != 0) {
        position = data_start;
        return S_OK;
    }
    return E_FAIL;
}

HRESULT WavReader::Close() {
    if (file != 0) {
        CloseHandle(file);
        file = 0;
        return S_OK;
    }
    return E_FAIL;
}

i32 WavReader::SetOffset(f32 offset) {
    u32 align = format.nBlockAlign;
    position = (i32)((f32)(format.nAvgBytesPerSec / align) * offset);
    position = MAX(data_start, MIN(data_end, position));
    return format.nBlockAlign * position;
}

BOOL WavReader::SetFilePointer64(HANDLE file, LONGLONG distance, LONGLONG *new_pos, DWORD method) {
    LARGE_INTEGER dist;
    LARGE_INTEGER pos;
    dist.QuadPart = distance;
    BOOL ok = SetFilePointerEx(file, dist, &pos, method);
    if (new_pos != 0) {
        *new_pos = pos.QuadPart;
    }
    return ok;
}

WavReader::~WavReader() {
    if (file != 0) {
        CloseHandle(file);
        file = 0;
    }
}

BOOL WavReader::FindChunk(HANDLE file, char *id, CHUNKINFO *ck) {
    u32 fourcc = MakeFourCC(id);
    DWORD read;
    LARGE_INTEGER pos;
    LARGE_INTEGER dist;
    while (ReadFile(file, ck, 8, &read, NULL) && read == 8) {
        if (ck->id == fourcc) {
            dist.QuadPart = 0;
            SetFilePointerEx(file, dist, &pos, FILE_CURRENT);
            ck->offset = pos.LowPart - base.LowPart;
            return TRUE;
        }
        dist.QuadPart = ck->size;
        if (SetFilePointerEx(file, dist, &pos, FILE_CURRENT) == -1) {
            break;
        }
    }
    return FALSE;
}

BOOL WavReader::LeaveChunk(HANDLE file, CHUNKINFO *ck) {
    LARGE_INTEGER pos;
    LARGE_INTEGER dist;
    dist.QuadPart = (LONGLONG)ck->offset + ck->size + base.QuadPart;
    return SetFilePointerEx(file, dist, &pos, FILE_BEGIN) != -1;
}

HRESULT WavReader::Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx) {
    struct {
        u32 riff;
        u32 size;
        u32 wave;
    } riff;

    DWORD read;
    CHUNKINFO ck;
    file = 0;
    base.QuadPart = 0;
    if (hdr != NULL) {
        u32 size;
        if (NuDatGetFileInfo((struct NUDATHDR *)hdr, name, (union _LARGE_INTEGER *)&base, (i32 *)&size)) {
            WavDebugUnk0053a460(name);
            file = CreateFileA(hdr->file_name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
            if (file != INVALID_HANDLE_VALUE) {
                SetFilePointer64(file, base.QuadPart, NULL, FILE_BEGIN);
            } else {
                WavDebugUnk0053a460(hdr->file_name);
            }
        }
    } else {
        WavDebugUnk0053a460(name);
        file = CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN | FILE_ATTRIBUTE_READONLY,
                           NULL);
    }
    if (file != INVALID_HANDLE_VALUE) {
        if (ReadFile(file, &riff, 12, &read, NULL) && read == 12 && riff.riff == 0x46464952 && riff.wave == 0x45564157 &&
            FindChunk(file, "fmt ", &ck) && ck.size >= 16) {
            memset(&format, 0, sizeof(WAVEFORMATEX));
            if (ReadFile(file, &format, 16, &read, NULL) && read == 16) {
                format.cbSize = 0;
                if (wfx != NULL) {
                    *wfx = format;
                }
                if (format.wFormatTag == 1) {
                    LeaveChunk(file, &ck);
                    if (FindChunk(file, "data", &ck)) {
                        data_offset = ck.offset;
                        data_size = ck.size;
                        if (ck.size != 0) {
                            data_end = (i32)ck.size / format.nBlockAlign - 1;
                            data_start = 0;
                            position = 0;
                            return S_OK;
                        }
                    }
                }
            }
        }
        CloseHandle(file);
        file = 0;
        return E_FAIL;
    }
    WavDebugUnk0053a460(name);
    return E_FAIL;
}

HRESULT WavReader::Read(u8 *buf, u32 size, u32 *read) {
    if (file != 0) {
        i32 blocks = size / format.nBlockAlign;
        if (blocks >= data_end - position) {
            blocks = data_end - position;
        }
        i32 amount = blocks * format.nBlockAlign;
        i32 offset = position * format.nBlockAlign;
        if ((u32)amount != size) {
            WavDebugUnk0053a460();
            WavDebugUnk0053a460(size, amount);
        }
        DWORD got;
        if (SetFilePointer64(file, base.QuadPart + (i64)offset + data_offset, NULL, FILE_BEGIN)) {
            if (ReadFile(file, buf, amount, &got, NULL) && (u32)amount == got) {
                if (read != 0) {
                    *read = got;
                }
                position += blocks;
                return S_OK;
            }
            WavDebugUnk0053a460();
            WavDebugUnk0053a460(amount);
            WavDebugUnk0053a460(got);
            WavDebugUnk0053a460(size);
        } else {
            WavDebugUnk0053a460();
            WavDebugUnk0053a460(offset);
            WavDebugUnk0053a460(data_offset);
            WavDebugUnk0053a460(GetSize());
        }
    }
    if (read != 0) {
        *read = 0;
    }
    return E_FAIL;
}
