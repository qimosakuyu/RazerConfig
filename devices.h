#ifndef RAZER_CONFIG_DEVICES_H
#define RAZER_CONFIG_DEVICES_H

#include <wchar.h>

typedef struct {
    int pid;
    const wchar_t *name;
    unsigned char defaultTx;
    int maxDpi;
    int maxPollingHz;
    int isWireless;
    int hasHyperPolling; /* 1 only if this PID natively supports 8K polling (disables legacy 00:05 write fallback). */
    int hasReceiver;
    int hasBattery;      /* 1 if mouse has battery or receiver can proxy battery queries. */
} RazerDeviceInfo;

/* Returns NULL if the PID is not in the known Razer mouse table. */
const RazerDeviceInfo *findKnownRazerDevice(int pid);

/* Always returns a valid descriptor (generic fallback for unknown VID 0x1532 PIDs). */
const RazerDeviceInfo *lookupRazerDevice(int pid);

#endif
