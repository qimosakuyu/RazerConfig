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
    int hasHyperPolling;
    int hasReceiver;
} RazerDeviceInfo;

/* Returns NULL if the PID is not in the known Razer mouse table. */
const RazerDeviceInfo *findKnownRazerDevice(int pid);

/* Always returns a valid descriptor (generic fallback for unknown VID 0x1532 PIDs). */
const RazerDeviceInfo *lookupRazerDevice(int pid);

#endif
