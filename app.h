#ifndef RAZER_CONFIG_APP_H
#define RAZER_CONFIG_APP_H

#include <windows.h>
#include "devices.h"

#define KEYS 17
#define MAX_MAP_BUTTONS 16

int discover(void);
int bindDevice(int index);
int connectedPid(void);
int discoveredPid(int index);
const RazerDeviceInfo *activeDeviceInfo(void);
int lastCommandStatus(void);
int probeSensorHook(void); /* 1 confirmed, 0 rejected, -1 inconclusive/busy */
void disconnectDevice(void);
int command(int cls, int cmd, unsigned char *args, int len, unsigned char out[80]);
int receiverCommand(int cls, int cmd, unsigned char *args, int len, unsigned char out[80]);
int receiverVersion(unsigned char out[80]);
int mouseVersion(unsigned char out[80]);
extern wchar_t deviceNames[32][128], devicePaths[32][512];

int readStages(unsigned char table[38]);
int readStagesEx(unsigned char table[38], int *hasStages);
int factoryStageCpi(int index);
int writeStages(unsigned char previous[38], unsigned char desired[38]);
int readActiveStage(int *stage);
int writeActiveStage(int stage);
int readWirelessRateStored(int *rate);
int probePollingCapabilities(int *hasV2, int *hasV2Stored);
int readCharging(int *charging);
int readReceiverConn(int *bitmap);
int readReceiverSlots(int *bitmap);
int readReceiverSlotVersions(unsigned char ver[8]);
int readSetting(int key, int *value);
int writeSetting(int key, int value);
int readCurveThreshold(int mode, int *value);
int writeCurveThreshold(int mode, int value);
int readCustomCurve(float pts[250]);
int writeCustomCurve(const float pts[250]);
int readMapping(int layer, unsigned char ids[8], unsigned char records[8][7]);
int readMappingEx(int layer, int *count, unsigned char ids[MAX_MAP_BUTTONS], unsigned char records[MAX_MAP_BUTTONS][7]);
int copyAssignment(int layer, int target, int source, const unsigned char *expected, const unsigned char *donor);

HWND ui(int id);
int layoutWidth(void);
int layoutHeight(void);
void buildLayout(HWND root, int chinese);
void destroyLayout(void);
void showPage(int page);

#endif
