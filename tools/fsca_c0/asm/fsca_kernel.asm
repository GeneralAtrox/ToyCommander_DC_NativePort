; fsca_kernel.asm: the fsca_c0 scoring kernel in x64 AVX2 assembly (MASM, Windows x64 ABI).
;
;   void fsca_score_asm(const Seg *seg, long long c0, long long *sc, int *scratch);
;
; Scores one C0 candidate against one segment's 4096 angles: the same 24 scores as score_cand in fsca_c0.c, bit for
; bit. Eight angles per step, in 32-bit lanes. The harness's precompute checks the bounds that make this exact:
;   o = c0 + r in [2^8, 2^31), and |e| < 2^22 for every output, so e = 256*o - x fits a dword (as 256*o - (x mod 2^32)),
;   |e| fits a float exactly (MAXULP is max(|e| * 2^(34-px)) in floats), and the per-lane dword sums cannot overflow.
; Three passes per candidate, one per output (o, RN(o), RZ(o)): 8 accumulators each plus temporaries fill the 16 ymm
; registers. Pass 0 also rounds o to 24 bits and parks RN/RZ in the caller's scratch (2 x 4096 dwords) for passes 1-2.

OFF_R     equ 0          ; int   r[4096]      the datapath with C0 = 0
OFF_XL    equ 16384      ; int   xl[4096]     low 32 bits of the true sine x (units 2^-34)
OFF_SCALE equ 32768      ; float scale[4096]  2^(34 - px)
OFF_DRN   equ 49152      ; short drn[4096]    RN24(x) - x
OFF_DRZ   equ 57344      ; short drz[4096]    RZ24(x) - x
OFF_THR   equ 65536      ; short thr[4096]    2^(px - 23)
N_PER     equ 4096

_RDATA SEGMENT READ ALIGN(32) 'CONST'
MASK_LO8  dd 8 dup(0FFFFFF00h)
BIAS150   dd 8 dup(150)
ZEROS     dd 8 dup(0)
_RDATA ENDS

; o in ymm8 -> the 8 metrics accumulated into ymm0..ymm7 (ymm9..ymm13 scratch). rcx = seg, rax = angle index.
METRICS MACRO
    vpslld      ymm9, ymm8, 8
    vpsubd      ymm9, ymm9, ymmword ptr [rcx + rax*4 + OFF_XL]      ; e
    vpabsd      ymm10, ymm9                                         ; |e|
    vpmaxsd     ymm0, ymm0, ymm10                                   ; MAXABS
    vcvtdq2ps   ymm11, ymm10
    vmulps      ymm11, ymm11, ymmword ptr [rcx + rax*4 + OFF_SCALE]
    vmaxps      ymm1, ymm1, ymm11                                   ; MAXULP
    vpmuldq     ymm11, ymm9, ymm9
    vpsrlq      ymm12, ymm9, 32
    vpmuldq     ymm12, ymm12, ymm12
    vpaddq      ymm2, ymm2, ymm11
    vpaddq      ymm2, ymm2, ymm12                                   ; SSE
    vpaddd      ymm3, ymm3, ymm10                                   ; SUMABS
    vpaddd      ymm4, ymm4, ymm9                                    ; BIAS
    vpmovsxwd   ymm11, xmmword ptr [rcx + rax*2 + OFF_DRN]
    vpcmpeqd    ymm11, ymm11, ymm9
    vpaddd      ymm5, ymm5, ymm11                                   ; NCR_RN (negative count)
    vpmovsxwd   ymm12, xmmword ptr [rcx + rax*2 + OFF_DRZ]
    vpcmpeqd    ymm12, ymm12, ymm9
    vpaddd      ymm6, ymm6, ymm12                                   ; NCR_RZ
    vpmovsxwd   ymm13, xmmword ptr [rcx + rax*2 + OFF_THR]
    vpcmpgtd    ymm13, ymm13, ymm10
    vpaddd      ymm7, ymm7, ymm13                                   ; NFAITH
ENDM

ZERO_ACC MACRO
    vpxor       ymm0, ymm0, ymm0
    vpxor       ymm1, ymm1, ymm1
    vpxor       ymm2, ymm2, ymm2
    vpxor       ymm3, ymm3, ymm3
    vpxor       ymm4, ymm4, ymm4
    vpxor       ymm5, ymm5, ymm5
    vpxor       ymm6, ymm6, ymm6
    vpxor       ymm7, ymm7, ymm7
ENDM

; Sum of 8 signed dwords as a qword into [r8 + off]; leaves the sum in r10.
HSUMD MACRO yacc, xacc, off
    vpmovsxdq   ymm9, xacc
    vextracti128 xmm10, yacc, 1
    vpmovsxdq   ymm10, xmm10
    vpaddq      ymm9, ymm9, ymm10
    vextracti128 xmm10, ymm9, 1
    vpaddq      xmm9, xmm9, xmm10
    vpshufd     xmm10, xmm9, 4Eh
    vpaddq      xmm9, xmm9, xmm10
    vmovq       r10, xmm9
    mov         qword ptr [r8 + off], r10
ENDM

; The 8 accumulators -> sc[base/8 + 0..7] as qwords.
REDUCE MACRO base
    vextracti128 xmm9, ymm0, 1                                      ; MAXABS
    vpmaxsd     xmm9, xmm9, xmm0
    vpshufd     xmm10, xmm9, 4Eh
    vpmaxsd     xmm9, xmm9, xmm10
    vpshufd     xmm10, xmm9, 0B1h
    vpmaxsd     xmm9, xmm9, xmm10
    vmovd       r10d, xmm9
    mov         qword ptr [r8 + base + 0], r10
    vextractf128 xmm9, ymm1, 1                                      ; MAXULP
    vmaxps      xmm9, xmm9, xmm1
    vpermilps   xmm10, xmm9, 4Eh
    vmaxps      xmm9, xmm9, xmm10
    vpermilps   xmm10, xmm9, 0B1h
    vmaxps      xmm9, xmm9, xmm10
    vcvttss2si  r10, xmm9
    mov         qword ptr [r8 + base + 8], r10
    vextracti128 xmm9, ymm2, 1                                      ; SSE
    vpaddq      xmm9, xmm9, xmm2
    vpshufd     xmm10, xmm9, 4Eh
    vpaddq      xmm9, xmm9, xmm10
    vmovq       r10, xmm9
    mov         qword ptr [r8 + base + 16], r10
    HSUMD       ymm3, xmm3, base + 24                               ; SUMABS
    HSUMD       ymm4, xmm4, base + 32                               ; BIAS, then |BIAS|
    mov         r11, r10
    neg         r11
    cmovs       r11, r10
    mov         qword ptr [r8 + base + 32], r11
    HSUMD       ymm5, xmm5, base + 40                               ; NCR_RN
    HSUMD       ymm6, xmm6, base + 48                               ; NCR_RZ
    HSUMD       ymm7, xmm7, base + 56                               ; NFAITH
ENDM

_TEXT SEGMENT

fsca_score_asm PROC FRAME
    sub         rsp, 168
    .allocstack 168
    vmovdqa     xmmword ptr [rsp + 0], xmm6
    .savexmm128 xmm6, 0
    vmovdqa     xmmword ptr [rsp + 16], xmm7
    .savexmm128 xmm7, 16
    vmovdqa     xmmword ptr [rsp + 32], xmm8
    .savexmm128 xmm8, 32
    vmovdqa     xmmword ptr [rsp + 48], xmm9
    .savexmm128 xmm9, 48
    vmovdqa     xmmword ptr [rsp + 64], xmm10
    .savexmm128 xmm10, 64
    vmovdqa     xmmword ptr [rsp + 80], xmm11
    .savexmm128 xmm11, 80
    vmovdqa     xmmword ptr [rsp + 96], xmm12
    .savexmm128 xmm12, 96
    vmovdqa     xmmword ptr [rsp + 112], xmm13
    .savexmm128 xmm13, 112
    vmovdqa     xmmword ptr [rsp + 128], xmm14
    .savexmm128 xmm14, 128
    vmovdqa     xmmword ptr [rsp + 144], xmm15
    .savexmm128 xmm15, 144
    .endprolog

    vmovd       xmm14, edx
    vpbroadcastd ymm14, xmm14                                       ; c0 in every lane
    vpcmpeqd    ymm15, ymm15, ymm15
    vpsrld      ymm15, ymm15, 31                                    ; 1 in every lane

    ; ---- pass 0: o = c0 + r; RN/RZ to scratch; metrics of o ----
    ZERO_ACC
    xor         eax, eax
pass0:
    vpaddd      ymm8, ymm14, ymmword ptr [rcx + rax*4 + OFF_R]      ; o
    vpand       ymm9, ymm8, ymmword ptr [MASK_LO8]                  ; exact as a float, same top bit as o
    vcvtdq2ps   ymm9, ymm9
    vpsrld      ymm9, ymm9, 23
    vpsubd      ymm9, ymm9, ymmword ptr [BIAS150]                   ; ilog2(o) - 23
    vpmaxsd     ymm9, ymm9, ymmword ptr [ZEROS]                     ; sh
    vpsrlvd     ymm10, ymm8, ymm9                                   ; q
    vpsllvd     ymm11, ymm10, ymm9                                  ; RZ
    vmovdqa     ymmword ptr [r9 + rax*4 + 16384], ymm11
    vpsubd      ymm11, ymm8, ymm11                                  ; rem
    vpsllvd     ymm12, ymm15, ymm9
    vpsrld      ymm12, ymm12, 1
    vpmaxsd     ymm12, ymm12, ymm15                                 ; half (1 when sh = 0)
    vpcmpeqd    ymm13, ymm11, ymm12
    vpcmpgtd    ymm11, ymm11, ymm12
    vpslld      ymm12, ymm10, 31
    vpsrad      ymm12, ymm12, 31                                    ; q odd
    vpand       ymm12, ymm12, ymm13
    vpor        ymm11, ymm11, ymm12                                 ; round up (-1)
    vpsubd      ymm10, ymm10, ymm11
    vpsllvd     ymm10, ymm10, ymm9                                  ; RN
    vmovdqa     ymmword ptr [r9 + rax*4], ymm10
    METRICS
    add         rax, 8
    cmp         rax, N_PER
    jb          pass0
    REDUCE      0

    ; ---- pass 1: RN(o) ----
    ZERO_ACC
    xor         eax, eax
pass1:
    vmovdqa     ymm8, ymmword ptr [r9 + rax*4]
    METRICS
    add         rax, 8
    cmp         rax, N_PER
    jb          pass1
    REDUCE      64

    ; ---- pass 2: RZ(o) ----
    ZERO_ACC
    xor         eax, eax
pass2:
    vmovdqa     ymm8, ymmword ptr [r9 + rax*4 + 16384]
    METRICS
    add         rax, 8
    cmp         rax, N_PER
    jb          pass2
    REDUCE      128

    vzeroupper
    vmovdqa     xmm6, xmmword ptr [rsp + 0]
    vmovdqa     xmm7, xmmword ptr [rsp + 16]
    vmovdqa     xmm8, xmmword ptr [rsp + 32]
    vmovdqa     xmm9, xmmword ptr [rsp + 48]
    vmovdqa     xmm10, xmmword ptr [rsp + 64]
    vmovdqa     xmm11, xmmword ptr [rsp + 80]
    vmovdqa     xmm12, xmmword ptr [rsp + 96]
    vmovdqa     xmm13, xmmword ptr [rsp + 112]
    vmovdqa     xmm14, xmmword ptr [rsp + 128]
    vmovdqa     xmm15, xmmword ptr [rsp + 144]
    add         rsp, 168
    ret
fsca_score_asm ENDP

_TEXT ENDS
END
