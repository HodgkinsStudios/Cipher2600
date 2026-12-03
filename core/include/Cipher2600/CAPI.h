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
#define CIPHER2600_MAX_VIDEO_HEIGHT 312u
#define CIPHER2600_AUDIO_SAMPLE_RATE 31400u
#define CIPHER2600_MAX_AUDIO_PENDING 32768u
/* Additive explicit mapper values; earlier integer IDs are unchanged. */
#define CIPHER2600_MAPPER_UA 18
#define CIPHER2600_MAPPER_0840 19
#define CIPHER2600_MAPPER_EF 20
#define CIPHER2600_MAPPER_EFSC 21
#define CIPHER2600_MAPPER_DPC 22
#define CIPHER2600_MAPPER_SUPERCHARGER 23
#define CIPHER2600_MAPPER_FA2 24
#define CIPHER2600_MAPPER_X07 25
#define CIPHER2600_MAPPER_SB 26
#define CIPHER2600_MAPPER_DF 27
#define CIPHER2600_MAPPER_DFSC 28
#define CIPHER2600_MAPPER_BF 29
#define CIPHER2600_MAPPER_BFSC 30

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
/* Set power-on bank of installed whole-bank cartridge and reset; -1 restores mapper default. */
CIPHER2600_API int cipher2600_set_start_bank(Cipher2600_Handle* handle,int bank);
CIPHER2600_API void cipher2600_reset(Cipher2600_Handle* handle);
/* FA2 nonvolatile 256-byte flash image. Host supplies persistence per ROM.
 * Available for seven-bank FA2 (including padded 29/32 KiB variants).
 * Import after loading ROM and before game execution; export at shutdown.
 * Reset preserves completed flash writes; loading a new ROM clears flash.
 */
CIPHER2600_API int cipher2600_fa2_import_flash(Cipher2600_Handle* handle,const uint8_t* data,size_t length);
CIPHER2600_API int cipher2600_fa2_export_flash(const Cipher2600_Handle* handle,uint8_t* data,size_t length);
/* Explicitly choose an 8448-byte cassette load after a multi-load prompt.
 * Compatibility fast-start only; returns 0 if accessory firmware is installed.
 * For firmware-controlled loading use cipher2600_supercharger_prepare_tape. */
CIPHER2600_API int cipher2600_supercharger_load(Cipher2600_Handle* handle,unsigned load_number);
/* Optional externally supplied 2KiB Supercharger firmware image.  Without it
 * cassette load starts in compatibility fast-start mode. Firmware mode
 * does not preload cassette RAM. ABI v1 additive. */
CIPHER2600_API int cipher2600_supercharger_firmware(Cipher2600_Handle* handle,const uint8_t* rom,size_t length);
/* Feed sign-thresholded cassette PCM to the *real supplied* Supercharger BIOS
 * via its $1FF9 input. Pass signed mono samples, 8000..192000 Hz. This is an
 * experimental BIOS tape-input path, not a fully certified tape decoder.
 * Call after loading a Supercharger cartridge and installing its firmware.
 */
CIPHER2600_API int cipher2600_supercharger_tape_pcm(Cipher2600_Handle* handle,const int16_t* data,size_t count,unsigned sample_rate);
/* Explicitly remove accessory firmware and return to decoded fast-start. */
CIPHER2600_API void cipher2600_supercharger_clear_firmware(Cipher2600_Handle* handle);
/* Generate slow FSK from the selected physical 8448-byte load ordinal (0-based).
 * Requires installed accessory firmware; replaces the recording without resetting
 * the CPU or cartridge RAM. Does not execute a compatibility loader. */
CIPHER2600_API int cipher2600_supercharger_prepare_tape(Cipher2600_Handle* handle,unsigned ordinal);
CIPHER2600_API void cipher2600_set_paused(Cipher2600_Handle* handle, int paused);
CIPHER2600_API void cipher2600_set_inputs(Cipher2600_Handle* handle, const Cipher2600_Inputs* inputs);
/* Optional four-paddle input, without changing the ABI-v1 Inputs structure.
 * Both arrays have four bytes. Positions are 0 (fast charge) to 255 (slow).
 * Pass NULL for both arrays to disconnect all paddles.
 * buttons 1=pressed, 0=released (mapped to RIOT SWCHA bits 7,6,3,2).
 */
CIPHER2600_API void cipher2600_set_paddles(Cipher2600_Handle* handle, const uint8_t* positions, const uint8_t* buttons);
/* Driving controller: port 0/1, detent 0..15 or -1 to disconnect.
 * Consecutive detents generate Gray-code transitions; the host supplies
 * positions over time. While connected it replaces joystick and paddles
 * on that port. Fire is active for nonzero pressed. Invalid args return 0. */
CIPHER2600_API int cipher2600_set_driving(Cipher2600_Handle* handle, unsigned port, int detent, int pressed);
/* Keyboard/touch pad: port 0/1, mask -1 disconnects, bits 0..11 row-major. */
CIPHER2600_API int cipher2600_set_keypad(Cipher2600_Handle* handle,unsigned port,int mask);
/* Booster Grip: port 0/1, -1 disconnected, bit 0 front trigger (pin 5),
 * bit 1 thumb (pin 9). Joystick directions and fire remain separate.
 * A keypad/driving controller or mounted Kid Vid takes precedence. */
CIPHER2600_API int cipher2600_set_booster(Cipher2600_Handle* handle,unsigned port,int mask);
/* Experimental XG-1 optical light gun. connected and trigger are 0/1;
 * aim x=0..159, y=0..311 in software-visible raster, or both -1 off-screen.
 * Connected gun owns that port; mounted Kid Vid takes precedence on right.
 * Invalid arguments return 0 without changes. Trigger is active high on
 * pin 1; light detection is active low on pin 6 and follows the live beam.
 * The aperture, luminance threshold and pulse width are nominal, not calibrated. */
CIPHER2600_API int cipher2600_set_lightgun(Cipher2600_Handle* handle,unsigned port,int connected,int x,int y,int trigger);
/* Experimental Kid Vid right-port transport. Mount after loading a ROM.
 * The caller supplies one 0/1 pin-4 level per sample and optional signed
 * voice PCM of identical length/rate (1..192000 Hz). Data must be decoded
 * from a real tape/control capture; ordinary mono voice WAVs are not data.
 * Inputs copied, max 32 Mi samples. Reset stops motor but preserves tape
 * position; eject/new ROM discards tape. Audio is a SEPARATE 31.4 kHz stream.
 */
CIPHER2600_API int cipher2600_kidvid_mount(Cipher2600_Handle* handle,const uint8_t* levels,const int16_t* voice,size_t count,unsigned rate);
/* Experimental stereo RIFF PCM capture (8-bit unsigned or 16/24/32-bit signed integer, including PCM extensible WAV).
 * Explicit data channel 0=left, 1=right; other channel is voice.
 * Low/high comparator thresholds in signed 16-bit units, low < high.
 * invert=0 normal, 1 reversed polarity. Mono, malformed and unsupported
 * formats rejected without replacing the mounted tape. Thresholds must
 * be calibrated to real capture hardware; this is NOT a tape synthesizer.
 */
CIPHER2600_API int cipher2600_kidvid_mount_wav(Cipher2600_Handle* handle,const uint8_t* bytes,size_t length,unsigned data_channel,int16_t low,int16_t high,int invert);
/* Timestamped real pin-4 logic transitions, strictly increasing within
 * (0,duration_ticks), tick_rate 1..10 MHz. At most 4 Mi edges. Set initial_high
 * to the measured initial level; subsequent edges toggle it. Optional voice
 * PCM has its own rate (1..192000) and same time origin. No voice: NULL,0,0.
 * Position reports capture ticks; duration must fit size_t. No title matching.
 * A zero-transition capture is valid. Data copied; invalid mount is atomic.
 */
CIPHER2600_API int cipher2600_kidvid_mount_edges(Cipher2600_Handle* handle,const uint64_t* edges,size_t edge_count,uint64_t duration_ticks,unsigned tick_rate,int initial_high,const int16_t* voice,size_t voice_count,unsigned voice_rate);
/* Physical recorder PLAY enable, independent of console motor command.
 * Mount defaults to PLAY enabled for compatibility. Stop retains position.
 * Query motor still reports the console electrical command, not tape movement.
 */
CIPHER2600_API void cipher2600_kidvid_set_play(Cipher2600_Handle* handle,int enabled);
CIPHER2600_API int cipher2600_kidvid_play_enabled(const Cipher2600_Handle* handle);
CIPHER2600_API int cipher2600_kidvid_at_end(const Cipher2600_Handle* handle);
CIPHER2600_API unsigned cipher2600_kidvid_tick_rate(const Cipher2600_Handle* handle);
CIPHER2600_API void cipher2600_kidvid_eject(Cipher2600_Handle* handle);
CIPHER2600_API void cipher2600_kidvid_rewind(Cipher2600_Handle* handle);
CIPHER2600_API int cipher2600_kidvid_motor(const Cipher2600_Handle* handle);
CIPHER2600_API size_t cipher2600_kidvid_position(const Cipher2600_Handle* handle);
CIPHER2600_API size_t cipher2600_kidvid_audio_pending(const Cipher2600_Handle* handle);
CIPHER2600_API size_t cipher2600_kidvid_read_audio(Cipher2600_Handle* handle,int16_t* destination,size_t capacity);
CIPHER2600_API void cipher2600_set_pal(Cipher2600_Handle* handle, int pal);
/* Television standard: 0 NTSC, 1 PAL, 2 SECAM. Invalid values rejected. */
CIPHER2600_API int cipher2600_set_television(Cipher2600_Handle* handle, int standard);
/* Returns actual CPU cycles advanced until software VSYNC or the safety
 * timebox, zero on invalid handle, paused or previously jammed. */
CIPHER2600_API uint32_t cipher2600_step_frame(Cipher2600_Handle* handle);
/* Pointer is valid until handle destruction; contents updated on next frame. */
CIPHER2600_API const uint32_t* cipher2600_framebuffer(const Cipher2600_Handle* handle);
/* Optional completed-frame capture, same 160-pixel width, variable height.
 * Borrowed pointer stays valid until destruction; read only video_height rows.
 * The fixed 192-row framebuffer above retains its ABI and behavior. */
CIPHER2600_API const uint32_t* cipher2600_framebuffer_extended(const Cipher2600_Handle* handle);
/* Optional two-frame display persistence. Copies width*video_height pixels
 * into caller memory. Weight 0=current raw, 50=equal blend, 100=previous.
 * First frame or unequal heights: current raw. Returns 0 on invalid args.
 * Does not modify raw video or emulated hardware state. */
CIPHER2600_API size_t cipher2600_copy_persistence_frame(const Cipher2600_Handle* handle,uint32_t* output,size_t capacity,unsigned previous_weight);
CIPHER2600_API unsigned cipher2600_video_height(const Cipher2600_Handle* handle);
/* Count only software VSYNC events, never safety timeboxes. */
CIPHER2600_API uint64_t cipher2600_completed_frames(const Cipher2600_Handle* handle);
CIPHER2600_API int cipher2600_cpu_jammed(const Cipher2600_Handle* handle);
/* Copies up to 'capacity' mono signed samples and DRAINS the audio FIFO.
 * FIFO retains at most CIPHER2600_MAX_AUDIO_PENDING samples, dropping oldest
 * on overflow. For normal use drain the audio after each step.
 * If capacity == 0, no samples are consumed; use cipher2600_audio_pending().
 */
CIPHER2600_API size_t cipher2600_audio_pending(const Cipher2600_Handle* handle);
CIPHER2600_API size_t cipher2600_read_audio(Cipher2600_Handle* handle, int16_t* destination, size_t capacity);
#ifdef __cplusplus
}
#endif
#endif
