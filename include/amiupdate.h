#ifndef AMIUPDATE_H
#define AMIUPDATE_H

/*
 * AmiUpdate Integration Support
 *
 * Drop-in module for AmigaOS 4 applications to become AmiUpdate-compatible.
 * Call SetAmiUpdateENVVariable() early in main() after library setup.
 *
 * On AmigaOS 4.1 Update 1+ the APPDIR: device handles this automatically,
 * so the function detects the OS version and returns early when not needed.
 *
 * See: https://amiupdate.codebench.co.uk/index.php?page=developers
 */

void SetAmiUpdateENVVariable(const char *varname);

#endif /* AMIUPDATE_H */
