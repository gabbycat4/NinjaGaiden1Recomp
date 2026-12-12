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
  if(argc<3){fprintf(stderr,"usage: sh OAM SCROLL [v]\n");return 2;}
  FILE*fo=fopen(argv[1],"r"),*fs=fopen(argv[2],"r"); if(!fo||!fs){perror("open");return 1;}
  int verbose=argc>3;
  char lo[4096],ls[1024];
  s_present_rate=240; s_glide=1; s_shots=1; s_lag_enable=1;
  long pics=0, split=0, splittop=0, hudpics=0, hudmoved=0;
  while(fgets(lo,sizeof lo,fo)){
    if(lo[0]=='#')continue;
    long f; char*p=lo; f=strtol(p,&p,10);
    for(int i=0;i<64;i++){unsigned v=(unsigned)strtoul(p,&p,16);H_oam[i*4]=v>>24;H_oam[i*4+1]=(v>>16)&255;H_oam[i*4+2]=(v>>8)&255;H_oam[i*4+3]=v&255;}
    long sf=-1; int hud=0;
    while(sf<f && fgets(ls,sizeof ls,fs)){
      if(ls[0]=='#')continue;
      char b0[64]="",b1[64]=""; int nb=0;
      if(sscanf(ls,"%ld %*d %*d %d %63s %63s",&sf,&nb,b0,b1)>=3){
        hud = strcmp(b0,"0:0,8")==0;
        int x,y;
        if(hud && sscanf(b1,"56:%d,%d",&x,&y)==2){H_x=x;H_y=y;}
        else if(hud){H_x=0;H_y=64;}
      }
    }
    if(!hud){ smooth_reset(); continue; }
    bands_frame(); glide_frame(s_nband>0, s_cam_dx, s_cam_dy); memcpy(s_snap_oam,H_oam,256);
    for(int ph=0; ph<4; ++ph){
      double phase=ph/4.0, gx[64], gy[64];
      for(int sl=0;sl<64;sl++){ gx[sl]=gy[sl]=0; if(H_oam[sl*4]<0xEF) sprite_glide_offset(sl,phase,&gx[sl],&gy[sl]); }
      for(int a=0;a<64;a++){ const uint8_t*oa=H_oam+a*4; if(oa[0]>=0xEF)continue;
        if((oa[0]==31||oa[0]==38) && (oa[1]==0x7C||oa[1]==0x00)){ ++hudpics; if(fabs(gx[a])>0.01||fabs(gy[a])>0.01){ ++hudmoved; if(getenv("SH_HUD")&&ph==0){ printf("  icon %ld t%02x y%d x%d gx%+.2f hud%d near:",f,oa[1],oa[0],oa[3],gx[a],s_hud_spr[a]); for(int c=0;c<64;c++){const uint8_t*oc=H_oam+c*4; if(c!=a&&oc[0]<0xEF&&touching(oa,oc,16)) printf(" [t%02x p%d y%d x%d]",oc[1],oc[2]&3,oc[0],oc[3]);} printf("\n");} } }
        for(int b=a+1;b<64;b++){ const uint8_t*ob=H_oam+b*4; if(ob[0]>=0xEF)continue;
          if(((oa[2]^ob[2])&3) || !touching(oa,ob,16)) continue;
          ++pics;
          if(fabs(gx[a]-gx[b])>0.01||fabs(gy[a]-gy[b])>0.01){
            ++split; bool top=(oa[0]+9<56)!=(ob[0]+9<56); splittop+=top;
            if(verbose&&top&&ph==0) printf("  split %ld pal%d t%02x y%d x%d gx%+.2f gy%+.2f | t%02x y%d x%d gx%+.2f gy%+.2f ok%d%d\n",f,oa[2]&3,oa[1],oa[0],oa[3],gx[a],gy[a],ob[1],ob[0],ob[3],gx[b],gy[b],s_gl_ok[a],s_gl_ok[b]);
          }
        }
      }
    }
  }
  printf("touching same-palette pairs (picture x pair): %ld, drawn split: %ld, of which across the status-bar line: %ld\n",pics,split,splittop);
  printf("status-bar sprites: pictures %ld, moved off their spot %ld\n",hudpics,hudmoved);
  return 0;
}
