// fury: stand-ins for what targets/fury-lite.cmake leaves out of the lite build.
//
// Three kinds, by group: an init or event function is a no-op, a question ("is it
// on?") says no, and anything a web game cannot reach calls lite_missing, which
// stops the emulator with its name.

#include "dosbox.h"
#include "cpu.h"
#include "glide.h"
#include "control.h"
#include "joystick.h"
#include "logging.h"
#include "mapper.h"
#include "mem.h"
#include "menu.h"
#include "menudef.h"
#include "setup.h"

[[noreturn]] static void lite_missing(const char* what) {
    E_Exit("lite build: %s", what);
    __builtin_trap();
}

// ---- CPU cores -------------------------------------------------------------

#define CORE(NAME) Bits NAME(void) { lite_missing(#NAME); }
CORE(CPU_Core286_Normal_Run)
CORE(CPU_Core8086_Normal_Run)
CORE(CPU_Core286_Prefetch_Run)
CORE(CPU_Core8086_Prefetch_Run)
CORE(CPU_Core_Prefetch_Run)
CORE(CPU_Core_Simple_Run)
void CPU_Core286_Prefetch_reset(void) {}
void CPU_Core8086_Prefetch_reset(void) {}
void CPU_Core_Prefetch_reset(void) {}
void CPU_Core_Simple_Init(void) {}

// ---- 3dfx ------------------------------------------------------------------

GLIDE_Block glide;
bool addovl = false;
void GLIDE_Init() {}
void GLIDE_PowerOn(Section*) {}
void GLIDE_ShutDown(Section*) {}
void GLIDE_ResetScreen(bool) {}
void grGlideShutdown(void) {}

// Voodoo's 16 MB stay reserved, so that the S3's framebuffer is at the address it
// has in the full build.
void VOODOO_Init() { MEM_HardwareAllocate("Voodoo 3Dfx", 16ul << 20ul); }
void VOODOO_Destroy(Section*) {}
void VOODOO_OnPowerOn(Section*) {}
void VOODOO_PCI_Enable(bool) {}
void VOODOO_PCI_InitEnable(Bitu) {}
void VOODOO_PCI_SetLFB(uint32_t) {}
bool Voodoo_OGL_Active() { return false; }
void Voodoo_Output_Enable(bool) {}

// ---- sound cards other than the Sound Blaster --------------------------------

uint8_t BIOS_tandy_D4_flag = 0;
uint8_t adlib_commandreg = 0;   // what the Sound Blaster last wrote to the OPL's index port
void CMS_Init(Section*) {}
void CMS_ShutDown(Section*) {}
void GUS_Init() {}
void GUS_DOS_Shutdown() {}
void IMFC_Init() {}
void INNOVA_Init() {}
void PS1SOUND_Init() {}
void TANDYSOUND_Init() {}
bool TS_Get_Address(Bitu&, Bitu&, Bitu&) { return false; }
void PC98_FM_Destroy(Section*) {}
void DISNEY_Init() {}
void DISNEY_Init(unsigned int) {}
void DISNEY_Close() {}
bool DISNEY_HasInit() { return false; }
bool DISNEY_ShouldInit() { return false; }
Bitu DISNEY_BasePort() { return 0; }

// ---- save states -----------------------------------------------------------

bool auto_save_state = false, noremark_save_state = false, force_load_state = false;
std::string savefilename;
SaveState& SaveState::instance() { static SaveState none; return none; }
std::string SaveState::getName(size_t, bool) const { return ""; }
size_t GetGameState_Run(void) { return 0; }
void SetGameState_Run(int) {}
void SaveGameState_Run(void) {}
void AddSaveStateMapper() {}

// ---- menu, configuration window, key mapper --------------------------------

DOSBoxMenu mainMenu;
MENU_Block menu;
const char* scaler_menu_opts[][2] = {{NULL, NULL}};

void AllocCallback1() {}
void AllocCallback2() {}
void ApplyPreventCapMenu(void) {}
void ConstructMenu(void) {}
void DOSBox_NoMenu(void) {}
void DOSBox_RefreshMenu(void) {}
void DOSBox_SetMenu(void) {}
void DOSBox_SetMenu(DOSBoxMenu&) {}
void DOSBox_SetSysMenu(void) {}
void UpdateOverscanMenu(void) {}
void aspect_ratio_menu() {}
void dos_ver_menu(bool) {}
void update_dos_ems_menu(void) {}
void update_pc98_clock_pit_menu(void) {}
int GetNumScreen() { return 1; }

// from menu.cpp: one setting of the running configuration
void SetVal(const std::string& secname, const std::string& preval, const std::string& val) {
    Section* sec = control->GetSection(secname);
    if (sec) sec->HandleInputline(preval + "=" + val);
}

void GUI_LoadFonts(void) {}
void GUI_Run(bool) {}

bool autofire = false, log_keyboard_scan_codes = false;
int joy1axes[8], joy2axes[8];
static bool initjoy = true;

// The page sends keys, the mouse and the gamepad straight to the emulated devices
// (jsdos-events.cpp, joystickState). What is left of the mapper's start is what it
// decides when SDL has no joystick, as in a worker.
void MAPPER_Init(void) {
    if (initjoy && joytype != JOY_NONE) {
        if (joytype == JOY_AUTO) joytype = JOY_NONE;
        initjoy = false;
    }
}
void MAPPER_StartUp() {}
void MAPPER_Shutdown() {}
void MAPPER_RunInternal() {}
void MAPPER_LosingFocus(void) {}
void MAPPER_ReleaseAllKeys(void) {}
void MAPPER_TriggerEventByName(const std::string&) {}
std::string mapper_event_keybind_string(const std::string&) { return ""; }
void set_eventbutton_text(const char*, const char*) {}
void update_bindbutton_text() {}

// from output_ttf.cpp: file names on the host side of a drive use it
std::map<int, int> lowboxdrawmap {
    {1, 201}, {2, 187}, {3, 200}, {4, 188}, {5, 186}, {6, 205}, {0xe, 178},
    {0x10, 206}, {0x14, 177}, {0x15, 202}, {0x16, 203}, {0x17, 185}, {0x19, 204}, {0x1a, 176},
};
