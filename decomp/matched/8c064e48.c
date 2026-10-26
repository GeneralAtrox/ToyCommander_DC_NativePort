#include "tc_rt.h"

/*The SH-4 store queues:a store in the window 0xe0000000..0xe3ffffff lands in RAM and fills its bytes of queue
*(address bit 5);pref@a sends a's queue to a's RAM block:the bytes stored since,the rest from the block the*queue last held.*/
typedef struct{u32 from[2];u32 marked[2];u8 bytes[2][32];}SqQueues;static u32 sq_in(u32 a){return a-0xe0000000u<0x04000000u;}
static void sq_held(SqQueues*q,u32 b){if(sq_in(b)){q->from[(b>>5)&1u]=0x8c000000u|(b&0x00ffffe0u);q->marked[(b>>5)&1u]=0;}}
static void sq_start(SqQueues*q,u32 p){q->from[0]=0;q->from[1]=0;q->marked[0]=0;q->marked[1]=0;p&=0xffffffe0u;
if(sq_in(p)){sq_held(q,p-0x40u);sq_held(q,p-0x20u);}}static void sq_put(SqQueues*q,u32 a,u32 n,u32 v){u32 i;for(i=0;i<n;i++)if(sq_in(a+i)){
q->marked[((a+i)>>5)&1u]|=1u<<((a+i)&31u);q->bytes[((a+i)>>5)&1u][(a+i)&31u]=(u8)(v>>(8u*i));}}/*A store that also fills its bytes of queue.*/
static void sq_wr8(SqQueues*q,u32 a,u8 v){wr8(a,v);sq_put(q,a,1u,v);}static void sq_wr16(SqQueues*q,u32 a,u16 v){wr16(a,v);sq_put(q,a,2u,v);}
static void sq_wr32(SqQueues*q,u32 a,u32 v){wr32(a,v);sq_put(q,a,4u,v);}
static void sq_wrf32(SqQueues*q,u32 a,f32 v){union{u32 u;f32 f;}b;b.f=v;wrf32(a,v);sq_put(q,a,4u,b.u);}static void sq_pref(SqQueues*q,u32 a){u8 b[32];
u32 k,to,from,j;if(!sq_in(a))return;k=(a>>5)&1u;to=0x8c000000u|(a&0x00ffffe0u);from=q->from[k]?q->from[k]:to;for(j=0;j<32u;j++)
b[j]=((q->marked[k]>>j)&1u)?q->bytes[k][j]:from!=to?rd8(from+j):0;for(j=0;j<32u;j++)
if(((q->marked[k]>>j)&1u)||from!=to)wr8(to+j,b[j]);/*a's own bytes stay as they are*/q->from[k]=to;q->marked[k]=0;}static void sq_moved(SqQueues*q,u32 p,u32 r){
u32 b;if(!sq_in(p)||r<=p||r-p>0x1000u)return;for(b=p&0xffffffe0u;b<r;b+=0x20u)sq_held(q,b);}
/*The bits of a float as an integer and back(the SH-4's FPUL and register moves,fabs).*/static f32 u2f(u32 x){union{u32 u;f32 f;}v;v.u=x;return v.f;}

void fn_8c064e48(u32 param_r4,f32 param_fr4){u32 r0=0,r1=0,r2=0,r3=0,r4=0,r5=0,r6=0,r7=0,r8=0,r9=0,r10=0,r11=0,r12=0,r13=0,r14=0,r15=0,t=0,pr=0,fpul=0,fl_=0;
f32 fr0=0.0f,fr1=0.0f,fr2=0.0f,fr3=0.0f,fr4=0.0f,fr5=0.0f,fr6=0.0f,fr7=0.0f,fr8=0.0f,fr9=0.0f,fr10=0.0f;
TcArgs a={{0,0,0,0},{0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0},{0,0,0,0}};SqQueues sq;u32 sq_p=0;sq_start(&sq,sh4_r(14));r4=(u32)param_r4;r8=sh4_r(8);r9=sh4_r(9);
r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);r15=0x8cffe000u;fr4=param_fr4;pr=0x8cfff000u;
(void)r0;(void)r1;(void)r2;(void)r3;(void)r4;(void)r5;(void)r6;(void)r7;(void)r8;(void)r9;(void)r10;(void)r11;(void)r12;(void)r13;(void)r14;(void)r15;(void)t;(void)pr;(void)fpul;(void)fl_;(void)fr0;(void)fr1;(void)fr2;(void)fr3;(void)fr4;(void)fr5;(void)fr6;(void)fr7;(void)fr8;(void)fr9;(void)fr10;
r15-=4u;wr32(r15,r13);r15-=4u;wr32(r15,r12);r15-=4u;wr32(r15,r11);r15-=4u;wr32(r15,r10);r15-=4u;wr32(r15,r9);r15-=4u;wr32(r15,r8);r15-=4u;wr32(r15,pr);
r15+=0xfffffea4u;r0=0x60u;wr32(r15+20u,r4);wr32(r15,rd32(0x8c0fd670u));r1=rd32(0x8c0a84b4u);sq_wr32(&sq,r0+r15,r1);while((s32)rd32(r15+0x60u)>0){
r3=rd32(rd32(r15));if((s32)r3>0){fr3=1.0f;r0=0x10u;sq_wrf32(&sq,r0+r15,fr3);r4=0x1u;r3=rd32(r15);r5=0x00010000u;r2=rd32(r3+28u);r6=0x2000u;r1=rd32(r2);
r2=r15+92u;r10=0x4000u;r9=0x8000u;r12=0x8c0553fcu;r7=0x20000000u;r11=0x80000000u;wr32(r15+8u,r1);wr32(r15+48u,0x1u);r0=rd32(r15+8u)&0x04u;sq_wr32(&sq,r2,r0);
r0=rd32(r15+8u);r3=rd32(r15+8u);r0&=0x40u;r13=r0;r3&=0x00010000u;wr32(r15+36u,r3);r0=rd32(r15+8u);r2=rd32(r15+8u);r0&=0x08u;r2&=0x2000u;r8=r0;r0=0x58u;
wr32(r15+56u,r2);r1=rd32(r15+8u)&0x1u;sq_wr32(&sq,r0+r15,r1);r0=0x50u;r3=rd32(r15+8u)&0x8000u;sq_wr32(&sq,r0+r15,r3);wr32(r15+40u,(rd32(r15+8u)&0x4000u));
wr32(r15+60u,(rd32(r15+8u)&0x02u));r0=0x54u;r2=rd32(r15+8u)&0x80000000u;sq_wr32(&sq,r0+r15,r2);r0=0x5cu;r3=rd32(r15+8u)&0x20000000u;wr32(r15+44u,r3);
if(rd32(r15+0x5cu)==0){r0=rd32(r15+8u);t=r1==0;r0&=0x10u;r11=r0;if(!t){r4=rd32(r15);r4+=12u;
sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;
a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=fr8;a.fr[5]=fr9;a.fr[6]=fr10;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r12,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);r4=rd32(rd32(r15)+28u);
r3=rd32(r4+0x78u);r0=0x64u;sq_wr32(&sq,r0+r15,r3);r2=rd32(r4+0x7cu);r0=0x68u;sq_wr32(&sq,r0+r15,r2);r4=rd32(r4+0x70u);t=r4==0;fr3=1.0f;if(t){fr4=0.0f;}else{
r0=0x28u;fr4=rdf32(r0+r4);}fr3=fr3/fr4;r0=0x4cu;sq_wrf32(&sq,r0+r15,fr3);r4=rd32(rd32(rd32(r15)+28u)+0x70u);t=r4==0;fr3=1.0f;if(t){fr4=0.0f;}else{r0=0x2cu;
fr4=rdf32(r0+r4);}fr3=fr3/fr4;r0=0x40u;fr0=1.0f;sq_wrf32(&sq,r0+r15,fr3);fr2=rdf32(0x8c065094u);fr1=rdf32(r15+0x4cu);r0=0x70u;fr1=fr1*fr2;
sq_wrf32(&sq,r0+r15,fr1);fr3=rdf32(r15+0x40u);r0=0x74u;fr3=fr3*fr2;fr2=1.0f;sq_wrf32(&sq,r0+r15,fr3);r3=rd32(r15+0x64u);r0=0x48u;fr2=fr2/((f32)(s32)r3);
sq_wrf32(&sq,r0+r15,fr2);r3=rd32(r15+0x68u);r0=0x44u;fr0=fr0/((f32)(s32)r3);sq_wrf32(&sq,r0+r15,fr0);if(rd32(r15+0x50u)==0){r1=rd32(rd32(rd32(r15)+28u)+0x80u);
r0=0x6cu;sq_wr32(&sq,r0+r15,r1);}if(r13==0){fr4=1.0f;r5=0x120u+r15;r4=r5+8u;sq_wrf32(&sq,r5,fr4);sq_wrf32(&sq,r4,fr4);r4-=4u;sq_wrf32(&sq,r4,fr4);
}else if(rd32(r15+36u)==0){r2=rd32(rd32(r15)+28u);r1=0x120u+r15;r2+=64u;r0=rd32(r2);r3=rd32(r2+4u);sq_wr32(&sq,r1,r0);sq_wr32(&sq,r1+4u,r3);r0=rd32(r2+8u);
sq_wr32(&sq,r1+8u,r0);}if(r11==0){r0=0x18u;fr3=1.0f;sq_wrf32(&sq,r0+r15,fr3);}else if(rd32(r15+40u)==0){fr3=rdf32(rd32(rd32(r15)+28u)+0x38u);r0=0x18u;
sq_wrf32(&sq,r0+r15,fr3);}if(r8==0){r0=0x10u;fr3=1.0f;sq_wrf32(&sq,r0+r15,fr3);}else if(rd32(r15+56u)==0){fr3=rdf32(rd32(rd32(r15)+28u)+0x60u);r0=0x10u;
sq_wrf32(&sq,r0+r15,fr3);}}else if(rd32(r15+60u)==0){if(r3!=0){if(r13!=0&&rd32(r15+36u)==0){r3=rd32(rd32(r15)+28u);r1=0x120u+r15;r3+=64u;r0=rd32(r3);
r2=rd32(r3+4u);sq_wr32(&sq,r1,r0);sq_wr32(&sq,r1+4u,r2);r0=rd32(r3+8u);sq_wr32(&sq,r1+8u,r0);}if(r11==0){r0=0x18u;fr3=1.0f;sq_wrf32(&sq,r0+r15,fr3);}else{
r0=rd32(r15+40u);if(r0==0){r1=rd32(r15);fr3=rdf32(rd32(r1+28u)+0x38u);r0=0x18u;sq_wrf32(&sq,r0+r15,fr3);}}r2=rd32(rd32(r15));if((s32)r2<=(s32)r4){
wr32(r15+48u,0x0u);}else{r4=rd32(r15);r4+=12u;sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);
sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=fr8;a.fr[5]=fr9;a.fr[6]=fr10;a.rlo[0]=r0;
a.rlo[1]=r1;r0=tc_call(r12,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r14=sh4_r(14);fr4=0.0f;r5=0x114u+r15;r4=r5+8u;
sq_wrf32(&sq,r5,fr4);sq_wrf32(&sq,r4,fr4);r4-=4u;sq_wrf32(&sq,r4,fr4);if(rd32(rd32(rd32(r15)+28u)+0x70u)!=0){r1=0x2u;wr32(r15+48u,r1);}}}}else{
if(rd32(r15+0x54u)!=0){r2=rd32(r15);fr3=1.0f;r3=rd32(r2+28u);r4=0x8c0fd680u;if(rdf32(r3+0x64u)==fr3){r3=0x8u;sq_wr32(&sq,r4,r3);}else{r5=0x1bu;
sq_wr32(&sq,r4,r5);r3=rd32(rd32(r15)+28u)+64u;r1=rd32(r3);r0=rd32(r3+4u);sq_wr32(&sq,r4+4u,r1);sq_wr32(&sq,r4+8u,r0);r1=rd32(r3+8u);sq_wr32(&sq,r4+12u,r1);
r3=rd32(rd32(r15)+28u)+64u;r1=rd32(r3);r0=rd32(r3+4u);sq_wr32(&sq,r4+16u,r1);sq_wr32(&sq,r4+20u,r0);r1=rd32(r3+8u);sq_wr32(&sq,r4+24u,r1);}
fr3=rdf32(rd32(rd32(r15)+28u)+0x64u);r0=0x30u;sq_wrf32(&sq,r0+r4,fr3);fr3=rdf32(rd32(rd32(r15)+28u)+0x60u);r0=0x2cu;sq_wrf32(&sq,r0+r4,fr3);}if(r11==0){
r0=0x18u;fr3=1.0f;sq_wrf32(&sq,r0+r15,fr3);}else if(rd32(r15+40u)==0){fr3=rdf32(rd32(rd32(r15)+28u)+0x38u);r0=0x18u;sq_wrf32(&sq,r0+r15,fr3);}}}else{
r4=rd32(r15);r4+=12u;sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;
a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=fr8;a.fr[5]=fr9;a.fr[6]=fr10;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r12,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);if(r13==0){fr4=1.0f;r5=0x120u+r15;
r4=r5+8u;sq_wrf32(&sq,r5,fr4);sq_wrf32(&sq,r4,fr4);r4-=4u;sq_wrf32(&sq,r4,fr4);}else if(rd32(r15+36u)==0){r2=rd32(rd32(r15)+28u);r1=0x120u+r15;r2+=64u;
r0=rd32(r2);r3=rd32(r2+4u);sq_wr32(&sq,r1,r0);sq_wr32(&sq,r1+4u,r3);r0=rd32(r2+8u);sq_wr32(&sq,r1+8u,r0);}if(r8==0){r0=0x10u;fr3=1.0f;sq_wrf32(&sq,r0+r15,fr3);
}else if(rd32(r15+56u)==0){fr3=rdf32(rd32(rd32(r15)+28u)+0x60u);r0=0x10u;sq_wrf32(&sq,r0+r15,fr3);}}r13=rd32(rd32(r15)+4u);wr32(r15+4u,r13);do{do{
if(rd32(r15+20u)>=rd32(rd32(r15+4u)+32u)){do{if(rd32(r15+20u)<=rd32(rd32(r15+4u)+36u)){r2=rd32(r15+4u);r12=0x14u;r1=rd32(r15+20u);r3=rd32(r2+32u);r1-=r3;
r0=0x14u;sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;
a.r[3]=r7;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(0x8c067d18u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);r3=rd32(r15+4u);r11=r0;if((rd32(r3)&0x6u)==0){r1=rd32(r15)+32u;r2=rd32(r1);r3=0x12cu+r15;
r0=rd32(r1+4u);sq_wr32(&sq,r3,r2);sq_wr32(&sq,r3+4u,r0);r0=rd32(r1+12u);r2=rd32(r1+8u);sq_wr32(&sq,r3+8u,r2);sq_wr32(&sq,r3+12u,r0);r0=rd32(r1+20u);
r2=rd32(r1+16u);sq_wr32(&sq,r3+16u,r2);sq_wr32(&sq,r3+20u,r0);r0=rd32(r1+28u);r2=rd32(r1+24u);sq_wr32(&sq,r3+24u,r2);sq_wr32(&sq,r3+28u,r0);r0=rd32(r1+36u);
r2=rd32(r1+32u);sq_wr32(&sq,r3+32u,r2);sq_wr32(&sq,r3+36u,r0);r0=rd32(r1+44u);r2=rd32(r1+40u);sq_wr32(&sq,r3+40u,r2);sq_wr32(&sq,r3+44u,r0);r4=rd32(r15+4u);
r2=rd32(r4+20u);r3=0x108u+r15;r1=rd32(r4+24u);sq_wr32(&sq,r3,r2);sq_wr32(&sq,r3+4u,r1);r2=rd32(r4+28u);r0=0xfcu+r15;sq_wr32(&sq,r3+8u,r2);r3=rd32(r4+8u);
r1=0xf0u+r15;r2=rd32(r4+12u);sq_wr32(&sq,r0,r3);sq_wr32(&sq,r0+4u,r2);r3=rd32(r4+16u);sq_wr32(&sq,r0+8u,r3);r3=rd32(r4+48u);r2=rd32(r4+52u);sq_wr32(&sq,r1,r3);
sq_wr32(&sq,r1+4u,r2);r3=rd32(r4+56u);sq_wr32(&sq,r1+8u,r3);}else{r1=rd32(r15);r0=0x5cu;r4=0x12cu;r3=rd32(r1+0x5cu);r5=r1+80u;r4+=r15;sh4_set_r(11,r11);
sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;
r0=tc_call(r3,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);if(r0==0)break;r2=0x150u+r15;
r1=rd32(r2);r3=0x108u+r15;r0=rd32(r2+4u);sq_wr32(&sq,r3,r1);sq_wr32(&sq,r3+4u,r0);r1=rd32(r2+8u);sq_wr32(&sq,r3+8u,r1);r4=rd32(r15+4u);r0=0xf0u+r15;
r2=rd32(r4+8u);r3=0xfcu+r15;r1=rd32(r4+12u);sq_wr32(&sq,r3,r2);sq_wr32(&sq,r3+4u,r1);r2=rd32(r4+16u);sq_wr32(&sq,r3+8u,r2);r3=rd32(r4+48u);r2=rd32(r4+52u);
sq_wr32(&sq,r0,r3);sq_wr32(&sq,r0+4u,r2);r3=rd32(r4+56u);sq_wr32(&sq,r0+8u,r3);if((rd32(r4)&0x04u)!=0){r5=rd32(r15+4u);r3=0x108u+r15;r2=rd32(r3);r1=rd32(r3+4u);
r0=0xf0u+r15;sq_wr32(&sq,r5+20u,r2);sq_wr32(&sq,r5+24u,r1);r2=rd32(r3+8u);sq_wr32(&sq,r5+28u,r2);r3=rd32(r0);r2=rd32(r0+4u);sq_wr32(&sq,r5+48u,r3);
sq_wr32(&sq,r5+52u,r2);r3=rd32(r0+8u);sq_wr32(&sq,r5+56u,r3);r3=rd32(r5)&0xfffffffbu;sq_wr32(&sq,r5,r3);}}r0=rd32(rd32(r15+4u));if((r0&0x40u)!=0){
r6=rd32(r15+4u);r13=0x8c062d38u;r5=0x12cu+r15;r4=0xf0u;r6+=48u;r4+=r15;sh4_set_r(11,r11);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;
a.r[3]=r7;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c062d38u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);}r0=rd32(rd32(r15+4u));if((r0&0x08u)==0){fr3=(f32)(s32)r11;
fr2=rdf32(r15+0xf0u);fr0=fr3;fr4=fr3;fr3=rdf32(r15+0xfcu);r0=0xfcu;fr3=sh4_fmac(fr0,fr2,fr3);sq_wrf32(&sq,r0+r15,fr3);fr5=rdf32(0x8c065408u);
fr3=(rdf32(r15+0xf4u)*fr4)-(((rdf32(rd32(r15+4u)+0x28u)*fr4)*fr4)*fr5);fr2=rdf32(r15+0x100u);r0=0x100u;fr2=fr2+fr3;sq_wrf32(&sq,r0+r15,fr2);
fr2=sh4_fmac(fr0,rdf32(r15+0xf8u),rdf32(r15+0x104u));r0=0x104u;sq_wrf32(&sq,r0+r15,fr2);if((rd32(r15+8u)&0x00200000u)!=0){r7=rd32(r15+4u);r1=rd32(r7+36u);
r3=rd32(r7+32u);r1-=r3;r0=r12;sh4_set_r(11,r11);sq_p=sh4_r(14);a.r[0]=0;a.r[1]=r5;a.r[2]=r6;a.r[3]=0;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;
a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r12;a.rlo[1]=r1;r0=tc_call(0x8c067d18u,&a);
fr0=u2f(r0);sq_moved(&sq,sq_p,sh4_r(14));r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);r6=r0;fr3=rdf32(r7+0x10u);r6-=r11;r3=r6;r6<<=8;
fr5=rdf32(r15+0x104u);r6<<=2;fr5=fr5-fr3;fr3=rdf32(r7+0x8u);r6-=r3;r5=0xbcu+r15;fr4=rdf32(r15+0xfcu);r4=r5+4u;fr4=fr4-fr3;sq_wrf32(&sq,r5,fr4);
sq_wrf32(&sq,r4,fr5);fpul=(u32)sh4_ftrc(rdf32(r15+0xf4u));r2=fpul;r3=r2;r2<<=11;r2-=r3;r6+=r2;fpul=r6;sh4_fsca(fpul,&fr0,&fr1);r5=0xb4u+r15;r4=r5+4u;
r3=0xbcu+r15;sq_wrf32(&sq,r4,fr0);r7=0xbcu+r15;sq_wrf32(&sq,r5,fr1);r2=0xacu+r15;r4=0xb4u+r15;r1=rd32(r3);r6=r7+4u;r5=0xacu+r15;r0=rd32(r3+4u);
sq_wr32(&sq,r2,r1);sq_wr32(&sq,r2+4u,r0);fr8=rdf32(r4);r4+=4u;fr6=rdf32(r5);r5+=4u;fr5=rdf32(r4);fr4=rdf32(r5);fr2=fr5;fr3=fr8*fr6;fr2=fr2*fr4;fr5=fr5*fr6;
fr0=fr4;fr7=fr3-fr2;fr5=sh4_fmac(fr0,fr8,fr5);sq_wrf32(&sq,r7,fr7);fr4=fr5;sq_wrf32(&sq,r6,fr4);}}if(rd32(r15+44u)==0){r6=0x108u+r15;r4=0xfcu+r15;fr8=rdf32(r4);
r4+=4u;fr7=rdf32(r6);r5=r6+4u;fr9=rdf32(r4);r4+=4u;fr6=rdf32(r5);r5+=4u;fr7=fr7+fr8;fr4=rdf32(r4);fr5=rdf32(r5);fr6=fr6+fr9;fr5=fr5+fr4;sq_wrf32(&sq,r5,fr5);
r5-=4u;sq_wrf32(&sq,r5,fr6);sq_wrf32(&sq,r6,fr7);}if((rd32(r15+8u)&0x01000000u)==0){r1=0x0u;wr32(r15+12u,0x0u);}else{r1=rd32(r15+4u);r3=rd32(r1+44u);
wr32(r15+12u,r3);}r4=0x8001e000u;r3=rd32(r15+8u);r8=0x8c0fc3a8u;r9=0x8c0fc3acu;if((r3&0x8001e000u)!=0){r11=rd32(r15+4u);r0=0x20u;r10=rd32(r15+20u);
r4=rd32(r11+32u);r11=rd32(r11+36u);r10-=r4;fpul=r10;r11-=r4;fr3=(f32)(s32)fpul;fr2=(f32)(s32)r11;sq_wrf32(&sq,r0+r15,fr3);r0=0x1cu;sq_wrf32(&sq,r0+r15,fr2);
if(rd32(r15+36u)!=0){if((s32)r10>=(s32)r11){r3=rd32(rd32(r15)+28u);r2=0x120u+r15;r3+=80u;r1=rd32(r3);r0=rd32(r3+4u);sq_wr32(&sq,r2,r1);sq_wr32(&sq,r2+4u,r0);
r1=rd32(r3+8u);sq_wr32(&sq,r2+8u,r1);}else{r0=0x20u;sq_wrf32(&sq,r0+r15,fr3);r0=0x1cu;sq_wrf32(&sq,r0+r15,fr2);fr3=0.0f;r3=0x120u+r15;r12=rd32(r15+4u);
r13=rd32(r15+4u);r12+=76u;wr32(r15+52u,r3);fr2=rdf32(r15+0x1cu);t=fr2>fr3;r13+=64u;if(!t){r1=rd32(r13);r2=rd32(r13+4u);sq_wr32(&sq,r3,r1);sq_wr32(&sq,r3+4u,r2);
r1=rd32(r13+8u);sq_wr32(&sq,r3+8u,r1);}else{fr10=rdf32(r15+0x20u);wr32(r15+52u,r3);fr10=fr10/fr2;fr7=rdf32(r12);r5=r12+4u;fr8=rdf32(r13);r4=r13+4u;r6=r3+8u;
fr6=rdf32(r5);r5+=4u;fr9=rdf32(r4);r4+=4u;fr7=fr7-fr8;fr4=rdf32(r5);fr5=rdf32(r4);fr6=fr6-fr9;fr4=fr4-fr5;fr0=fr10;fr5=sh4_fmac(fr0,fr4,fr5);
fr9=sh4_fmac(fr0,fr6,fr9);fr8=sh4_fmac(fr0,fr7,fr8);sq_wrf32(&sq,r6,fr5);r6-=4u;sq_wrf32(&sq,r6,fr9);r3=rd32(r15+52u);sq_wrf32(&sq,r3,fr8);}}}r13=0x8c04f154u;
if(rd32(r15+0x54u)!=0&&rd32(r15+60u)!=0){r3=0x8c0fd680u;t=(s32)r10>=(s32)r11;sq_wr32(&sq,r8,r3);if(t){fr3=rdf32(rd32(rd32(r15)+28u)+0x5cu);sq_wrf32(&sq,r9,fr3);
}else{r12=rd32(r15);fr7=rdf32(r15+0x20u);r12=rd32(r12+28u);fr6=rdf32(r15+0x1cu);fr5=rdf32(r12+0x5cu);r0=0x4cu;fr4=rdf32(r0+r12);
sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;
a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=fr8;a.fr[5]=fr9;a.fr[6]=fr10;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r13,&a);
fr0=u2f(r0);sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);sq_wrf32(&sq,r9,fr0);}}
if(rd32(r15+56u)!=0){if((s32)r10>=(s32)r11){fr3=rdf32(rd32(rd32(r15)+28u)+0x64u);r0=0x10u;sq_wrf32(&sq,r0+r15,fr3);}else{r12=rd32(r15);fr7=rdf32(r15+0x20u);
r12=rd32(r12+28u);fr6=rdf32(r15+0x1cu);fr5=rdf32(r12+0x64u);r0=0x60u;fr4=rdf32(r0+r12);
sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;
a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=fr8;a.fr[5]=fr9;a.fr[6]=fr10;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r13,&a);
fr0=u2f(r0);sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);r0=0x10u;
sq_wrf32(&sq,r0+r15,fr0);}fr4=rdf32(0x8c065630u);if(fr4>rdf32(r15+0x10u)){fl_=1u;break;}}if(rd32(r15+40u)!=0){if((s32)r10>=(s32)r11){
fr3=rdf32(rd32(rd32(r15)+28u)+0x3cu);r0=0x18u;sq_wrf32(&sq,r0+r15,fr3);}else{r12=rd32(r15);fr7=rdf32(r15+0x20u);r12=rd32(r12+28u);fr6=rdf32(r15+0x1cu);
fr5=rdf32(r12+0x3cu);r0=0x38u;fr4=rdf32(r0+r12);sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);
sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=fr8;a.fr[5]=fr9;a.fr[6]=fr10;a.rlo[0]=r0;
a.rlo[1]=r1;r0=tc_call(r13,&a);
fr0=u2f(r0);sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);r0=0x18u;
sq_wrf32(&sq,r0+r15,fr0);}}if(rd32(r15+0x50u)!=0){r1=rd32(rd32(rd32(r15)+28u)+0x88u);if((s32)r1<=0){r12=r11;r11=r10;}else{r12=rd32(r15);r1=r10;
r12=rd32(rd32(r12+28u)+0x88u);r0=r12;sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);
a.r[0]=0;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r12;a.rlo[1]=r10;
r0=tc_call(0x8c067dc0u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);r11=r0;}if((s32)r11>=(s32)r12){r1=rd32(r15);
r2=rd32(rd32(r1+28u)+0x84u);r0=0x6cu;sq_wr32(&sq,r0+r15,r2);}else{fpul=r11;r10=rd32(rd32(r15)+28u);fr3=(f32)(s32)fpul;fpul=r12;r3=rd32(r10+0x84u);r0=0x80u;
r3+=1u;fr2=(f32)(s32)fpul;fpul=r3;r3=rd32(r10+0x80u);fr7=fr3;fr1=(f32)(s32)fpul;fpul=r3;fr6=fr2;fr0=(f32)(s32)fpul;fr5=fr1;fr4=fr0;
sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;
a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=fr8;a.fr[5]=fr9;a.fr[6]=fr10;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r13,&a);
fr0=u2f(r0);sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);fpul=(u32)sh4_ftrc(fr0);r0=0x6cu;r3=fpul;
sq_wr32(&sq,r0+r15,r3);}}}r0=0x5cu;r10=0x8c061f60u;r3=rd32(r15+0x5cu);r11=0x8c063198u;if(r3==0){t=rd32(r15+0x58u)==0;r12=0x20u;if(!t){r4=0x8c0fd678u;
fr4=rdf32(0x8c065800u);r0=0x18u;t=fr4>rdf32(r15+0x18u);r13=rd32(r4);if(!t){r4=0xe4u;r6=0x108u+r15;r4+=r15;
sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=0x8c0fd58cu;a.r[2]=r6;
a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=fr8;a.fr[5]=fr9;a.fr[6]=fr10;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r11,&a);
sq_moved(&sq,sq_p,sh4_r(14));r10=sh4_r(10);r14=sh4_r(14);r4=0xd4u;r5=0xe4u+r15;r4+=r15;sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;
a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r10,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r14=sh4_r(14);if(r0!=0){r1=rd32(r15+0x6cu);r0=0x64u;
r0=rd32(r0+r15);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;
a.rlo[1]=r1;r0=tc_call(0x8c067dc0u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r13=sh4_r(13);fr2=sh4_fmac(rdf32(r15+0x48u),((f32)(s32)r0),rdf32(r15+0x70u));sq_wrf32(&sq,r13,fr2);r1=rd32(r15+0x6cu);r0=0x68u;
r0=rd32(r0+r15);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;
a.rlo[1]=r1;r0=tc_call(0x8c067c64u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);fpul=r0;fr2=rdf32(r15+0x74u);fr0=rdf32(r15+0x44u);r0=0x4u;fr3=(f32)(s32)fpul;r4=r13+8u;
fr2=sh4_fmac(fr0,fr3,fr2);sq_wrf32(&sq,r0+r13,fr2);fr2=(rdf32(r13)+rdf32(r15+0x48u))-rdf32(r15+0x4cu);sq_wrf32(&sq,r4,fr2);fr3=rdf32(r15+0x44u);
fr2=rdf32(r13+0x4u);fr1=rdf32(r15+0x40u);r0=0x4u;fr2=(fr2+fr3)-fr1;sq_wrf32(&sq,r0+r4,fr2);r0=rd32(rd32(r15+4u));if((r0&0x10u)!=0){r5=rd32(r15+4u);
r4=rd32(r15+20u);r3=rd32(r5+32u);r4-=r3;fpul=r4;t=(s32)r4>=0;fr3=(f32)(s32)fpul;if(!t){fr3=fr3+u2f(0x4f800000u);}r3=rd32(r5);fr1=rdf32(r5+0x3cu);t=(r12&r3)==0;
fr1=fr1*fr3;fpul=(u32)sh4_ftrc(fr1);r4=fpul;if(t){wr32(r15+12u,(rd32(r15+12u)-r4));}else{r1=rd32(r15+12u)+r4;wr32(r15+12u,r1);}}r3=rd32(r15);
fr6=rdf32(r15+0x10u);fr5=rdf32(r15+0x18u);r2=rd32(r3+28u);r5=r13;r4=0xd4u;r12=0x8c0661f4u;r7=0x120u+r15;r6=rd32(r15+12u);fr4=rdf32(r2+0x74u);r4+=r15;
sh4_set_r(12,r12);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r13;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;
a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c0661f4u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r14=sh4_r(14);fl_=1u;break;}fl_=1u;break;}fl_=1u;break;}
if(rd32(r15+60u)!=0){fr4=rdf32(0x8c065928u);if(rdf32(r15+0x18u)>fr4){r0=rd32(r15+4u);r7=rd32(r15+12u);r0=rd32(r0);r6=r7;t=(r0&0x10u)==0;r5=r7;if(!t){
r13=rd32(r15+4u);r4=rd32(r15+20u);r3=rd32(r13+32u);r4-=r3;fpul=r4;t=(s32)r4>=0;fr3=(f32)(s32)fpul;if(!t){fr3=fr3+u2f(0x4f800000u);}r3=rd32(r13);
fr1=rdf32(r13+0x3cu);t=(r12&r3)==0;fr1=fr1*fr3;fpul=(u32)sh4_ftrc(fr1);r4=fpul;if(t){wr32(r15+12u,(rd32(r15+12u)-r4));}else{r1=rd32(r15+12u)+r4;
wr32(r15+12u,r1);}if((rd32(r15+8u)&0x100u)!=0){r5=rd32(r15+12u);}if((rd32(r15+8u)&0x200u)!=0){r6=rd32(r15+12u);}if((rd32(r15+8u)&0x400u)!=0){r7=rd32(r15+12u);}}
r3=rd32(r15);r13=0x8c0624b6u;r4=r15;r2=rd32(r3+28u);r3=0x2u;r1=rd32(r2+0x70u);r0=0xacu;sq_wr32(&sq,r0+r15,r1);r0=0xa8u;sq_wr32(&sq,r0+r15,r3);r4+=120u;
sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;
a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c0624b6u,&a);
sq_moved(&sq,sq_p,sh4_r(14));fr4=rdf32(r15+0x18u);r4=r15;r13=0x8c06263au;r5=r15+120u;r4+=120u;sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=0;
a.r[3]=0;a.fr[0]=fr4;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c06263au,&a);
sq_moved(&sq,sq_p,sh4_r(14));r0=rd32(rd32(r15+4u));if((r0&0x40u)!=0){r13=0x8c0613ccu;r4=r15;r4+=120u;sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;
a.r[2]=0;a.r[3]=0;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c0613ccu,&a);
sq_moved(&sq,sq_p,sh4_r(14));r4=0x12cu;r13=0x8c061664u;r4+=r15;sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=0;a.r[3]=0;a.fr[0]=0;a.fr[1]=0;
a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c061664u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r13=0x8c06141cu;r4=r15;r4+=120u;sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=0;a.r[3]=0;a.fr[0]=0;a.fr[1]=0;
a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c06141cu,&a);
sq_moved(&sq,sq_p,sh4_r(14));}r2=0x108u+r15;r13=0x8c05b410u;r1=rd32(r2);r3=0x9cu+r15;r0=rd32(r2+4u);sq_wr32(&sq,r3,r1);sq_wr32(&sq,r3+4u,r0);r1=rd32(r2+8u);
sq_wr32(&sq,r3+8u,r1);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=0;a.r[3]=0;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;
a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c05b410u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r13=0x8c05ba5au;r4=r15;r6=0x7u;r4+=120u;sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=0x0u;a.r[2]=0x7u;a.r[3]=0;a.fr[0]=0;
a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c05ba5au,&a);
sq_moved(&sq,sq_p,sh4_r(14));r14=sh4_r(14);r13=0x8c05d42cu;r4=r15;r5=0x0u;r4+=120u;sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=0x0u;a.r[2]=0;a.r[3]=0;
a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c05d42cu,&a);
sq_moved(&sq,sq_p,sh4_r(14));r13=0x8c05b41au;sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=0;a.r[2]=0;a.r[3]=0;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;
a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c05b41au,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r14=sh4_r(14);}r3=0x0u;fr3=0.0f;sq_wr32(&sq,r8,r3);
sq_wrf32(&sq,r9,fr3);fl_=1u;break;}if(rd32(r15+44u)!=0){if(rd32(r15+48u)!=0){if(rdf32(r15+0x18u)!=(1.0f)){if((rd32(r15+8u)&0x800u)==0){r4=0xfcu+r15;
r5=0x108u+r15;fr9=rdf32(r4);r4+=4u;fr7=rdf32(r5);r5+=4u;r7=0xb8u+r15;fr8=rdf32(r4);r4+=4u;fr6=rdf32(r5);r5+=4u;r6=r7+8u;fr5=rdf32(r4);fr9=fr9-fr7;
fr5=fr5-rdf32(r5);r4=0xb8u+r15;sq_wrf32(&sq,r6,fr5);sq_wrf32(&sq,r7,fr9);fr6=rdf32(r4);r4+=4u;r6=0xb8u+r15;fr7=rdf32(r15+0x18u);fr5=rdf32(r4);r4+=4u;r5=r6+8u;
fr6=fr6*fr7;fr4=rdf32(r4)*fr7;r4=0xb8u+r15;r2=0x108u+r15;sq_wrf32(&sq,r5,fr4);r3=0xfcu+r15;sq_wrf32(&sq,r6,fr6);r1=rd32(r2);r6=0xfcu+r15;r0=rd32(r2+4u);
sq_wr32(&sq,r3,r1);sq_wr32(&sq,r3+4u,r0);r1=rd32(r2+8u);sq_wr32(&sq,r3+8u,r1);fr5=rdf32(r6);r5=r6+4u;fr8=rdf32(r4);r4+=4u;fr6=rdf32(r5);r5+=4u;fr9=rdf32(r4);
r4+=4u;fr5=fr5+fr8;fr7=rdf32(r5);fr4=rdf32(r4);fr6=fr6+fr9;fr7=fr7+fr4;sq_wrf32(&sq,r5,fr7);r5-=4u;sq_wrf32(&sq,r5,fr6);sq_wrf32(&sq,r6,fr5);}else{r4=0xfcu+r15;
r5=0x108u+r15;fr9=rdf32(r4);r4+=4u;fr7=rdf32(r5);r5+=4u;r7=0xb8u+r15;fr8=rdf32(r4);r4+=4u;fr6=rdf32(r5);r5+=4u;r6=r7+8u;fr5=rdf32(r4);fr9=fr9-fr7;fr4=rdf32(r5);
fr2=1.0f;fr5=fr5-fr4;r4=0xb8u+r15;sq_wrf32(&sq,r6,fr5);sq_wrf32(&sq,r7,fr9);fr3=rdf32(r15+0x18u);fr1=rdf32(0x8c065a24u);r6=0xb8u+r15;fr7=((fr2-fr3))*fr1;
fr6=rdf32(r4);r4+=4u;r5=r6+8u;fr5=rdf32(r4);r4+=4u;fr6=fr6*fr7;fr4=rdf32(r4)*fr7;r4=0xb8u+r15;sq_wrf32(&sq,r5,fr4);sq_wrf32(&sq,r6,fr6);fr8=rdf32(r4);r4+=4u;
r6=0x108u+r15;fr6=rdf32(r6);r5=r6+4u;fr9=rdf32(r4);r4+=4u;fr7=rdf32(r5);r5+=4u;fr6=fr6+fr8;fr5=rdf32(r5)+rdf32(r4);r4=0xb8u+r15;sq_wrf32(&sq,r5,fr5);
sq_wrf32(&sq,r6,fr6);r6=0xfcu+r15;fr8=rdf32(r4);r4+=4u;fr7=rdf32(r6);r5=r6+4u;fr9=rdf32(r4);r4+=4u;fr6=rdf32(r5);r5+=4u;fr7=fr7-fr8;fr4=rdf32(r4);fr5=rdf32(r5);
fr6=fr6-fr9;fr5=fr5-fr4;sq_wrf32(&sq,r5,fr5);r5-=4u;sq_wrf32(&sq,r5,fr6);sq_wrf32(&sq,r6,fr7);}}r13=0x8c061498u;
sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=0x8c0fd58cu;a.r[1]=r5;a.r[2]=r6;
a.r[3]=r7;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c061498u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r4=0xe4u;r13=0x8c061bbcu;r5=0x108u+r15;r4+=r15;sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=0;
a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c061bbcu,&a);
sq_moved(&sq,sq_p,sh4_r(14));r10=sh4_r(10);r14=sh4_r(14);r4=0xd4u;r5=0xe4u+r15;r4+=r15;sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;
a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r10,&a);
sq_moved(&sq,sq_p,sh4_r(14));r13=sh4_r(13);r14=sh4_r(14);r4=0xe4u;r5=0xfcu+r15;r4+=r15;sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;
a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r13,&a);
sq_moved(&sq,sq_p,sh4_r(14));r10=sh4_r(10);r14=sh4_r(14);r4=0xc4u;r5=0xe4u+r15;r4+=r15;sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;
a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r10,&a);
sq_moved(&sq,sq_p,sh4_r(14));r14=sh4_r(14);if(rd32(r15+48u)!=0x2u){r13=0x8c0a899cu;r0=0x10u;r4=0xd4u;r2=rd32(0x8c0a899cu);r5=0x120u+r15;fr4=rdf32(r15+0x10u);
r4+=r15;sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;
a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r2,&a);
sq_moved(&sq,sq_p,sh4_r(14));r13=sh4_r(13);r14=sh4_r(14);r0=0x10u;r4=0xc4u;r3=rd32(r13);r5=0x120u+r15;fr4=rdf32(r15+0x10u);r4+=r15;sq_p=sh4_r(14);a.r[0]=r4;
a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r3,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r14=sh4_r(14);fl_=1u;break;}r2=rd32(r15+4u);r1=rd32(r15+20u);
r3=rd32(r2+32u);r1-=r3;fpul=r1;t=(s32)r1>=0;fr3=(f32)(s32)fpul;if(!t){fr3=fr3+u2f(0x4f800000u);}r3=rd32(r15);r0=0xbcu;r2=rd32(r3+28u);r13=0x8c0a89a0u;
r1=rd32(r2+16u);fpul=r1;r7=0x114u+r15;fr2=(f32)(s32)fpul;r4=0xd4u;r5=0xbcu+r15;r6=0x120u+r15;fr3=fr3/fr2;sq_wrf32(&sq,r0+r15,fr3);r0=0xb4u;
sq_wrf32(&sq,r0+r15,fr3);r0=0xb8u;fr3=0.0f;sq_wrf32(&sq,r0+r15,fr3);r0=0xc0u;fr3=1.0f;sq_wrf32(&sq,r0+r15,fr3);r0=0x10u;r3=rd32(0x8c0a89a0u);
fr4=rdf32(r15+0x10u);r4+=r15;sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;
a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r3,&a);
sq_moved(&sq,sq_p,sh4_r(14));r13=sh4_r(13);r14=sh4_r(14);r0=0x10u;r7=0x114u+r15;r3=rd32(r13);r6=0x120u+r15;fr4=rdf32(r15+0x10u);r5=0xb4u+r15;r4=0xc4u;r4+=r15;
sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;
r0=tc_call(r3,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r14=sh4_r(14);fl_=1u;break;}fl_=1u;break;}fl_=1u;break;}r4=0xe4u;
r6=0x108u+r15;r4+=r15;sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;
a.r[1]=0x8c0fd58cu;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=fr8;a.fr[5]=fr9;a.fr[6]=fr10;a.rlo[0]=r0;a.rlo[1]=r1;
r0=tc_call(r11,&a);
sq_moved(&sq,sq_p,sh4_r(14));r10=sh4_r(10);r14=sh4_r(14);r4=0xd4u;r5=0xe4u+r15;r4+=r15;sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;
a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r10,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r14=sh4_r(14);if(r0!=0){r4=0x8c0fc3b0u;r11=0x120u+r15;
fr4=rdf32(r15+0x10u);r12=0x8c075768u;r13=0xd4u+r15;sq_wrf32(&sq,r4,fr4);r4=r13;sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r13;
a.r[1]=r11;a.r[2]=r6;a.r[3]=r7;a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c075768u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);r0=0x4u;fr3=rdf32(r13+0x4u)+(1.0f);sq_wrf32(&sq,r0+r13,fr3);r4=r13;
sq_p=sh4_r(14);a.r[0]=r13;a.r[1]=r11;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;
r0=tc_call(r12,&a);
sq_moved(&sq,sq_p,sh4_r(14));r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);r0=0x4u;fr2=1.0f;fr3=rdf32(r13+0x4u)-fr2;sq_wrf32(&sq,r0+r13,fr3);r0=0x8u;
fr3=rdf32(r13+0x8u)+fr2;sq_wrf32(&sq,r0+r13,fr3);r4=r13;sq_p=sh4_r(14);a.r[0]=r13;a.r[1]=r11;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;
a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;r0=tc_call(r12,&a);
sq_moved(&sq,sq_p,sh4_r(14));r11=sh4_r(11);r12=sh4_r(12);r13=sh4_r(13);r14=sh4_r(14);r0=0x4u;fr3=rdf32(r13+0x4u)+(1.0f);sq_wrf32(&sq,r0+r13,fr3);r4=r13;
sq_p=sh4_r(14);a.r[0]=r13;a.r[1]=r11;a.r[2]=r6;a.r[3]=r7;a.fr[0]=fr4;a.fr[1]=fr5;a.fr[2]=fr6;a.fr[3]=fr7;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=r0;a.rlo[1]=r1;
r0=tc_call(r12,&a);
sq_moved(&sq,sq_p,sh4_r(14));r8=sh4_r(8);r9=sh4_r(9);r10=sh4_r(10);r11=sh4_r(11);r12=sh4_r(12);r14=sh4_r(14);r5=0xf0000000u;r4=r14-32u;sq_wr32(&sq,r4,r5);
sq_pref(&sq,r4);fl_=1u;break;}fl_=1u;break;}}while(0);if(fl_!=1u){r2=rd32(r15+4u);r3=0x0u;sq_wr32(&sq,r2,r3);r3=rd32(rd32(r15));if(r3!=0){
if(rd32(rd32(r15)+4u)==rd32(r15+4u)){r3=rd32(r15+4u);r1=rd32(r15);r2=rd32(r3+4u);sq_wr32(&sq,r1+4u,r2);r13=rd32(rd32(r15)+4u);}else{r2=rd32(rd32(r15+4u)+4u);
sq_wr32(&sq,r13+4u,r2);}}r3=rd32(r15);r2=rd32(r3)-1u;sq_wr32(&sq,r3,r2);break;}fl_=0u;}r13=rd32(r15+4u);}while(0);r2=rd32(rd32(r15+4u)+4u);t=r2==0;
wr32(r15+4u,r2);}while(!t);if(rd32(r15+44u)!=0){if(rd32(r15+48u)!=0x1u){if(rd32(r15+48u)==0x2u){r13=0x8c07086cu;
sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;
a.fr[0]=fr4;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c07086cu,&a);
sq_moved(&sq,sq_p,sh4_r(14));r13=sh4_r(13);r14=sh4_r(14);}}else{r13=0x8c070244u;
sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);sq_p=sh4_r(14);a.r[0]=r4;a.r[1]=r5;a.r[2]=r6;a.r[3]=r7;
a.fr[0]=0;a.fr[1]=0;a.fr[2]=0;a.fr[3]=0;a.fr[4]=0;a.fr[5]=0;a.fr[6]=0;a.rlo[0]=0;a.rlo[1]=0;r0=tc_call(0x8c070244u,&a);
sq_moved(&sq,sq_p,sh4_r(14));r13=sh4_r(13);r14=sh4_r(14);}}}r2=rd32(r15+0x60u);r0=0x60u;r2-=1u;sq_wr32(&sq,r0+r15,r2);wr32(r15,(rd32(r15)+96u));}r15+=0x15cu;
pr=rd32(r15);r15+=4u;r8=rd32(r15);r15+=4u;r9=rd32(r15);r15+=4u;r10=rd32(r15);r15+=4u;r11=rd32(r15);r15+=4u;r12=rd32(r15);r15+=4u;r13=rd32(r15);r15+=4u;
sh4_set_r(8,r8);sh4_set_r(9,r9);sh4_set_r(10,r10);sh4_set_r(11,r11);sh4_set_r(12,r12);sh4_set_r(13,r13);return;}
