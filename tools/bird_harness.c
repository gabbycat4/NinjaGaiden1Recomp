/* bird_harness.c (Dec 12) - drawn X of one palette's sprites per picture (mean of pieces at line 60+),
 * to see a character jump or stall through pose changes. Same stubs as glide_harness.c.
 *   gcc -std=c11 -O1 -w -I nesrecomp/runner/cyc -I recomp-ui/src -I src tools/bird_harness.c -o ~/bh -lm
 *   ~/bh OAM SCROLL FIRST_FRAME LAST_FRAME PALETTE */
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
static double s_dist_sum; static long s_dist_n, s_d2, s_d4;
int main(int argc,char**argv){
  /* per picture: mean glide offset (drawn - game) of one palette's pieces at line 60+, and its change */
  FILE*fo=fopen(argv[1],"r"),*fs=fopen(argv[2],"r"); long f0=atol(argv[3]), f1=atol(argv[4]); int pal=atoi(argv[5]);
  int verbose=argc>6;
  char lo[4096],ls[1024];
  s_present_rate=240; s_glide=1; s_shots=1; s_lag_enable=1;
  double pgx=0,pgy=0; int have=0; long pics=0,jx=0,jy=0; double sum=0;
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
    if(!hud){ smooth_reset(); have=0; continue; }
    bands_frame(); glide_frame(s_nband>0, s_cam_dx, s_cam_dy); memcpy(s_snap_oam,H_oam,256);
    if(f<f0||f>f1) continue;
    for(int ph=0;ph<4;ph++){
      double gxs=0,gys=0,ownd=0; int n=0, ok=0; int t0=-1;
      for(int sl=0;sl<64;sl++){const uint8_t*o=H_oam+sl*4; if(o[0]>=0xEF||(o[2]&3)!=pal||o[0]<60)continue;
        double gx,gy; sprite_glide_offset(sl,ph/4.0,&gx,&gy); gxs+=gx; gys+=gy; ownd+=hypot(gx-band_offset(s_cam_band,ph/4.0), gy-band_offset_y(s_cam_band,ph/4.0)); n++; ok+=s_gl_ok[sl]; if(t0<0)t0=o[1];}
      if(!n){ have=0; continue; }
      double gx=gxs/n, gy=gys/n; { double d=ownd/n; static double dsum; static long dn, d2, d4; dsum+=d; dn++; if(d>2)d2++; if(d>4)d4++; s_dist_sum=dsum; s_dist_n=dn; s_d2=d2; s_d4=d4; }
      if(have){ double dx=fabs(gx-pgx), dy=fabs(gy-pgy); pics++; sum+=dx+dy; if(dx>1)jx++; if(dy>1)jy++;
        if(verbose) printf("%ld.%d cam%+d t%02x n%d ok%d  offset x %+.2f y %+.2f  change %+.2f %+.2f\n",f,ph,s_cam_dx,t0,n,ok,gx,gy,gx-pgx,gy-pgy); }
      pgx=gx; pgy=gy; have=1;
    }
  }
  printf("distance from the game's spot (vs scenery): mean %.2f px, pictures over 2 px %ld, over 4 px %ld of %ld\n", s_dist_n?s_dist_sum/s_dist_n:0, s_d2, s_d4, s_dist_n);
  printf("pictures %ld: offset jumps > 1 px: sideways %ld, up/down %ld; mean change %.3f px\n",pics,jx,jy,pics?sum/pics:0);
  return 0;
}
