#pragma once
// В CHRV новая DLL обслуживает оба адреса. У старой DLL остаётся только #FF.
extern bool tc_dual;
extern bool tc_on;
void tc_init();                      // after the ini is read
void tc_write(int a0, unsigned char v);
unsigned char tc_read();
void tc_frame();                     // end of frame: run the card up to now, PSG writes -> ay[1] / ay[0]

// RP-GS of the card from trinity_gs.dll (Trinity firmware/rp-gs/test/emu.bat): GSType=TRIN in [SOUND] - ports #BB / #B3
// go to it instead of the built-in GS. Sector gate disk - trinity_sd.img next to Unreal.exe. No sound yet
void tgs_init();                     // after the ini is read; no DLL - GSType falls back to NONE
u8 tgs_in(u8 port);
void tgs_out(u8 port, u8 v);
void tgs_reset();
