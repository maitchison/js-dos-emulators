// lite-keyboard.cpp: the keyboard layout and code page of the lite build, in place of src/dos/dos_keyboard_layout.cpp.
//
// The bundles leave keyboardlayout=auto, which outside Windows is always layout "us" at code page 437. The key table
// KEYBOARD.SYS has for that pair gives what the BIOS's own table gives (the vowels and the space bar), so
// DOS_LayoutKey leaves every key to the BIOS, and no layout or font is loaded.
#include "dosbox.h"
#include "dos_inc.h"

int lastcp = 0;

uint16_t GetDefaultCP() { return 437; }
bool isSupportedCP(int cp) { return cp == 437; }
void initcodepagefont() {}

bool DOS_LayoutKey(Bitu, uint8_t, uint8_t, uint8_t) { return false; }
const char* DOS_GetLoadedLayout(void) { return "us"; }

static Bitu only437(int32_t codepage) { return codepage == 437 ? KEYB_NOERROR : KEYB_INVALIDCPFILE; }
Bitu DOS_LoadKeyboardLayout(const char*, int32_t codepage, const char*) { return only437(codepage); }
Bitu DOS_ChangeKeyboardLayout(const char*, int32_t codepage) { return only437(codepage); }
Bitu DOS_ChangeCodepage(int32_t codepage, const char*) { return only437(codepage); }

void DOS_KeyboardLayout_Startup(Section*) { dos.loaded_codepage = 437; }
void DOS_KeyboardLayout_Init() {}
