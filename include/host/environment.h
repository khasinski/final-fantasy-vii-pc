#ifndef HOST_ENVIRONMENT_H
#define HOST_ENVIRONMENT_H

// Shared with the downloader, which must not import PS1 types into WinSock.
const char* HostUserDataDir(void);

#endif
