#include "devices.h"
#include <stddef.h>

/* Active Razer gaming mouse PIDs verified against OpenRazer's razermouse_driver.h.
   Columns: pid, name, defaultTx, maxDpi, maxPollingHz, isWireless, hasHyperPolling, hasReceiver, hasBattery.
   Stock 1K wireless dongles (e.g. 0x00DF/0x00B7/0x00C3/0x00A6/0x00B8/0x00C5/0x00AB/0x00CD/0x00D7/0x00B0/0x00DB/0x00A8)
   cap at 1000 Hz; 8000 Hz wireless requires the HyperPolling dongle (0x00B3), Mouse Dock Pro (0x00A4), or native 8K dongle. */
static const RazerDeviceInfo knownDevices[] = {
    /* Viper series */
    { 0x00E5, L"Viper V4 Pro USB",              0x1F, 50000, 8000, 0, 1, 0, 1 },
    { 0x00E6, L"Viper V4 Pro Wireless",         0x1F, 50000, 8000, 1, 1, 1, 1 },
    { 0x00C0, L"Viper V3 Pro USB",              0x1F, 35000, 1000, 0, 0, 0, 1 },
    { 0x00C1, L"Viper V3 Pro Wireless",         0x1F, 35000, 8000, 1, 1, 1, 1 },
    { 0x00DE, L"Viper V3 Pro SE USB",           0x1F, 35000, 1000, 0, 0, 0, 1 },
    { 0x00DF, L"Viper V3 Pro SE Wireless",      0x1F, 35000, 1000, 1, 0, 1, 1 },
    { 0x00B8, L"Viper V3 HyperSpeed",           0x1F, 30000, 1000, 1, 0, 1, 1 },
    { 0x00A5, L"Viper V2 Pro USB",              0x1F, 30000, 1000, 0, 0, 0, 1 },
    { 0x00A6, L"Viper V2 Pro Wireless",         0x1F, 30000, 1000, 1, 0, 1, 1 },
    { 0x009E, L"Viper Mini SE USB",             0x1F, 30000, 1000, 0, 0, 0, 1 },
    { 0x009F, L"Viper Mini SE Wireless",        0x1F, 30000, 8000, 1, 1, 1, 1 },
    { 0x0091, L"Viper 8KHz",                    0x1F, 20000, 8000, 0, 1, 0, 0 },
    { 0x008A, L"Viper Mini",                    0x1F,  8500, 1000, 0, 0, 0, 0 },
    { 0x007A, L"Viper Ultimate USB",            0x1F, 20000, 1000, 0, 0, 0, 1 },
    { 0x007B, L"Viper Ultimate Wireless",       0x1F, 20000, 1000, 1, 0, 1, 1 },
    { 0x0078, L"Viper",                         0x1F, 16000, 1000, 0, 0, 0, 0 },

    /* DeathAdder series */
    { 0x00BE, L"DeathAdder V4 Pro USB",         0x1F, 45000, 8000, 0, 1, 0, 1 },
    { 0x00BF, L"DeathAdder V4 Pro Wireless",    0x1F, 45000, 8000, 1, 1, 1, 1 },
    { 0x00B2, L"DeathAdder V3",                 0x1F, 30000, 8000, 0, 1, 0, 0 },
    { 0x00B6, L"DeathAdder V3 Pro USB",         0x1F, 30000, 1000, 0, 0, 0, 1 },
    { 0x00B7, L"DeathAdder V3 Pro Wireless",    0x1F, 30000, 1000, 1, 0, 1, 1 },
    { 0x00C2, L"DeathAdder V3 Pro USB (Alt)",   0x1F, 30000, 1000, 0, 0, 0, 1 },
    { 0x00C3, L"DeathAdder V3 Pro Wireless (Alt)", 0x1F, 30000, 1000, 1, 0, 1, 1 },
    { 0x00C4, L"DeathAdder V3 HyperSpeed USB",  0x1F, 26000, 1000, 0, 0, 0, 1 },
    { 0x00C5, L"DeathAdder V3 HyperSpeed",      0x1F, 26000, 1000, 1, 0, 1, 1 },
    { 0x0084, L"DeathAdder V2",                 0x1F, 20000, 1000, 0, 0, 0, 0 },
    { 0x007C, L"DeathAdder V2 Pro USB",         0x1F, 20000, 1000, 0, 0, 0, 1 },
    { 0x007D, L"DeathAdder V2 Pro Wireless",    0x1F, 20000, 1000, 1, 0, 1, 1 },
    { 0x008C, L"DeathAdder V2 Mini",            0x1F,  8500, 1000, 0, 0, 0, 0 },
    { 0x00A1, L"DeathAdder V2 Lite",            0x1F,  6400, 1000, 0, 0, 0, 0 },
    { 0x009C, L"DeathAdder V2 X HyperSpeed",    0x1F, 14000, 1000, 1, 0, 1, 1 },
    { 0x0098, L"DeathAdder Essential (2021)",   0x1F,  6400, 1000, 0, 0, 0, 0 },
    { 0x006E, L"DeathAdder Essential",          0x3F,  6400, 1000, 0, 0, 0, 0 },
    { 0x0071, L"DeathAdder Essential White",    0x3F,  6400, 1000, 0, 0, 0, 0 },
    { 0x005C, L"DeathAdder Elite",              0x3F, 16000, 1000, 0, 0, 0, 0 },

    /* Basilisk series */
    { 0x0099, L"Basilisk V3",                   0x1F, 26000, 1000, 0, 0, 0, 0 },
    { 0x00CB, L"Basilisk V3 35K",               0x1F, 35000, 1000, 0, 0, 0, 0 },
    { 0x00AA, L"Basilisk V3 Pro USB",           0x1F, 30000, 1000, 0, 0, 0, 1 },
    { 0x00AB, L"Basilisk V3 Pro Wireless",      0x1F, 30000, 1000, 1, 0, 1, 1 },
    { 0x00CC, L"Basilisk V3 Pro 35K USB",       0x1F, 35000, 1000, 0, 0, 0, 1 },
    { 0x00CD, L"Basilisk V3 Pro 35K Wireless",  0x1F, 35000, 1000, 1, 0, 1, 1 },
    { 0x00D6, L"Basilisk V3 Pro 35K Phantom USB", 0x1F, 35000, 1000, 0, 0, 0, 1 },
    { 0x00D7, L"Basilisk V3 Pro 35K Phantom",   0x1F, 35000, 1000, 1, 0, 1, 1 },
    { 0x00B9, L"Basilisk V3 X HyperSpeed",      0x1F, 18000, 1000, 1, 0, 1, 1 },
    { 0x00D3, L"Basilisk Mobile USB",           0x1F, 18000, 1000, 0, 0, 0, 1 },
    { 0x00D4, L"Basilisk Mobile Wireless",      0x1F, 18000, 1000, 1, 0, 1, 1 },
    { 0x0085, L"Basilisk V2",                   0x1F, 20000, 1000, 0, 0, 0, 0 },
    { 0x0086, L"Basilisk Ultimate USB",         0x1F, 20000, 1000, 0, 0, 0, 1 },
    { 0x0088, L"Basilisk Ultimate Wireless",    0x1F, 20000, 1000, 1, 0, 1, 1 },
    { 0x0083, L"Basilisk X HyperSpeed",         0x1F, 16000, 1000, 1, 0, 1, 1 },
    { 0x0064, L"Basilisk",                      0x3F, 16000, 1000, 0, 0, 0, 0 },
    { 0x0065, L"Basilisk Essential",            0x3F,  6400, 1000, 0, 0, 0, 0 },

    /* Cobra series */
    { 0x00A3, L"Cobra",                         0x1F,  8500, 1000, 0, 0, 0, 0 },
    { 0x00AF, L"Cobra Pro USB",                 0x1F, 30000, 1000, 0, 0, 0, 1 },
    { 0x00B0, L"Cobra Pro Wireless",            0x1F, 30000, 1000, 1, 0, 1, 1 },
    { 0x00DA, L"Cobra HyperSpeed USB",          0x1F, 26000, 1000, 0, 0, 0, 1 },
    { 0x00DB, L"Cobra HyperSpeed",              0x1F, 26000, 1000, 1, 0, 1, 1 },

    /* Naga series */
    { 0x00A7, L"Naga V2 Pro USB",               0x1F, 30000, 1000, 0, 0, 0, 1 },
    { 0x00A8, L"Naga V2 Pro Wireless",          0x1F, 30000, 1000, 1, 0, 1, 1 },
    { 0x00B4, L"Naga V2 HyperSpeed",            0x1F, 30000, 1000, 1, 0, 1, 1 },
    { 0x008F, L"Naga Pro USB",                  0x1F, 20000, 1000, 0, 0, 0, 1 },
    { 0x0090, L"Naga Pro Wireless",             0x1F, 20000, 1000, 1, 0, 1, 1 },
    { 0x0096, L"Naga X",                        0x1F, 18000, 1000, 0, 0, 0, 0 },
    { 0x008D, L"Naga Left-Handed (2020)",       0x1F, 20000, 1000, 0, 0, 0, 0 },
    { 0x0067, L"Naga Trinity",                  0x3F, 16000, 1000, 0, 0, 0, 0 },

    /* Orochi, Pro Click & others */
    { 0x0094, L"Orochi V2 Wireless",            0x1F, 18000, 1000, 1, 0, 1, 1 },
    { 0x0095, L"Orochi V2 Bluetooth",           0x1F, 18000,  125, 1, 0, 0, 1 },
    { 0x00E0, L"Orochi V2 (2026) Wireless",     0x1F, 18000, 1000, 1, 0, 1, 1 },
    { 0x0080, L"Pro Click USB",                 0x1F, 16000, 1000, 0, 0, 0, 1 },
    { 0x0077, L"Pro Click Wireless",            0x1F, 16000, 1000, 1, 0, 1, 1 },
    { 0x009A, L"Pro Click Mini",                0x1F, 12000, 1000, 1, 0, 1, 1 },
    { 0x00D0, L"Pro Click V2 USB",              0x1F, 30000, 1000, 0, 0, 0, 1 },
    { 0x00D1, L"Pro Click V2 Wireless",         0x1F, 30000, 1000, 1, 0, 1, 1 },
    { 0x00C7, L"Pro Click V2 Vertical USB",     0x1F, 30000, 1000, 0, 0, 0, 1 },
    { 0x00C8, L"Pro Click V2 Vertical",         0x1F, 30000, 1000, 1, 0, 1, 1 },
    { 0x00B3, L"HyperPolling Wireless Dongle",  0x1F, 35000, 8000, 1, 1, 1, 1 },
    { 0x00A4, L"Mouse Dock Pro",                0x1F, 35000, 8000, 1, 1, 1, 1 },

    /* Legacy / classic Razer mice */
    { 0x006C, L"Mamba Elite",                   0x3F, 16000, 1000, 0, 0, 0, 0 },
    { 0x0073, L"Mamba Wireless USB",            0x3F, 16000, 1000, 0, 0, 0, 1 },
    { 0x0072, L"Mamba Wireless",                0x3F, 16000, 1000, 1, 0, 1, 1 },
    { 0x0070, L"Lancehead Wireless USB",        0x3F, 16000, 1000, 0, 0, 0, 1 },
    { 0x006F, L"Lancehead Wireless",            0x3F, 16000, 1000, 1, 0, 1, 1 },
    { 0x0062, L"Atheris",                       0x3F,  7200, 1000, 1, 0, 1, 1 },
    { 0x006B, L"Abyssus Essential",             0x3F,  7200, 1000, 0, 0, 0, 0 }
};

static const RazerDeviceInfo genericDevice = {
    0, L"Razer Mouse", 0x1F, 35000, 8000, 0, 1, 0, 0
};

const RazerDeviceInfo *findKnownRazerDevice(int pid)
{
    size_t i;
    for (i = 0; i < sizeof(knownDevices) / sizeof(knownDevices[0]); ++i) {
        if (knownDevices[i].pid == pid) return &knownDevices[i];
    }
    return NULL;
}

const RazerDeviceInfo *lookupRazerDevice(int pid)
{
    const RazerDeviceInfo *known = findKnownRazerDevice(pid);
    return known ? known : &genericDevice;
}
