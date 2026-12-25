// lite-text.cpp: the messages, country and language names of the lite build, in place of src/misc/messages.cpp.
//
// MSG_Add does nothing here, so the help texts and the messages of what is left out are gone. The shell's own are below,
// as src/shell/shell.cpp has them; MSG_Get gives the name of any other, as it always did for one it did not know.
#include "dosbox.h"
#include "dos_inc.h"
#include "shell.h"
#include <stdarg.h>
#include <string.h>
#include <vector>

int msgcodepage = 0, lastmsgcp = 0;
bool morelen = false, inmsg = false, loadlang = false, uselangcp = false;
std::string langname = "", langnote = "";
extern bool showdbcs;

const std::map<std::string, int> country_code_map { {"us", COUNTRYNO::United_States} };
const std::map<int, std::string> langcp_map { {437, "en_US"} };

static const char* const messages[][2] = {
    {"INT21_6523_YESNO_CHARS", "yn"},
    {"PROGRAM_IMGMOUNT_STATUS_NONE", "No drive available\n"},
    {"PROGRAM_MOUNT_STATUS_FORMAT", "%-5s  %-58s %-12s\n"},
    {"SHELL_CMD_TREE_ERROR", "No subdirectories exist\n"},
    {"SHELL_CMD_VOL_TREE", "Directory PATH listing for Volume %s\n"},
    {"SHELL_CMD_VOL_DRIVE", "\n Volume in drive %c "},
    {"SHELL_CMD_VOL_SERIAL", " Volume Serial Number is "},
    {"SHELL_CMD_VOL_SERIAL_NOLABEL", "has no label\n"},
    {"SHELL_CMD_VOL_SERIAL_LABEL", "is %s\n"},
    {"SHELL_ILLEGAL_PATH", "Path not found\n"},
    {"SHELL_ILLEGAL_DRIVE", "Invalid drive specification\n"},
    {"SHELL_CMD_ECHO_ON", "ECHO is on.\n"},
    {"SHELL_CMD_ECHO_OFF", "ECHO is off.\n"},
    {"SHELL_ILLEGAL_SWITCH", "Invalid switch - %s\n"},
    {"SHELL_INVALID_PARAMETER", "Invalid parameter - %s\n"},
    {"SHELL_MISSING_PARAMETER", "Required parameter missing.\n"},
    {"SHELL_MISSING_FILE", "The following file is missing or corrupted: %s\n"},
    {"SHELL_CMD_CHDIR_ERROR", "Invalid directory - %s\n"},
    {"SHELL_CMD_CHDIR_HINT", "Hint: To change to different drive type \033[31m%c:\033[0m\n"},
    {"SHELL_CMD_CHDIR_HINT_2", "directoryname contains unquoted spaces.\nTry \033[31mcd %s\033[0m or properly quote them with quotation marks.\n"},
    {"SHELL_CMD_CHDIR_HINT_3", "You are still on drive Z:, and the specified directory cannot be found.\nFor accessing a mounted drive, change to the drive with a syntax like \033[31mC:\033[0m.\n"},
    {"SHELL_CMD_DATE_ERROR", "The specified date is not correct.\n"},
    {"SHELL_CMD_DATE_DAYS", "3SunMonTueWedThuFriSat"},
    {"SHELL_CMD_DATE_NOW", "Current date: "},
    {"SHELL_CMD_DATE_SETHLP", "Type 'date %s' to change.\n"},
    {"SHELL_CMD_TIME_ERROR", "The specified time is not correct.\n"},
    {"SHELL_CMD_TIME_NOW", "Current time: "},
    {"SHELL_CMD_TIME_SETHLP", "Type 'time %s' to change.\n"},
    {"SHELL_CMD_MKDIR_EXIST", "Directory already exists - %s\n"},
    {"SHELL_CMD_MKDIR_ERROR", "Unable to create directory - %s\n"},
    {"SHELL_CMD_RMDIR_ERROR", "Invalid path, not directory, or directory not empty - %s\n"},
    {"SHELL_CMD_RMDIR_FULLTREE_CONFIRM", "Delete directory \"%s\" and all its subdirectories? (Y/N)?"},
    {"SHELL_CMD_RMDIR_SINGLE_CONFIRM", "Delete file \"%s\" (Y/N)?"},
    {"SHELL_CMD_RENAME_ERROR", "Unable to rename - %s\n"},
    {"SHELL_CMD_ATTRIB_GET_ERROR", "Unable to get attributes: %s\n"},
    {"SHELL_CMD_ATTRIB_SET_ERROR", "Unable to set attributes: %s\n"},
    {"SHELL_CMD_DEL_ERROR", "Unable to delete - %s\n"},
    {"SHELL_CMD_DEL_CONFIRM", "Delete %s (Y/N)?"},
    {"SHELL_CMD_DEL_SURE", "All files in directory will be deleted!\nAre you sure [Y/N]?"},
    {"SHELL_SYNTAXERROR", "Syntax error\n"},
    {"SHELL_CMD_SET_NOT_SET", "Environment variable %s not defined.\n"},
    {"SHELL_CMD_SET_OUT_OF_SPACE", "Not enough environment space left.\n"},
    {"SHELL_CMD_IF_EXIST_MISSING_FILENAME", "IF EXIST: Missing filename.\n"},
    {"SHELL_CMD_IF_ERRORLEVEL_MISSING_NUMBER", "IF ERRORLEVEL: Missing number.\n"},
    {"SHELL_CMD_IF_ERRORLEVEL_INVALID_NUMBER", "IF ERRORLEVEL: Invalid number.\n"},
    {"SHELL_CMD_GOTO_MISSING_LABEL", "No label supplied to GOTO command.\n"},
    {"SHELL_CMD_GOTO_LABEL_NOT_FOUND", "GOTO: Label %s not found.\n"},
    {"SHELL_CMD_FILE_ACCESS_DENIED", "Access denied - %s\n"},
    {"SHELL_CMD_FILE_NOT_FOUND", "File not found - %s\n"},
    {"SHELL_CMD_FILE_EXISTS", "File %s already exists.\n"},
    {"SHELL_CMD_DIR_INTRO", " Directory of %s\n\n"},
    {"SHELL_CMD_DIR_BYTES_USED", "%5d File(s) %17s Bytes\n"},
    {"SHELL_CMD_DIR_BYTES_FREE", "%5d Dir(s)  %17s Bytes free\n"},
    {"SHELL_CMD_DIR_FILES_LISTED", "Total files listed:\n"},
    {"SHELL_EXECUTE_DRIVE_NOT_FOUND", "Drive %c does not exist!\nYou must \033[31mmount\033[0m it first. Type \033[1;33mintro\033[0m or \033[1;33mintro mount\033[0m for more information.\n"},
    {"SHELL_EXECUTE_ILLEGAL_COMMAND", "Bad command or filename - \"%s\"\n"},
    {"SHELL_CMD_PAUSE", "Press any key to continue . . .\n"},
    {"SHELL_CMD_COPY_FAILURE", "Copy failure - %s\n"},
    {"SHELL_CMD_COPY_SUCCESS", "   %d File(s) copied.\n"},
    {"SHELL_CMD_COPY_CONFIRM", "Overwrite %s (Yes/No/All)?"},
    {"SHELL_CMD_COPY_NOSPACE", "Insufficient disk space - %s\n"},
    {"SHELL_CMD_COPY_ERROR", "Copy error - %s\n"},
    {"SHELL_CMD_COPY_NOSELF", "File cannot be copied onto itself\r\n"},
    {"SHELL_CMD_SUBST_DRIVE_LIST", "The currently mounted local drives are:\n"},
    {"SHELL_CMD_SUBST_NO_REMOVE", "Unable to remove, drive not in use.\n"},
    {"SHELL_CMD_SUBST_IN_USE", "Target drive is already in use.\n"},
    {"SHELL_CMD_SUBST_NOT_LOCAL", "It is only possible to use SUBST on local drives.\n"},
    {"SHELL_CMD_SUBST_INVALID_PATH", "The specified drive or path is invalid.\n"},
    {"SHELL_CMD_SUBST_FAILURE", "SUBST: There is an error in your command line.\n"},
    {"SHELL_ALLFILES_CHAR", "a"},
    {"SHELL_CMD_VER_VER", "DOSBox-X version %s (%s). Reported DOS version %d.%02d.\n"},
    {"SHELL_CMD_VER_INVALID", "The specified DOS version is not correct.\n"},
};

const char* MSG_Get(char const* name) {
    for (auto& m : messages)
        if (!strcmp(m[0], name)) return m[1];
    return name;
}

std::string formatString(const char* format, ...) {
    char buf[1024];
    va_list args;
    va_start(args, format);
    vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);
    return buf;
}

bool InitCodePage() {
    if (dos.loaded_codepage) return true;
    dos.loaded_codepage = 437;
    return false;
}
bool CheckDBCSCP(int32_t codepage) {
    return codepage == 932 || codepage == 936 || codepage == 949 || codepage == 950 || codepage == 951;
}

void AddMessages() {}
void MSG_Init() { showdbcs = false; }
bool MSG_Write(const char*, const char*) { return false; }
