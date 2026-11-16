/* Cipher2600 portable C ABI — version 1. C11/C++ compatible. No GUI dependencies.
 * Pixel buffer format is 0xAARRGGBB (host-endian uint32_t values).
 * The caller owns all returned memory except framebuffer pointers (borrowed).
 * Handles are NOT thread-safe. One host thread must own each handle.
 * Created by Jacob Hodgkins.
 */
#ifndef CIPHER2600_CAPI_H
#define CIPHER2600_CAPI_H
#include <stddef.h>
#include <stdint.h>
#if defined(_WIN32) && !defined(CIPHER2600_CORE_STATIC)
  #if defined(CIPHER2600_CORE_EXPORTS)
    #define CIPHER2600_API __declspec(dllexport)
  #else
    #define CIPHER2600_API __declspec(dllimport)
  #endif
#else
  #define CIPHER2600_API
#endif
#ifdef __cplusplus
extern "C" {
#endif
#define CIPHER2600_ABI_VERSION 1u
#define CIPHER2600_VIDEO_WIDTH 160u
#define CIPHER2600_VIDEO_HEIGHT 192u
#define CIPHER2600_AUDIO_SAMPLE_RATE 31400u
/* Additive explicit mapper values; earlier integer IDs are unchanged. */
#define CIPHER2600_MAPPER_UA 18
#define CIPHER2600_MAPPER_0840 19
#define CIPHER2600_MAPPER_EF 20
#define CIPHER2600_MAPPER_EFSC 21
#define CIPHER2600_MAPPER_DPC 22
#define CIPHER2600_MAPPER_SUPERCHARGER 23
#define CIPHER2600_MAPPER_FA2 24

typedef struct Cipher2600_Handle Cipher2600_Handle;
typedef struct Cipher2600_Inputs {
    /* index 0 = left Atari port, index 1 = right Atari port */
    uint8_t up[2], down[2], left[2], right[2], fire[2];
    uint8_t select, reset, color, p0_expert, p1_expert;
} Cipher2600_Inputs;

CIPHER2600_API uint32_t cipher2600_abi_version(void);
CIPHER2600_API Cipher2600_Handle* cipher2600_create(void);
CIPHER2600_API void cipher2600_destroy(Cipher2600_Handle* handle);
/* mapper 0 auto, otherwise Cartridge::Mapper enum from Hardware.hpp; mismatch fails. */
CIPHER2600_API int cipher2600_load_rom(Cipher2600_Handle* handle, const uint8_t* rom, size_t length, int mapper);
CIPHER2600_API void cipher2600_reset(Cipher2600_Handle* handle);
/* Explicitly choose an 8448-byte cassette load after a multi-load prompt.
 * This does NOT synthesize the original tape waveform or Supercharger BIOS. */
CIPHER2600_API int cipher2600_supercharger_load(Cipher2600_Handle* handle,unsigned load_number);
/* Optional externally supplied 2KiB Supercharger firmware image.  Without it
 * cassette load starts in compatibility fast-start mode. This does not yet
 * emulate analog tape data (even when firmware is installed). ABI v1 additive. */
CIPHER2600_API int cipher2600_supercharger_firmware(Cipher2600_Handle* handle,const uint8_t* rom,size_t length);
/* Feed sign-thresholded cassette PCM to the *real supplied* Supercharger BIOS
 * via its $1FF9 input. Pass signed mono samples, 8000..192000 Hz. This is an
 * experimental BIOS tape-input path, not a fully certified tape decoder.
 * Call after loading a Supercharger cartridge and installing its firmware.
 */
CIPHER2600_API int cipher2600_supercharger_tape_pcm(Cipher2600_Handle* handle,const int16_t* data,size_t count,unsigned sample_rate);
CIPHER2600_API void cipher2600_set_paused(Cipher2600_Handle* handle, int paused);
CIPHER2600_API void cipher2600_set_inputs(Cipher2600_Handle* handle, const Cipher2600_Inputs* inputs);
/* Optional four-paddle input, without changing the ABI-v1 Inputs structure.
 * Both arrays have four bytes. Positions are 0 (fast charge) to 255 (slow).
 * Pass NULL for both arrays to disconnect all paddles.
 * buttons 1=pressed, 0=released (mapped to RIOT SWCHA bits 7,6,3,2).
 */
CIPHER2600_API void cipher2600_set_paddles(Cipher2600_Handle* handle, const uint8_t* positions, const uint8_t* buttons);
CIPHER2600_API void cipher2600_set_pal(Cipher2600_Handle* handle, int pal);
/* Returns CPU cycles executed, zero on invalid handle, paused or jammed. */
CIPHER2600_API uint32_t cipher2600_step_frame(Cipher2600_Handle* handle);
/* Pointer is valid until handle destruction; contents updated on next frame. */
CIPHER2600_API const uint32_t* cipher2600_framebuffer(const Cipher2600_Handle* handle);
CIPHER2600_API int cipher2600_cpu_jammed(const Cipher2600_Handle* handle);
/* Copies up to 'capacity' mono signed samples and DRAINS the audio FIFO.
 * For normal use pass capacity >= 32768 (more than max retained queue).
 * If capacity == 0, no samples are consumed; use cipher2600_audio_pending().
 */
CIPHER2600_API size_t cipher2600_audio_pending(const Cipher2600_Handle* handle);
CIPHER2600_API size_t cipher2600_read_audio(Cipher2600_Handle* handle, int16_t* destination, size_t capacity);
#ifdef __cplusplus
}
#endif
#endif
