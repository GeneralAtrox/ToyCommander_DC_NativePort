# Lockstep watch list for Toy Commander: the state compared every frame between the port and Flycast
# (DecompPipeline port/tools/lockstep.py; runtime/lockstep.c and tools/lockstep_emu.lua read it).
# One item per line: name words address [flags]. The address is hex; * reads a pointer there, +X/-X move by hex X;
# EMU|PORT gives the port its own address (@rand: the C library's generator state, which the port keeps in the kit).
# Flags: label (the frame label: the game's copy of the SDK timer), key (the scene: frames pair again where it
# changes), frames (the game's frame counter, g_frameCount: game frames per sample), emu (the emulator's only),
# the game clock's words (ms: g_clockMs, msrem: its remainder, step: g_frameTicks, gametime, paused: the pause
# count), which split the time of samples that ran several frames or a load,
# pad (the controller record that drives the port), time (clock words), ptr (pointer words: compared null or not),
# f (float words).
# Words the game rewrites within a frame (g_world, the scratch g_cameraTransform, g_entityCamProj: each menu panel
# sets its own) are not watched: the hardware is sampled at the vertical blank, inside the frame's draw on the
# console but after it in the port, so they read apart. The worlds are watched where they live (g_levelWorld,
# g_sharedWorld) and the camera as viewport 0 keeps it.
label        1  8c0fc0e8              label time
scene        3  8c0a5e54              key
clock_pause  1  8c0a76b4              paused time
clock_last   1  8c0a76b8              time
clock_win    1  8c0a76bc              time
clock_ms     1  8c0a76c0              ms time
game_time    1  8c0a76c4              gametime time
frame_ms     1  8c0a76c8              step time
frame_step   1  8c0a76cc              f time
clock_fps    1  8c0a76d0              time
timer_rem    1  8c0fc0e0              msrem time
frames       1  8c0a76d4              frames time
rng          1  8c0af748|@rand
pad_raw      13 8c116544              emu pad
rtc          2  a0710000              emu io rtc
pad0         12 8c0fd7c8
vp0_cam      12 8c0d5a88              f
cam_ent      2  8c0a5e60*+64
cam_body     12 8c0a5e60*+108*        f
lw_count  1  8c0c73d8+a4
lw_vars   32 8c0c73d8+16c*
lw00_state  2  8c0c73d8+1c8*+0*+64
lw00_id     1  8c0c73d8+1c8*+0*+84
lw00_motion 2  8c0c73d8+1c8*+0*+254
lw00_mpc    1  8c0c73d8+1c8*+0*+260
lw00_body   12 8c0c73d8+1c8*+0*+108*        f
lw01_state  2  8c0c73d8+1c8*+4*+64
lw01_id     1  8c0c73d8+1c8*+4*+84
lw01_motion 2  8c0c73d8+1c8*+4*+254
lw01_mpc    1  8c0c73d8+1c8*+4*+260
lw01_body   12 8c0c73d8+1c8*+4*+108*        f
lw02_state  2  8c0c73d8+1c8*+8*+64
lw02_id     1  8c0c73d8+1c8*+8*+84
lw02_motion 2  8c0c73d8+1c8*+8*+254
lw02_mpc    1  8c0c73d8+1c8*+8*+260
lw02_body   12 8c0c73d8+1c8*+8*+108*        f
lw03_state  2  8c0c73d8+1c8*+c*+64
lw03_id     1  8c0c73d8+1c8*+c*+84
lw03_motion 2  8c0c73d8+1c8*+c*+254
lw03_mpc    1  8c0c73d8+1c8*+c*+260
lw03_body   12 8c0c73d8+1c8*+c*+108*        f
lw04_state  2  8c0c73d8+1c8*+10*+64
lw04_id     1  8c0c73d8+1c8*+10*+84
lw04_motion 2  8c0c73d8+1c8*+10*+254
lw04_mpc    1  8c0c73d8+1c8*+10*+260
lw04_body   12 8c0c73d8+1c8*+10*+108*        f
lw05_state  2  8c0c73d8+1c8*+14*+64
lw05_id     1  8c0c73d8+1c8*+14*+84
lw05_motion 2  8c0c73d8+1c8*+14*+254
lw05_mpc    1  8c0c73d8+1c8*+14*+260
lw05_body   12 8c0c73d8+1c8*+14*+108*        f
lw06_state  2  8c0c73d8+1c8*+18*+64
lw06_id     1  8c0c73d8+1c8*+18*+84
lw06_motion 2  8c0c73d8+1c8*+18*+254
lw06_mpc    1  8c0c73d8+1c8*+18*+260
lw06_body   12 8c0c73d8+1c8*+18*+108*        f
lw07_state  2  8c0c73d8+1c8*+1c*+64
lw07_id     1  8c0c73d8+1c8*+1c*+84
lw07_motion 2  8c0c73d8+1c8*+1c*+254
lw07_mpc    1  8c0c73d8+1c8*+1c*+260
lw07_body   12 8c0c73d8+1c8*+1c*+108*        f
lw08_state  2  8c0c73d8+1c8*+20*+64
lw08_id     1  8c0c73d8+1c8*+20*+84
lw08_motion 2  8c0c73d8+1c8*+20*+254
lw08_mpc    1  8c0c73d8+1c8*+20*+260
lw08_body   12 8c0c73d8+1c8*+20*+108*        f
lw09_state  2  8c0c73d8+1c8*+24*+64
lw09_id     1  8c0c73d8+1c8*+24*+84
lw09_motion 2  8c0c73d8+1c8*+24*+254
lw09_mpc    1  8c0c73d8+1c8*+24*+260
lw09_body   12 8c0c73d8+1c8*+24*+108*        f
lw10_state  2  8c0c73d8+1c8*+28*+64
lw10_id     1  8c0c73d8+1c8*+28*+84
lw10_motion 2  8c0c73d8+1c8*+28*+254
lw10_mpc    1  8c0c73d8+1c8*+28*+260
lw10_body   12 8c0c73d8+1c8*+28*+108*        f
lw11_state  2  8c0c73d8+1c8*+2c*+64
lw11_id     1  8c0c73d8+1c8*+2c*+84
lw11_motion 2  8c0c73d8+1c8*+2c*+254
lw11_mpc    1  8c0c73d8+1c8*+2c*+260
lw11_body   12 8c0c73d8+1c8*+2c*+108*        f
lw12_state  2  8c0c73d8+1c8*+30*+64
lw12_id     1  8c0c73d8+1c8*+30*+84
lw12_motion 2  8c0c73d8+1c8*+30*+254
lw12_mpc    1  8c0c73d8+1c8*+30*+260
lw12_body   12 8c0c73d8+1c8*+30*+108*        f
lw13_state  2  8c0c73d8+1c8*+34*+64
lw13_id     1  8c0c73d8+1c8*+34*+84
lw13_motion 2  8c0c73d8+1c8*+34*+254
lw13_mpc    1  8c0c73d8+1c8*+34*+260
lw13_body   12 8c0c73d8+1c8*+34*+108*        f
lw14_state  2  8c0c73d8+1c8*+38*+64
lw14_id     1  8c0c73d8+1c8*+38*+84
lw14_motion 2  8c0c73d8+1c8*+38*+254
lw14_mpc    1  8c0c73d8+1c8*+38*+260
lw14_body   12 8c0c73d8+1c8*+38*+108*        f
lw15_state  2  8c0c73d8+1c8*+3c*+64
lw15_id     1  8c0c73d8+1c8*+3c*+84
lw15_motion 2  8c0c73d8+1c8*+3c*+254
lw15_mpc    1  8c0c73d8+1c8*+3c*+260
lw15_body   12 8c0c73d8+1c8*+3c*+108*        f
lw16_state  2  8c0c73d8+1c8*+40*+64
lw16_id     1  8c0c73d8+1c8*+40*+84
lw16_motion 2  8c0c73d8+1c8*+40*+254
lw16_mpc    1  8c0c73d8+1c8*+40*+260
lw16_body   12 8c0c73d8+1c8*+40*+108*        f
lw17_state  2  8c0c73d8+1c8*+44*+64
lw17_id     1  8c0c73d8+1c8*+44*+84
lw17_motion 2  8c0c73d8+1c8*+44*+254
lw17_mpc    1  8c0c73d8+1c8*+44*+260
lw17_body   12 8c0c73d8+1c8*+44*+108*        f
lw18_state  2  8c0c73d8+1c8*+48*+64
lw18_id     1  8c0c73d8+1c8*+48*+84
lw18_motion 2  8c0c73d8+1c8*+48*+254
lw18_mpc    1  8c0c73d8+1c8*+48*+260
lw18_body   12 8c0c73d8+1c8*+48*+108*        f
lw19_state  2  8c0c73d8+1c8*+4c*+64
lw19_id     1  8c0c73d8+1c8*+4c*+84
lw19_motion 2  8c0c73d8+1c8*+4c*+254
lw19_mpc    1  8c0c73d8+1c8*+4c*+260
lw19_body   12 8c0c73d8+1c8*+4c*+108*        f
lw20_state  2  8c0c73d8+1c8*+50*+64
lw20_id     1  8c0c73d8+1c8*+50*+84
lw20_motion 2  8c0c73d8+1c8*+50*+254
lw20_mpc    1  8c0c73d8+1c8*+50*+260
lw20_body   12 8c0c73d8+1c8*+50*+108*        f
lw21_state  2  8c0c73d8+1c8*+54*+64
lw21_id     1  8c0c73d8+1c8*+54*+84
lw21_motion 2  8c0c73d8+1c8*+54*+254
lw21_mpc    1  8c0c73d8+1c8*+54*+260
lw21_body   12 8c0c73d8+1c8*+54*+108*        f
lw22_state  2  8c0c73d8+1c8*+58*+64
lw22_id     1  8c0c73d8+1c8*+58*+84
lw22_motion 2  8c0c73d8+1c8*+58*+254
lw22_mpc    1  8c0c73d8+1c8*+58*+260
lw22_body   12 8c0c73d8+1c8*+58*+108*        f
lw23_state  2  8c0c73d8+1c8*+5c*+64
lw23_id     1  8c0c73d8+1c8*+5c*+84
lw23_motion 2  8c0c73d8+1c8*+5c*+254
lw23_mpc    1  8c0c73d8+1c8*+5c*+260
lw23_body   12 8c0c73d8+1c8*+5c*+108*        f
lw24_state  2  8c0c73d8+1c8*+60*+64
lw24_id     1  8c0c73d8+1c8*+60*+84
lw24_motion 2  8c0c73d8+1c8*+60*+254
lw24_mpc    1  8c0c73d8+1c8*+60*+260
lw24_body   12 8c0c73d8+1c8*+60*+108*        f
lw25_state  2  8c0c73d8+1c8*+64*+64
lw25_id     1  8c0c73d8+1c8*+64*+84
lw25_motion 2  8c0c73d8+1c8*+64*+254
lw25_mpc    1  8c0c73d8+1c8*+64*+260
lw25_body   12 8c0c73d8+1c8*+64*+108*        f
lw26_state  2  8c0c73d8+1c8*+68*+64
lw26_id     1  8c0c73d8+1c8*+68*+84
lw26_motion 2  8c0c73d8+1c8*+68*+254
lw26_mpc    1  8c0c73d8+1c8*+68*+260
lw26_body   12 8c0c73d8+1c8*+68*+108*        f
lw27_state  2  8c0c73d8+1c8*+6c*+64
lw27_id     1  8c0c73d8+1c8*+6c*+84
lw27_motion 2  8c0c73d8+1c8*+6c*+254
lw27_mpc    1  8c0c73d8+1c8*+6c*+260
lw27_body   12 8c0c73d8+1c8*+6c*+108*        f
lw28_state  2  8c0c73d8+1c8*+70*+64
lw28_id     1  8c0c73d8+1c8*+70*+84
lw28_motion 2  8c0c73d8+1c8*+70*+254
lw28_mpc    1  8c0c73d8+1c8*+70*+260
lw28_body   12 8c0c73d8+1c8*+70*+108*        f
lw29_state  2  8c0c73d8+1c8*+74*+64
lw29_id     1  8c0c73d8+1c8*+74*+84
lw29_motion 2  8c0c73d8+1c8*+74*+254
lw29_mpc    1  8c0c73d8+1c8*+74*+260
lw29_body   12 8c0c73d8+1c8*+74*+108*        f
lw30_state  2  8c0c73d8+1c8*+78*+64
lw30_id     1  8c0c73d8+1c8*+78*+84
lw30_motion 2  8c0c73d8+1c8*+78*+254
lw30_mpc    1  8c0c73d8+1c8*+78*+260
lw30_body   12 8c0c73d8+1c8*+78*+108*        f
lw31_state  2  8c0c73d8+1c8*+7c*+64
lw31_id     1  8c0c73d8+1c8*+7c*+84
lw31_motion 2  8c0c73d8+1c8*+7c*+254
lw31_mpc    1  8c0c73d8+1c8*+7c*+260
lw31_body   12 8c0c73d8+1c8*+7c*+108*        f
lw32_state  2  8c0c73d8+1c8*+80*+64
lw32_id     1  8c0c73d8+1c8*+80*+84
lw32_motion 2  8c0c73d8+1c8*+80*+254
lw32_mpc    1  8c0c73d8+1c8*+80*+260
lw32_body   12 8c0c73d8+1c8*+80*+108*        f
lw33_state  2  8c0c73d8+1c8*+84*+64
lw33_id     1  8c0c73d8+1c8*+84*+84
lw33_motion 2  8c0c73d8+1c8*+84*+254
lw33_mpc    1  8c0c73d8+1c8*+84*+260
lw33_body   12 8c0c73d8+1c8*+84*+108*        f
lw34_state  2  8c0c73d8+1c8*+88*+64
lw34_id     1  8c0c73d8+1c8*+88*+84
lw34_motion 2  8c0c73d8+1c8*+88*+254
lw34_mpc    1  8c0c73d8+1c8*+88*+260
lw34_body   12 8c0c73d8+1c8*+88*+108*        f
lw35_state  2  8c0c73d8+1c8*+8c*+64
lw35_id     1  8c0c73d8+1c8*+8c*+84
lw35_motion 2  8c0c73d8+1c8*+8c*+254
lw35_mpc    1  8c0c73d8+1c8*+8c*+260
lw35_body   12 8c0c73d8+1c8*+8c*+108*        f
lw36_state  2  8c0c73d8+1c8*+90*+64
lw36_id     1  8c0c73d8+1c8*+90*+84
lw36_motion 2  8c0c73d8+1c8*+90*+254
lw36_mpc    1  8c0c73d8+1c8*+90*+260
lw36_body   12 8c0c73d8+1c8*+90*+108*        f
lw37_state  2  8c0c73d8+1c8*+94*+64
lw37_id     1  8c0c73d8+1c8*+94*+84
lw37_motion 2  8c0c73d8+1c8*+94*+254
lw37_mpc    1  8c0c73d8+1c8*+94*+260
lw37_body   12 8c0c73d8+1c8*+94*+108*        f
lw38_state  2  8c0c73d8+1c8*+98*+64
lw38_id     1  8c0c73d8+1c8*+98*+84
lw38_motion 2  8c0c73d8+1c8*+98*+254
lw38_mpc    1  8c0c73d8+1c8*+98*+260
lw38_body   12 8c0c73d8+1c8*+98*+108*        f
lw39_state  2  8c0c73d8+1c8*+9c*+64
lw39_id     1  8c0c73d8+1c8*+9c*+84
lw39_motion 2  8c0c73d8+1c8*+9c*+254
lw39_mpc    1  8c0c73d8+1c8*+9c*+260
lw39_body   12 8c0c73d8+1c8*+9c*+108*        f
lw40_state  2  8c0c73d8+1c8*+a0*+64
lw40_id     1  8c0c73d8+1c8*+a0*+84
lw40_motion 2  8c0c73d8+1c8*+a0*+254
lw40_mpc    1  8c0c73d8+1c8*+a0*+260
lw40_body   12 8c0c73d8+1c8*+a0*+108*        f
lw41_state  2  8c0c73d8+1c8*+a4*+64
lw41_id     1  8c0c73d8+1c8*+a4*+84
lw41_motion 2  8c0c73d8+1c8*+a4*+254
lw41_mpc    1  8c0c73d8+1c8*+a4*+260
lw41_body   12 8c0c73d8+1c8*+a4*+108*        f
lw42_state  2  8c0c73d8+1c8*+a8*+64
lw42_id     1  8c0c73d8+1c8*+a8*+84
lw42_motion 2  8c0c73d8+1c8*+a8*+254
lw42_mpc    1  8c0c73d8+1c8*+a8*+260
lw42_body   12 8c0c73d8+1c8*+a8*+108*        f
lw43_state  2  8c0c73d8+1c8*+ac*+64
lw43_id     1  8c0c73d8+1c8*+ac*+84
lw43_motion 2  8c0c73d8+1c8*+ac*+254
lw43_mpc    1  8c0c73d8+1c8*+ac*+260
lw43_body   12 8c0c73d8+1c8*+ac*+108*        f
lw44_state  2  8c0c73d8+1c8*+b0*+64
lw44_id     1  8c0c73d8+1c8*+b0*+84
lw44_motion 2  8c0c73d8+1c8*+b0*+254
lw44_mpc    1  8c0c73d8+1c8*+b0*+260
lw44_body   12 8c0c73d8+1c8*+b0*+108*        f
lw45_state  2  8c0c73d8+1c8*+b4*+64
lw45_id     1  8c0c73d8+1c8*+b4*+84
lw45_motion 2  8c0c73d8+1c8*+b4*+254
lw45_mpc    1  8c0c73d8+1c8*+b4*+260
lw45_body   12 8c0c73d8+1c8*+b4*+108*        f
lw46_state  2  8c0c73d8+1c8*+b8*+64
lw46_id     1  8c0c73d8+1c8*+b8*+84
lw46_motion 2  8c0c73d8+1c8*+b8*+254
lw46_mpc    1  8c0c73d8+1c8*+b8*+260
lw46_body   12 8c0c73d8+1c8*+b8*+108*        f
lw47_state  2  8c0c73d8+1c8*+bc*+64
lw47_id     1  8c0c73d8+1c8*+bc*+84
lw47_motion 2  8c0c73d8+1c8*+bc*+254
lw47_mpc    1  8c0c73d8+1c8*+bc*+260
lw47_body   12 8c0c73d8+1c8*+bc*+108*        f
sw_count  1  8c0c763c+a4
sw_vars   32 8c0c763c+16c*
sw00_state  2  8c0c763c+1c8*+0*+64
sw00_id     1  8c0c763c+1c8*+0*+84
sw00_motion 2  8c0c763c+1c8*+0*+254
sw00_mpc    1  8c0c763c+1c8*+0*+260
sw00_body   12 8c0c763c+1c8*+0*+108*        f
sw01_state  2  8c0c763c+1c8*+4*+64
sw01_id     1  8c0c763c+1c8*+4*+84
sw01_motion 2  8c0c763c+1c8*+4*+254
sw01_mpc    1  8c0c763c+1c8*+4*+260
sw01_body   12 8c0c763c+1c8*+4*+108*        f
sw02_state  2  8c0c763c+1c8*+8*+64
sw02_id     1  8c0c763c+1c8*+8*+84
sw02_motion 2  8c0c763c+1c8*+8*+254
sw02_mpc    1  8c0c763c+1c8*+8*+260
sw02_body   12 8c0c763c+1c8*+8*+108*        f
sw03_state  2  8c0c763c+1c8*+c*+64
sw03_id     1  8c0c763c+1c8*+c*+84
sw03_motion 2  8c0c763c+1c8*+c*+254
sw03_mpc    1  8c0c763c+1c8*+c*+260
sw03_body   12 8c0c763c+1c8*+c*+108*        f
sw04_state  2  8c0c763c+1c8*+10*+64
sw04_id     1  8c0c763c+1c8*+10*+84
sw04_motion 2  8c0c763c+1c8*+10*+254
sw04_mpc    1  8c0c763c+1c8*+10*+260
sw04_body   12 8c0c763c+1c8*+10*+108*        f
sw05_state  2  8c0c763c+1c8*+14*+64
sw05_id     1  8c0c763c+1c8*+14*+84
sw05_motion 2  8c0c763c+1c8*+14*+254
sw05_mpc    1  8c0c763c+1c8*+14*+260
sw05_body   12 8c0c763c+1c8*+14*+108*        f
sw06_state  2  8c0c763c+1c8*+18*+64
sw06_id     1  8c0c763c+1c8*+18*+84
sw06_motion 2  8c0c763c+1c8*+18*+254
sw06_mpc    1  8c0c763c+1c8*+18*+260
sw06_body   12 8c0c763c+1c8*+18*+108*        f
sw07_state  2  8c0c763c+1c8*+1c*+64
sw07_id     1  8c0c763c+1c8*+1c*+84
sw07_motion 2  8c0c763c+1c8*+1c*+254
sw07_mpc    1  8c0c763c+1c8*+1c*+260
sw07_body   12 8c0c763c+1c8*+1c*+108*        f
sw08_state  2  8c0c763c+1c8*+20*+64
sw08_id     1  8c0c763c+1c8*+20*+84
sw08_motion 2  8c0c763c+1c8*+20*+254
sw08_mpc    1  8c0c763c+1c8*+20*+260
sw08_body   12 8c0c763c+1c8*+20*+108*        f
sw09_state  2  8c0c763c+1c8*+24*+64
sw09_id     1  8c0c763c+1c8*+24*+84
sw09_motion 2  8c0c763c+1c8*+24*+254
sw09_mpc    1  8c0c763c+1c8*+24*+260
sw09_body   12 8c0c763c+1c8*+24*+108*        f
sw10_state  2  8c0c763c+1c8*+28*+64
sw10_id     1  8c0c763c+1c8*+28*+84
sw10_motion 2  8c0c763c+1c8*+28*+254
sw10_mpc    1  8c0c763c+1c8*+28*+260
sw10_body   12 8c0c763c+1c8*+28*+108*        f
sw11_state  2  8c0c763c+1c8*+2c*+64
sw11_id     1  8c0c763c+1c8*+2c*+84
sw11_motion 2  8c0c763c+1c8*+2c*+254
sw11_mpc    1  8c0c763c+1c8*+2c*+260
sw11_body   12 8c0c763c+1c8*+2c*+108*        f
sw12_state  2  8c0c763c+1c8*+30*+64
sw12_id     1  8c0c763c+1c8*+30*+84
sw12_motion 2  8c0c763c+1c8*+30*+254
sw12_mpc    1  8c0c763c+1c8*+30*+260
sw12_body   12 8c0c763c+1c8*+30*+108*        f
sw13_state  2  8c0c763c+1c8*+34*+64
sw13_id     1  8c0c763c+1c8*+34*+84
sw13_motion 2  8c0c763c+1c8*+34*+254
sw13_mpc    1  8c0c763c+1c8*+34*+260
sw13_body   12 8c0c763c+1c8*+34*+108*        f
sw14_state  2  8c0c763c+1c8*+38*+64
sw14_id     1  8c0c763c+1c8*+38*+84
sw14_motion 2  8c0c763c+1c8*+38*+254
sw14_mpc    1  8c0c763c+1c8*+38*+260
sw14_body   12 8c0c763c+1c8*+38*+108*        f
sw15_state  2  8c0c763c+1c8*+3c*+64
sw15_id     1  8c0c763c+1c8*+3c*+84
sw15_motion 2  8c0c763c+1c8*+3c*+254
sw15_mpc    1  8c0c763c+1c8*+3c*+260
sw15_body   12 8c0c763c+1c8*+3c*+108*        f
