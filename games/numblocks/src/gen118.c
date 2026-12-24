/* Experimental bounded 3D cave-density sampler.
 * Kept separate from gen.c until signed-Y chunk storage is implemented.
 * Prototype only; not a bit-exact Mojang 1.18 noise-router port. */
#include <stdint.h>
#include <math.h>
static uint32_t mix32(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);}
static uint32_t h3(int x,int y,int z,uint32_t s){uint32_t h=s^mix32((uint32_t)x+0x9e3779b9u);h=(h<<13)|(h>>19);h^=mix32((uint32_t)y+0x85ebca6bu);h=(h<<11)|(h>>21);return mix32(h^mix32((uint32_t)z+0xc2b2ae35u));}
static float n3(int x,int y,int z,uint32_t s){return (float)(h3(x,y,z,s)&0xffffffu)*(2.0f/16777215.0f)-1.0f;}
static float sm(float t){return t*t*(3.0f-2.0f*t);}
static float lp(float a,float b,float t){return a+(b-a)*t;}
static float v3(float x,float y,float z,int k,uint32_t s){int a=(int)floorf(x/k),b=(int)floorf(y/k),c=(int)floorf(z/k);float u=sm(x/k-a),v=sm(y/k-b),w=sm(z/k-c);float p=lp(n3(a,b,c,s),n3(a+1,b,c,s),u),q=lp(n3(a,b+1,c,s),n3(a+1,b+1,c,s),u),r=lp(n3(a,b,c+1,s),n3(a+1,b,c+1,s),u),t=lp(n3(a,b+1,c+1,s),n3(a+1,b+1,c+1,s),u);return lp(lp(p,q,v),lp(r,t,v),w);}
float gen118_cave_mask(int x,int y,int z,uint32_t seed){if(y < -60 || y > 300)return 0.0f;float cheese=v3(x,y,z,34,seed^0x51ed270bu),detail=v3(x,y,z,11,seed^0x68bc21ebu),a=v3(x,y,z,19,seed^0x02e5be93u),b=v3(x+173,y-61,z+97,19,seed^0x967a889bu);float chamber=0.62f-cheese+detail*0.16f,tunnel=1.0f-(fabsf(a)+fabsf(b))-0.42f,vertical=fmaxf(0.25f,1.0f-fabsf((y+16.0f)/96.0f)),d=fmaxf(chamber,tunnel*0.72f)*vertical;return d>0.0f?d:0.0f;}
