#include "Cipher2600/CAPI.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define CAP CIPHER2600_MAX_AUDIO_PENDING
#define CHECK(c) do{++checks;if(!(c)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#c);goto fail;}}while(0)
int main(void){
 unsigned checks=0;Cipher2600_Handle *a=cipher2600_create(),*b=cipher2600_create();
 static int16_t expected[CAP],out[CAP],tmp[4096];
 size_t start=0,used=0;uint8_t rom[4096];
 /* A continuously running tone; the frame watchdog advances emulated time. */
 const uint8_t program[]={0xa9,4,0x85,0x15,0xa9,3,0x85,0x17,0xa9,15,0x85,0x19,0x4c,0x0c,0xf0};
 memset(rom,0xea,sizeof rom);memcpy(rom,program,sizeof program);rom[0xffc]=0;rom[0xffd]=0xf0;
 CHECK(a&&b);CHECK(cipher2600_load_rom(a,rom,sizeof rom,2));CHECK(cipher2600_load_rom(b,rom,sizeof rom,2));
 for(unsigned frame=0;frame<110;++frame){
   CHECK(cipher2600_step_frame(a)==cipher2600_step_frame(b));
   size_t n=cipher2600_read_audio(b,tmp,4096);CHECK(n>0&&n<4096);
   for(size_t i=0;i<n;++i){if(used==CAP){start=(start+1)%CAP;--used;}expected[(start+used)%CAP]=tmp[i];++used;}
   if(frame%3==0){int16_t sample;CHECK(cipher2600_read_audio(a,&sample,1)==1);CHECK(sample==expected[start]);start=(start+1)%CAP;--used;}
   CHECK(cipher2600_audio_pending(a)==used);CHECK(used<=CAP);
 }
 CHECK(used>=CAP-1);CHECK(!cipher2600_load_rom(a,rom,123,2));CHECK(cipher2600_audio_pending(a)==used);
 cipher2600_set_paused(a,1);CHECK(cipher2600_step_frame(a)==0);CHECK(cipher2600_audio_pending(a)==used);
 CHECK(cipher2600_read_audio(a,out,0)==0);CHECK(cipher2600_read_audio(a,NULL,1)==0);
 CHECK(cipher2600_read_audio(a,out,CAP)==used);for(size_t i=0;i<used;++i)CHECK(out[i]==expected[(start+i)%CAP]);
 CHECK(cipher2600_audio_pending(a)==0);cipher2600_set_paused(a,0);CHECK(cipher2600_step_frame(a)>0);CHECK(cipher2600_audio_pending(a)>0);
 cipher2600_reset(a);CHECK(cipher2600_audio_pending(a)==0);CHECK(cipher2600_step_frame(a)>0);CHECK(cipher2600_load_rom(a,rom,sizeof rom,2));CHECK(cipher2600_audio_pending(a)==0);
 cipher2600_destroy(a);cipher2600_destroy(b);printf("PASS %u audio FIFO assertions\n",checks);return 0;
fail:cipher2600_destroy(a);cipher2600_destroy(b);return 1;
}
