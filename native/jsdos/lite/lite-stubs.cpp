// fury: stand-ins for what targets/fury-lite.cmake leaves out of the lite build.
//
// Three kinds, by group: an init or event function is a no-op, a question ("is it
// on?") says no, and anything a web game cannot reach calls lite_missing, which
// stops the emulator with its name.

#include "dosbox.h"
#include "cpu.h"
#include "glide.h"
#include "control.h"
#include "dos_inc.h"
#include "joystick.h"
#include "bios_disk.h"
#include "ide.h"
#include "../../dosbox-x/src/dos/drives.h"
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

// ---- CD, image and overlay drives, disk controllers ------------------------

// The DOS kernel asks a drive with dynamic_cast whether it is one of these. No such
// drive is ever made, so the answer needs only a type to compare with: a typeinfo
// that no object has.
extern "C" const void* _ZTVN10__cxxabiv117__class_type_infoE[];
#define NO_DRIVE_TYPE(MANGLED) \
    extern "C" const void* const _ZTI##MANGLED[2] = { &_ZTVN10__cxxabiv117__class_type_infoE[2], #MANGLED };
NO_DRIVE_TYPE(8fatDrive)
NO_DRIVE_TYPE(8isoDrive)
NO_DRIVE_TYPE(13Overlay_Drive)
NO_DRIVE_TYPE(11physfsDrive)
NO_DRIVE_TYPE(16physfscdromDrive)

const FAT_BootSector::bpb_union_t& fatDrive::GetBPB(void) { lite_missing("fatDrive"); }
void fatDrive::SetBPB(const FAT_BootSector::bpb_union_t&) { lite_missing("fatDrive"); }
uint32_t fatDrive::getSectorCount(void) { lite_missing("fatDrive"); }
uint8_t fatDrive::readSector(uint32_t, void*) { lite_missing("fatDrive"); }
uint8_t fatDrive::writeSector(uint32_t, void*) { lite_missing("fatDrive"); }
std::string Overlay_Drive::GetHostName(const char*) { lite_missing("Overlay_Drive"); }
std::string prefix_overlay = ".DBOVERLAY";

extern "C" int SDL_CDROMInit(void) { return 0; }
extern "C" void SDL_CDROMQuit(void) {}
void CDROM_Image_Init() {}
void MSCDEX_Init() {}
void MSCDEX_Startup(Section*) {}
void MSCDEX_SetCDInterface(int, int) {}
int MSCDEX_AddDrive(char, const char*, uint8_t& subUnit) { subUnit = 0; return 2; }
int MSCDEX_RemoveDrive(char) { return 0; }
bool MSCDEX_HasMediaChanged(uint8_t) { return false; }
bool MSCDEX_GetVolumeName(uint8_t, char*) { return false; }
bool GetMSCDEXDrive(unsigned char, CDROM_Interface**) { return false; }

const char* ide_names[MAX_IDE_CONTROLLERS] = {
    "ide, primary", "ide, secondary", "ide, tertiary", "ide, quaternary",
    "ide, quinternary", "ide, sexternary", "ide, septernary", "ide, octernary"
};
void IDE_Init() {}
void BIOS_Post_register_IDE() {}
void IDE_CDROM_DetachAll() {}
void IDE_Hard_Disk_Detach(unsigned char) {}
void IDE_ResetDiskByBIOS(unsigned char) {}
void IDE_EmuINT13DiskReadByBIOS(unsigned char, unsigned int, unsigned int, unsigned) {}
void IDE_EmuINT13DiskReadByBIOS_LBA(unsigned char, uint64_t) {}
bool IDE_GetPhysGeometry(unsigned char, uint32_t&, uint32_t&, uint32_t&, uint32_t&) { return false; }
void runBoot(const char*) { lite_missing("BOOT"); }
void FDC_Primary_Init() {}
void BIOS_Post_register_FDC() {}

// from drive_fat.cpp, for the one code page here, 437
static bool no_83_char(int c) {
    return c <= 32 || c == 127 || strchr("\"+=,;:<>[]|\\?*", c) != NULL;
}
bool filename_not_8x3(const char* n) {
    unsigned int i;
    for (i = 0; *n != 0 && *n != '.'; i++, n++) if (no_83_char(*n & 0xFF)) return true;
    if (!i || i > 8) return true;
    if (*n == 0) return false;
    n++;
    for (i = 0; *n != 0; i++, n++) if (*n == '.' || no_83_char(*n & 0xFF)) return true;
    return i > 3;
}
bool filename_not_strict_8x3(const char* n) {
    if (filename_not_8x3(n)) return true;
    for (; *n; n++) if (*n >= 'a' && *n <= 'z') return true;
    return false;
}
char* trimString(char* str) {
    const size_t skip = strspn(str, " ");
    memmove(str, str + skip, strlen(str) - skip + 1);
    for (char* end = str + strlen(str); end > str && end[-1] == ' ';) *--end = 0;
    return str;
}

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
void update_dos_ems_menu(void) {}
void update_pc98_clock_pit_menu(void) {}
int GetNumScreen() { return 1; }

// from menu_callback.cpp, where this menu function also decides on long file names
void dos_ver_menu(bool start) {
    extern int enablelfn;
    if (start || enablelfn != -2)
        uselfn = enablelfn == 1 || ((enablelfn == -1 || enablelfn == -2) && dos.version.major > 6);
}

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

// Network cards, parallel ports, MIDI and the MPU-401. serial1 and serial2 stay as they are by default, "dummy".
#include "parport.h"
CParallel* parallelPortObjects[9] = {};
void PARALLEL_Init() {}
void BIOS_Post_register_parports() {}
unsigned int bios_post_parport_count() { return 0; }
uint8_t CParallel::getPrinterStatus() { return 0; }
void CParallel::initialize() {}
void NE2K_Init() {}
void MPU401_Init() {}
int MPU401_GetIRQ() { return 0; }
void MIDI_Init() {}
bool MIDI_Available(void) { return false; }
void MIDI_RawOutByte(uint8_t) {}
void on_mouse_event_for_serial(int, int, uint8_t) {}

// jsdos-asyncify.cpp asks whether a network disk image was read since it last slept: there is none
bool wasSockdriveRead = false;
