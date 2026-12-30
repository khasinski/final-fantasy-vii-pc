// The description of one module. The build compiles this file twice for each: once in front of its sources and once
// with HOST_MODULE_END behind them. The names of MODULE are those of its namespace.
#include <host/overlay.h>

#define JOIN_(a, b) a##b
#define JOIN(a, b) JOIN_(a, b)
#define NAME_(a) #a
#define NAME(a) NAME_(a)
#define MARK __attribute__((used, aligned(16)))

#ifdef HOST_MODULE_END

MARK u8 JOIN(host_data_end_, MODULE)[16] = {1};
MARK u8 JOIN(host_zero_end_, MODULE)[16] = {0};
MARK static u8 s_BssEnd[16];
u8* const JOIN(host_bss_end_, MODULE) = s_BssEnd;

#else

MARK u8 JOIN(host_data_begin_, MODULE)[16] = {1};
MARK u8 JOIN(host_zero_begin_, MODULE)[16] = {0};
MARK static u8 s_BssBegin[16];
extern u8 JOIN(host_data_end_, MODULE)[16];
extern u8 JOIN(host_zero_end_, MODULE)[16];

#define OVERLAY(name, address, size, crc)
#define ENTRY(address, function) extern void* function();
#define DISC_ASSET(offset, name, size) extern u8 name[];
#define STATE(name, size) extern u8 name[];
#include MODULE_LIST
#undef OVERLAY
#undef ENTRY
#undef DISC_ASSET
#undef STATE

#define OVERLAY(name, address, size, crc)
#define ENTRY(address, function) {address, function},
#define DISC_ASSET(offset, name, size)
#define STATE(name, size)
static const HostEntry s_Entries[] = {
#include MODULE_LIST
    {0, NULL},
};
#undef ENTRY
#undef DISC_ASSET
#undef STATE

#define ENTRY(address, function)
#define DISC_ASSET(offset, name, size) {offset, size, name},
#define STATE(name, size)
static const HostAsset s_Assets[] = {
#include MODULE_LIST
    {0, 0, NULL},
};
#undef DISC_ASSET
#undef STATE

#define DISC_ASSET(offset, name, size)
#define STATE(name, size) {name, size},
static const HostState s_States[] = {
#include MODULE_LIST
    {NULL, 0},
};
#undef OVERLAY
#undef STATE
#define STATE(name, size)

#define OVERLAY(name, address, size, crc) NAME(MODULE), address, size, crc,
#undef ENTRY
#define ENTRY(address, function)
extern u8* const JOIN(host_bss_end_, MODULE);
const HostModule JOIN(host_module_, MODULE) = {
#include MODULE_LIST
    s_Entries,
    s_Assets,
    s_States,
    JOIN(host_data_begin_, MODULE),
    JOIN(host_data_end_, MODULE),
    s_BssBegin,
    (u8*)&JOIN(host_bss_end_, MODULE), // a pointer to the end, see HostOverlayInit
    JOIN(host_zero_begin_, MODULE),
    JOIN(host_zero_end_, MODULE),
};

#endif
