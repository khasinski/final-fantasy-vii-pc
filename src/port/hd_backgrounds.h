#ifndef PORT_HD_BACKGROUNDS_H
#define PORT_HD_BACKGROUNDS_H

#include <common.h>

void HostHdBgSetEnabled(int enabled);
void HostHdBgReload(void);
void HostHdBgReset(void);
const char* HostHdBgPackDir(void);
int HostHdBgHasActivePack(void);

#endif
