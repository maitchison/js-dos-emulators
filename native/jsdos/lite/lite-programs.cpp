// fury: the DOS programs of the lite build, in place of src/dos/dos_programs.cpp: MOUNT
// for a host folder, IPXNET (jsdos-ipx.cpp) and COMMAND.COM. "date" is a shell command.

#include <sys/stat.h>
#include "dosbox.h"
#include "bios.h"
#include "control.h"
#include "dos_inc.h"
#include "mem.h"
#include "programs.h"
#include "../../dosbox-x/src/dos/drives.h"

extern bool addipx;
extern std::string hidefiles;
void SHELL_ProgramStart(Program** make);
void IPXNET_ProgramStart(Program** make);

// the settings other files read, with the values dos_programs.cpp gives them
int freesizecap = 1, result_errorcode = 0, bootdrive = -1;
char lastmount = 0;
bool Mouse_Drv = true, Mouse_Vertical = false;
bool force_nocachedir = false, lockmount = true, wpcolon = true, convertimg = true;
bool startcmd = false, startwait = true, startquiet = false, starttranspath = false;
bool mountwarning = true, qmount = false;
bool bootguest = false, use_quick_reboot = false;
uint8_t ZDRIVE_NUM = 25;

// A host folder as a hard disk, and nothing else (no floppy, CD, overlay, archive or
// image). The same steps, sizes and message as the full MOUNT takes for "mount c .".
class LiteMount : public Program {
public:
    void Run(void) override {
        std::string letter, dir;
        if (!cmd->FindCommand(1, letter) || !cmd->FindCommand(2, dir) || !isalpha((unsigned char)letter[0]) ||
            letter.size() > 2 || (letter.size() == 2 && letter[1] != ':')) {
            WriteOut("Usage: MOUNT drive folder\n");
            return;
        }
        const char drive = (char)toupper((unsigned char)letter[0]);
        if (Drives[drive-'A']) {
            WriteOut("Drive %c is already mounted with %s\n", drive, Drives[drive-'A']->GetInfo());
            return;
        }
        for (char& c : dir) if (c == '\\') c = '/';
        struct stat st;
        if (stat(dir.c_str(), &st) || !S_ISDIR(st.st_mode)) {
            WriteOut("%s is not a folder\n", dir.c_str());
            return;
        }
        if (dir.back() != '/') dir += '/';

        std::vector<std::string> options;
        DOS_Drive* d = new localDrive(dir.c_str(), 512, 32, 0, 0, 0xF8, options);
        d->nocachedir = false;
        d->readonly = false;
        Drives[drive-'A'] = d;
        mem_writeb(Real2Phys(dos.tables.mediaid)+((unsigned int)drive-'A')*dos.tables.dpb_size, d->GetMediaByte());
        lastmount = drive;
        WriteOut("Drive %c is mounted as %s\n", drive, d->GetInfo());
    }
};

static void LiteMount_ProgramStart(Program** make) { *make = new LiteMount; }

void runMount(const char* str) {
    LiteMount mount;
    mount.cmd = new CommandLine("MOUNT", str);
    mount.Run();
}

void runRescan(const char*) {
    for (int i = 0; i < DOS_DRIVES; i++) if (Drives[i]) Drives[i]->EmptyCache();
}

bool SwitchLanguage(int, int, bool) { return false; }
void LOADFIX_OnDOSShutdown(void) {}

void Add_VFiles(bool) {
    VFILE_Register("SYSTEM", nullptr, 0, "/");
    PROGRAMS_MakeFile("MOUNT.COM", LiteMount_ProgramStart, "/SYSTEM/");
    PROGRAMS_MakeFile("COMMAND.COM", SHELL_ProgramStart);
    if (addipx) PROGRAMS_MakeFile("IPXNET.COM", IPXNET_ProgramStart, "/SYSTEM/");
}

void DOS_SetupPrograms(void) {
    MSG_Add("INT21_6523_YESNO_CHARS", "yn");
    MSG_Add("PROGRAM_IMGMOUNT_STATUS_NONE", "No drive available\n");
    MSG_Add("PROGRAM_MOUNT_STATUS_FORMAT", "%-5s  %-58s %-12s\n");
    hidefiles = static_cast<Section_prop*>(control->GetSection("dos"))->Get_string("drive z hide files");
    Add_VFiles(false);
}
