// fury: what the VGA, BIOS and console code reads of the machines the lite build does
// not have: the PC-98, DOS/V and J-3100 text, and the ATI, Tseng and Paradise cards.
// The state is at rest (off, zero) and never changes: IS_PC98_ARCH and IS_DOSV are
// false at compile time (include/dosbox.h, include/dos_inc.h).

#include "dosbox.h"
#include "dos_inc.h"
#include "jfont.h"
#include "mem.h"
#include "setup.h"
#include "vga.h"
#include "pc98_cg.h"
#include "pc98_dac.h"
#include "pc98_gdc.h"

PC98_GDC_state::PC98_GDC_state() {}
struct PC98_GDC_state pc98_gdc[2];
egc_quad pc98_gdc_tiles;
uint8_t pc98_gdc_modereg = 0, pc98_gdc_vramop = 0;
uint8_t GDC_display_plane_pending = 0, GDC_display_plane_wait_for_vsync = 0;
uint8_t a1_font_char_offset = 0;
uint16_t a1_font_load_addr = 0;
bool enable_pc98_16color = false, enable_pc98_188usermod = false, enable_pc98_256color = false;
bool enable_pc98_256color_planar = false, enable_pc98_egc = false, enable_pc98_grcg = false;
bool gdc_5mhz_mode = false, gdc_5mhz_mode_initial = false, pc98_256kb_boundary = false;
uint8_t pc98_egc_access = 0, pc98_egc_compare_lead = 0, pc98_egc_fgc = 0, pc98_egc_lead_plane = 0;
uint8_t pc98_egc_lightsource = 0, pc98_egc_mask[2], pc98_egc_maskef[2], pc98_egc_srcmask[2];
uint8_t pc98_egc_regload = 0, pc98_egc_rop = 0xF0, pc98_egc_shiftinput = 0;
uint8_t pc98_egc_shift_destbit = 0, pc98_egc_shift_srcbit = 0;
uint16_t pc98_egc_shift_length = 0xF;
bool pc98_egc_shift_descend = false;
uint8_t pc98_pal_digital[8];
uint32_t pc98_text_palette[8];
void PC98_show_cursor(bool) {}

// ---- DOS/V and J-3100 (int_dosv.cpp) ----------------------------------------

bool del_flag = true;
uint8_t jfont_sbcs_16[256 * 16];
static uint8_t no_glyph[72];
static uint8_t true_video_mode;
uint8_t GetTrueVideoMode() { return true_video_mode; }
void SetTrueVideoMode(uint8_t mode) { true_video_mode = mode; }
bool DOSV_CheckCJKVideoMode() { return false; }
uint16_t DOSV_GetFontHandlerOffset(enum DOSV_FONT) { return 0; }
void DOSV_OffCursor() {}
uint8_t* GetDbcs14Font(Bitu, bool& is14) { is14 = false; return no_glyph; }
uint8_t* GetDbcsFont(Bitu) { return no_glyph; }
uint8_t* GetSbcsFont(Bitu) { return no_glyph; }
uint8_t* GetSbcs19Font(Bitu) { return no_glyph; }
uint16_t GetGaijiSeg() { return 0; }
uint16_t GetTextSeg() { return 0; }
uint8_t GetKanjiAttr() { return 0; }
void INT8_J3() {}
uint16_t J3_GetMachineCode() { return 0; }
bool J3_IsCga4Dcga() { return false; }
bool J3_IsJapanese() { return false; }
void J3_OffCursor() {}
void J3_SetType(std::string, std::string, std::string) {}
void JFONT_Init() {}
void InitFontHandle() {}
void ShutFontHandle() {}

// from int_dosv.cpp, for a code page that is not East Asian
bool isKanji1(uint8_t chr) { return (chr >= 0x81 && chr <= 0x9f) || (chr >= 0xe0 && chr <= 0xfc); }
bool isKanji1_gbk(uint8_t chr) { return isKanji1(chr); }
bool isKanji2(uint8_t chr) {
    return (chr >= 0x40 && chr <= 0x7e) || (del_flag && chr == 0x7f) || (chr >= 0x80 && chr <= 0xfc);
}

// ---- other SVGA cards, and the port 378h dongle ------------------------------

static void no_card(const char* name) { E_Exit("lite build: no %s", name); }
void SVGA_Setup_ATI(void) { no_card("ATI"); }
void SVGA_Setup_TsengET3K(void) { no_card("ET3000"); }
void SVGA_Setup_TsengET4K(void) { no_card("ET4000"); }
void SVGA_Setup_ParadisePVGA1A(void) { no_card("Paradise"); }
bool et4k_highcolor_half_pixel_rate() { return false; }
void DONGLE_Init() {}
