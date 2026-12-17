#ifndef RAZER_CONFIG_DEVICES_H
#define RAZER_CONFIG_DEVICES_H

#include <string.h>
#include <wchar.h>

/* Compact physical capability bitmask for known Razer mouse/receiver PIDs. */
#define DEV_WIRELESS         (1u << 0)
#define DEV_RECEIVER         (1u << 1)
#define DEV_BATTERY          (1u << 2)
#define DEV_DRY_CELL         (1u << 3) /* Replaceable AA/AAA battery: skip 07:84 charging query. */
#define DEV_HYPERPOLLING     (1u << 4) /* Native >1K / 8K polling capability. */
#define DEV_RX_POLLING_PROXY (1u << 5) /* Standalone 8K receiver/dock (0x00B3/0x00A4) proxying 0xFF stored rate. */
#define DEV_RX_LED           (1u << 6) /* Receiver/dock exposes configurable indicator or RGB LED (07:90/07:10). */
#define DEV_BLUETOOTH        (1u << 7) /* Bluetooth-only PID (fixed 125 Hz, read-only polling). */
#define DEV_SPI_ALLOW        (1u << 8) /* Verified Focus Pro Gen-1/Gen-2 family allowed for raw SPI (0B:86). */

/* Polling-rate protocol strategy (orthogonal to maxPollingHz). */
enum {
    POLL_AUTO = 0,     /* Probe V2 (00:C0), fall back to legacy (00:85/00:05) on fallback status. */
    POLL_V2_ONLY = 1,  /* V2 (00:C0/00:40) only; never fall back to legacy 00:05 writes. */
    POLL_BT_FIXED = 2  /* Bluetooth fixed 125 Hz read-only; skip polling probes and writes. */
};

typedef struct {
    int pid;
    const wchar_t *name;
    unsigned char defaultTx;
    unsigned char pollingProto;
    int maxDpi;
    int maxPollingHz;
    unsigned int caps;
} RazerDeviceInfo;

static inline int devHasCap(const RazerDeviceInfo *dev, unsigned int cap)
{
    return dev && ((dev->caps & cap) != 0);
}

static inline int devCanQueryCharge(const RazerDeviceInfo *dev)
{
    return devHasCap(dev, DEV_BATTERY) && !devHasCap(dev, DEV_DRY_CELL);
}

/* Returns NULL if the PID is not in the known Razer mouse table. */
const RazerDeviceInfo *findKnownRazerDevice(int pid);

/* Always returns a valid descriptor (generic fallback for unknown VID 0x1532 PIDs). */
const RazerDeviceInfo *lookupRazerDevice(int pid);

/* Exposes the read-only known device table for invariant checks. */
const RazerDeviceInfo *knownRazerDevices(int *outCount);


static inline int copyWide(wchar_t *dst, size_t cap, const wchar_t *src) {
    size_t n;
    if (!dst || !cap) return 0;
    if (!src) { dst[0] = 0; return 1; }
    n = wcslen(src);
    if (n >= cap) {
        memcpy(dst, src, (cap - 1) * sizeof(wchar_t));
        dst[cap - 1] = 0;
        return 0;
    }
    memcpy(dst, src, (n + 1) * sizeof(wchar_t));
    return 1;
}
static inline int appendWide(wchar_t *dst, size_t cap, const wchar_t *src) {
    size_t used, n;
    if (!dst || !cap) return 0;
    if (!src) return 1;
    used = wcslen(dst);
    if (used >= cap - 1) return 0;
    n = wcslen(src);
    if (used + n >= cap) {
        memcpy(dst + used, src, (cap - 1 - used) * sizeof(wchar_t));
        dst[cap - 1] = 0;
        return 0;
    }
    memcpy(dst + used, src, (n + 1) * sizeof(wchar_t));
    return 1;
}
#endif
