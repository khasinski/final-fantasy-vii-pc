#ifndef PORT_HD_DOWNLOADER_H
#define PORT_HD_DOWNLOADER_H

// Background pack downloader and SHA-256 integrity verifier (modeled after Parasite Eve PC).

void HdDownloaderInit(void);
void HdDownloaderStart(int verifyOnly);
void HdDownloaderCancel(void);
void HdDownloaderPoll(void);
int HdDownloaderBusy(void);
int HdDownloaderPercent(void);
const char* HdDownloaderStatus(void);
// Headless CLI entrypoints: --download-backgrounds / --verify-backgrounds. Returns 0 on success.
int HdDownloaderRunCli(int verifyOnly);

#endif
