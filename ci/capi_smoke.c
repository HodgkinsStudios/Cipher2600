/* Exercise the exported ABI from a C11 consumer, not just C++. */
#include "Cipher2600/CAPI.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"C API failure at line %d: %s\n",__LINE__,#x);goto fail;}}while(0)
int main(void){
    Cipher2600_Handle* h=NULL;
    uint8_t rom[4096];
    int16_t samples[1024];
    Cipher2600_Inputs input={0};
    uint8_t positions[4]={0,64,128,255}, buttons[4]={0,1,0,1};
    /* LDA #2; STA VSYNC; LDA #0; STA VSYNC; JMP $F000 */
    const uint8_t loop[]={0xa9,2,0x85,0,0xa9,0,0x85,0,0x4c,0,0xf0};
    memset(rom,0xea,sizeof rom);memcpy(rom,loop,sizeof loop);
    rom[0xffc]=0;rom[0xffd]=0xf0;rom[0xffe]=0;rom[0xfff]=0xf0;
    CHECK(cipher2600_abi_version()==1u);
    CHECK(cipher2600_step_frame(NULL)==0);
    CHECK(cipher2600_framebuffer_extended(NULL)==NULL);
    CHECK(cipher2600_video_height(NULL)==0);
    h=cipher2600_create();CHECK(h);
    CHECK(!cipher2600_load_rom(h,rom,sizeof rom,31));
    CHECK(!cipher2600_set_television(h,3));
    CHECK(cipher2600_set_television(h,2));
    CHECK(cipher2600_load_rom(h,rom,sizeof rom,2));
    input.color=1;input.p0_expert=1;input.fire[1]=1;
    cipher2600_set_inputs(h,&input);cipher2600_set_paddles(h,positions,buttons);
    cipher2600_set_paddles(h,NULL,NULL);
    CHECK(cipher2600_step_frame(h)>0);CHECK(cipher2600_completed_frames(h)==1);
    CHECK(cipher2600_framebuffer(h));CHECK(cipher2600_framebuffer_extended(h));
    CHECK(cipher2600_video_height(h)>0&&cipher2600_video_height(h)<=CIPHER2600_MAX_VIDEO_HEIGHT);
    CHECK(!cipher2600_cpu_jammed(h));
    cipher2600_set_paused(h,1);CHECK(cipher2600_step_frame(h)==0);
    cipher2600_set_paused(h,0);CHECK(cipher2600_step_frame(h)>0);
    CHECK(cipher2600_completed_frames(h)==2);
    CHECK(cipher2600_read_audio(h,samples,1024)<=1024);
    cipher2600_reset(h);CHECK(cipher2600_completed_frames(h)==0);
    cipher2600_destroy(h);puts("PASS: C11 ABI v1 consumer");return 0;
fail:
    cipher2600_destroy(h);return 1;
}
