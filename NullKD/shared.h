#pragma once

/*
 * shared.h - Shared definitions between kernel driver and usermode client
 *
 * This header is included by both the kernel driver (hook.cpp) and
 * the usermode test client (client.cpp). Uses only C-compatible types.
 */

#ifdef __cplusplus
extern "C" {
#endif

/* ── Command IDs ─────────────────────────────────────────────────── */

typedef enum _DRIVER_COMMAND {
    CMD_NONE = 0,
    CMD_READ = 0x17,
    CMD_WRITE = 0x2E,
    CMD_MODULE_BASE = 0x3A,
    CMD_ALLOC = 0x4F,
    CMD_FREE = 0x5C,
    CMD_PROTECT = 0x61,
    CMD_READ64 = 0x78,
    CMD_WRITE64 = 0x84,
    CMD_PING = 0xD3,
    CMD_VERIFY_PTE = 0xE5,
    CMD_VERIFY_SPOOF = 0xF2,
} DRIVER_COMMAND;

/* ── Request Structure ───────────────────────────────────────────── */
/*
 * Passed as the first argument to NtQueryCompositionSurfaceStatistics.
 * The hooked function casts this to PREQUEST_DATA and dispatches.
 *
 * Magic must be set to REQUEST_MAGIC to distinguish our calls
 * from legitimate dxgkrnl calls.
 */

#define REQUEST_MAGIC 0x7A3E9F1D

typedef struct _REQUEST_DATA {
    unsigned int    magic;          /* must be REQUEST_MAGIC               */
    unsigned int    command;        /* DRIVER_COMMAND                      */
    unsigned __int64 pid;           /* target process ID                   */
    unsigned __int64 address;       /* virtual address (for R/W)           */
    unsigned __int64 buffer;        /* usermode buffer address             */
    unsigned __int64 size;          /* bytes to R/W                        */
    unsigned __int64 result;        /* output: module base / alloc base    */
    unsigned int    protect;        /* memory protection (alloc/protect)   */
    wchar_t         module_name[64]; /* module name for CMD_MODULE_BASE    */
} REQUEST_DATA, *PREQUEST_DATA;

#ifdef __cplusplus
}
#endif
