# debris types

- [confirmed] `src/nu2api/numusic/debris_types.h` is the single definition of `debris_particle_s`, `debris_info_s`/`DEBRIS_INFO` (0x428), `debris_key_s` (0x330), `debris_chunk_control_s` (0x2c), `debris_particle_chunk_s`, `debris_render_chunk_s`/`DEBRIS_RENDER_CHUNK` (0x64). It replaces four local copies (numusic/sfx_unk, gameapi/sfx_unk, batman/game_deb_unk, gameapi/parts_unk).
- [confirmed] `debris_info_s.page` (0x011) was `i8` in numusic/sfx_unk.cpp and `u8` in batman/game_deb_unk.cpp. The header uses `u8`; `LookupDebrisEffectPageIgnore` (0x55fc00) compares against an `i8` argument, so its four `debtab[i]->page` uses cast `(i8)` to get the movsx the original has. Same offset and size either way.
- [confirmed] gameapi/sfx_unk.cpp's `DebRenderChunk` (which had `pad58[8]`) is now `DEBRIS_RENDER_CHUNK`; the 0x58/0x5c bytes are `previous`/`next` per numusic/sfx_unk.cpp's use.
- [likely] `debris_particle_chunk_s` is only `pad0[0x20]` plus 32 particles; its real header fields are unknown.
- [open] The partial views (`DebrisKeyView`, `DebKeyView`, `DebColView`) are left alone; they could be folded into the key struct once their offsets are cross-checked.
