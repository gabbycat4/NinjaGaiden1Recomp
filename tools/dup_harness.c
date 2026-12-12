/* dup_harness.c (Dec 12, from bird_harness.c) - drawn distance of double-listed sprites vs the game; formerly: drawn X of one palette's sprites per picture (mean of pieces at line 60+),
 * to see a character jump or stall through pose changes. Same stubs as glide_harness.c.
 *   gcc -std=c11 -O1 -w -I nesrecomp/runner/cyc -I recomp-ui/src -I src tools/dup_harness.c -o ~/dh -lm
 *   ~/dh OAM SCROLL */
/* glide_harness.c - runs src/ng1_extras.c's smooth motion on a recorded piece
 * (no window) and measures what the 240 Hz pictures would show.
 *   gcc -std=c11 -O1 -w -I nesrecomp/runner/cyc -I recomp-ui/src -I src tools/glide_harness.c -o ~/gh -lm
 *   ~/gh SEG.oam SEG.scroll [lag 0/1] [v]
 * SEG.* from tools/segment_logs.py (build-play/diagnostics/measure/).
 * Prints, for the item tiles $ED-$FB (they stand still in the world): how far
 * they wobble against the scenery between pictures (reversals = back-and-forth
 * moves of more than 0.1 px). With "v": one line per picture with the
 * scenery's position and step (starts and stops). CHR is stubbed solid. */
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static uint8_t H_oam[256]; static int H_x, H_y, H_pf;   /* H_pf: playfield band present */
#include "cyc_host_extras.h"
#include "cyc_core.h"
#include "cyc_render.h"
const uint8_t *cyc_render_oam(void){return H_oam;}
uint8_t cyc_render_line_mask(int y){(void)y;return 0x1e;}
bool cyc_render_line_sprite16(int y){(void)y;return true;}
uint16_t cyc_render_line_sprite_table(int y){(void)y;return 0;}
uint16_t cyc_render_line_bg_table(int y){(void)y;return 0x1000;}
/* HUD: lines 0-55 at (0,8); playfield from line 56 at (H_x,H_y) */
int cyc_render_line_scroll_x(int y){return y<56?0:H_x;}
int cyc_render_line_scroll_y(int y){return y<56?8+y:(H_y+(y-56))%480;}
uint8_t cyc_render_chr(uint16_t a){(void)a;return 0xFF;}
uint32_t cyc_render_color(int i){return (uint32_t)i;}
uint8_t cyc_render_palette(int e){(void)e;return 0;}
void cyc_render_capture_background(bool e){(void)e;}
bool cyc_render_background(uint32_t *o){(void)o;return false;}
const uint32_t *cyc_render_present(int *w,int *h){*w=*h=0;return NULL;}
const uint8_t *cyc_frame_bg_opaque(void){static uint8_t z[256*240];return z;}
#include "ng1_extras.c"


/* split_harness.c (Dec 12) - built from glide_harness.c's stubs: counts the
 * pictures where two touching sprites of one palette (pieces of one
 * character) are drawn with different glide offsets ("split"), and how often
 * the status-bar sprites (y 31 and 38, x fixed) move off their spot.
 *   gcc -std=c11 -O1 -w -I nesrecomp/runner/cyc -I recomp-ui/src -I src tools/split_harness.c -o ~/sh -lm
 *   ~/sh OAM SCROLL [v] */
int main(int argc,char**argv){
  /* dup mode: pairs of same tile+attr sprites within 2 px (the game's double-listed hawk):
     how far apart they are drawn compared with the game's own distance */
  FILE*fo=fopen(argv[1],"r"),*fs=fopen(argv[2],"r");
  char lo[4096],ls[1024];
  s_present_rate=240; s_glide=1; s_shots=1; s_lag_enable=1;
  long pairs=0, wider=0; double extra=0, maxe=0; long hist[6]={0};
  while(fgets(lo,sizeof lo,fo)){
    if(lo[0]=='#')continue;
    long f; char*p=lo; f=strtol(p,&p,10);
    for(int i=0;i<64;i++){unsigned v=(unsigned)strtoul(p,&p,16);H_oam[i*4]=v>>24;H_oam[i*4+1]=(v>>16)&255;H_oam[i*4+2]=(v>>8)&255;H_oam[i*4+3]=v&255;}
    long sf=-1; int hud=0;
    while(sf<f && fgets(ls,sizeof ls,fs)){
      if(ls[0]=='#')continue;
      char b0[64]="",b1[64]=""; int nb=0;
      if(sscanf(ls,"%ld %*d %*d %d %63s %63s",&sf,&nb,b0,b1)>=3){
        hud = strcmp(b0,"0:0,8")==0; int x,y;
        if(hud && sscanf(b1,"56:%d,%d",&x,&y)==2){H_x=x;H_y=y;} else if(hud){H_x=0;H_y=64;}
      }
    }
    s_frame=f;
    if(!hud){ smooth_reset(); continue; }
    bands_frame(); glide_frame(s_nband>0, s_cam_dx, s_cam_dy); memcpy(s_snap_oam,H_oam,256);
    for(int ph=0;ph<4;ph++){
      for(int a=0;a<64;a++){const uint8_t*oa=H_oam+a*4; if(oa[0]>=0xEF||oa[0]<60)continue;
        for(int b=a+1;b<64;b++){const uint8_t*ob=H_oam+b*4; if(ob[0]>=0xEF)continue;
          if(oa[1]!=ob[1]||oa[2]!=ob[2]||abs(oa[3]-ob[3])>2||abs(oa[0]-ob[0])>2) continue;
          double ga,gya,gb,gyb; sprite_glide_offset(a,ph/4.0,&ga,&gya); sprite_glide_offset(b,ph/4.0,&gb,&gyb);
          double game=fabs((double)oa[3]-ob[3])+fabs((double)oa[0]-ob[0]);
          double drawn=fabs(oa[3]+ga-ob[3]-gb)+fabs(oa[0]+gya-ob[0]-gyb);
          double e=drawn-game; pairs++; if(e>0.25){wider++; extra+=e; if(e>maxe)maxe=e;}
          int k=e<=0.25?0:e<=1?1:e<=2?2:e<=4?3:e<=8?4:5; hist[k]++;
          if(getenv("BH_V")&&e>2&&ph==0) printf("  %ld t%02x a%02x (%d,%d)/(%d,%d) game %.0f drawn %.2f ok%d%d gx %+.2f %+.2f\n",f,oa[1],oa[2],oa[3],oa[0],ob[3],ob[0],game,drawn,s_gl_ok[a],s_gl_ok[b],ga,gb);
        }
      }
    }
  }
  printf("double-listed pairs (pictures): %ld; drawn further apart than the game by >0.25 px: %ld (mean extra %.2f, max %.2f)\n",pairs,wider,wider?extra/wider:0,maxe);
  printf("extra distance: <=0.25 %ld | <=1 %ld | <=2 %ld | <=4 %ld | <=8 %ld | more %ld\n",hist[0],hist[1],hist[2],hist[3],hist[4],hist[5]);
  return 0;
}
