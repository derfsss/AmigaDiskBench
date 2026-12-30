/*
 * AmiUpdate Integration Support
 *
 * Writes an environment variable so AmiUpdate can locate this application.
 * Based on the reference implementation from the AmiUpdate developer docs.
 *
 * On AmigaOS 4.1 Update 1+ (ExecBase >= 53.12), the APPDIR: virtual device
 * handles application tracking automatically, so this function is a no-op.
 *
 * Usage:
 *   #include "amiupdate.h"
 *   SetAmiUpdateENVVariable("MyAppName");
 *
 * The variable is written to ENV(ARC):AppPaths/<varname> and contains the
 * full device path to the directory the executable was run from.
 */

#include <exec/exec.h>
#include <dos/dos.h>

#include <proto/exec.h>
#include <proto/dos.h>

void SetAmiUpdateENVVariable(const char *varname)
{
    BPTR lock;
    APTR oldwin;

    /* AmigaOS 4.1 Update 1+ has APPDIR: which handles this automatically */
    if (SysBase->lib_Version > 53 ||
        (SysBase->lib_Version == 53 &&
         SysBase->lib_Revision >= 12))
    {
        return;
    }

    /* Obtain the lock to the program's home directory */
    lock = IDOS->GetProgramDir();
    if (lock)
    {
        TEXT progpath[2048];
        TEXT varpath[1024] = "AppPaths";

        /*
         * Get a unique name for the lock using device names,
         * as there can be multiple volumes with the same name
         */
        if (IDOS->DevNameFromLock(lock, progpath, sizeof(progpath), DN_FULLPATH))
        {
            /* Suppress "Insert volume..." requesters */
            oldwin = IDOS->SetProcWindow((APTR)-1);

            /* Write the variable: ENV(ARC):AppPaths/<varname> = <path> */
            IDOS->AddPart(varpath, varname, sizeof(varpath));
            IDOS->SetVar(varpath, progpath, -1, GVF_GLOBAL_ONLY | GVF_SAVE_VAR);

            /* Restore requesters */
            IDOS->SetProcWindow(oldwin);
        }
    }
}
