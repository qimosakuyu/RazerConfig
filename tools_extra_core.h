/* Pure-C logic for Tools tab: Wake-Up Snapshot Diff Guard & Virtual Center Arc Sandbox.
   Zero Win32 dependency so it can be unit-tested standalone in check-tools-extra.c. */
#ifndef RAZER_CONFIG_TOOLS_EXTRA_CORE_H
#define RAZER_CONFIG_TOOLS_EXTRA_CORE_H

#include <string.h>
#include "settings.h"

#define SNAP_KEYS 17
#define SNAP_STAGES 5

enum {
    SNAP_DIFF_NONE = 0,
    SNAP_DIFF_MATCH = 1,
    SNAP_DIFF_DRIFT = 2,
    SNAP_DIFF_DEVICE_MISMATCH = 3,
    SNAP_DIFF_OFFLINE = 4
};

typedef struct {
    int valid;
    int pid;
    int pairedPid;
    int isWireless;
    int hasStages;
    int stageCount;
    int activeStage;
    int activeStageOK;
    int stageX[SNAP_STAGES];
    int stageY[SNAP_STAGES];
    int keyValid[SNAP_KEYS];
    int keyVal[SNAP_KEYS];
    int fsSupported;
    unsigned char fsFlags;
    unsigned char fsMargin;
    unsigned char fsSpan;
} SnapshotBaseline;

typedef struct {
    int status;
    int driftedCount;
    int missingCount;
    int stageCountDrifted;
    int activeStageDrifted;
    int stageDrifted[SNAP_STAGES]; /* bit 0 = X, bit 1 = Y */
    int keyDrifted[SNAP_KEYS];
    int keyMissing[SNAP_KEYS];
    int fsDrifted;
} SnapshotDiffReport;

static inline int snapReadStageAxis(const unsigned char table[38], int index, int axis) {
    int off = 3 + 7 * index + 1 + 2 * axis;
    if (index < 0 || index >= SNAP_STAGES || axis < 0 || axis > 1) return 0;
    return ((int)table[off] << 8) | (int)table[off + 1];
}

static inline int snapshotCapture(
    SnapshotBaseline *dst,
    int online,
    int pid,
    int pairedPid,
    int isWireless,
    int stagesOK,
    int hasDpiStages,
    const unsigned char table[38],
    int activeStage,
    int activeStageOK,
    const int valid[SNAP_KEYS],
    const int val[SNAP_KEYS],
    int fsSupported,
    unsigned char fsFlags,
    unsigned char fsMargin,
    unsigned char fsSpan)
{
    int i, cnt;
    if (!dst) return 0;
    memset(dst, 0, sizeof(*dst));
    if (!online) return 0;
    dst->valid = 1;
    dst->pid = pid;
    dst->pairedPid = pairedPid;
    dst->isWireless = isWireless ? 1 : 0;
    dst->hasStages = (stagesOK && table != NULL) ? 1 : 0;
    cnt = dst->hasStages ? (hasDpiStages ? (int)table[2] : 1) : 0;
    if (cnt < 0) cnt = 0;
    if (cnt > SNAP_STAGES) cnt = SNAP_STAGES;
    dst->stageCount = cnt;
    dst->activeStage = activeStage;
    dst->activeStageOK = activeStageOK ? 1 : 0;
    for (i = 0; i < cnt; i++) {
        dst->stageX[i] = snapReadStageAxis(table, i, 0);
        dst->stageY[i] = snapReadStageAxis(table, i, 1);
    }
    for (i = 0; i < SNAP_KEYS; i++) {
        dst->keyValid[i] = (valid && valid[i]) ? 1 : 0;
        dst->keyVal[i] = (valid && valid[i] && val) ? val[i] : 0;
    }
    dst->fsSupported = fsSupported ? 1 : 0;
    dst->fsFlags = (unsigned char)(fsFlags & (FS_FLAG_ENABLE | FS_FLAG_ALLOW_8K));
    dst->fsMargin = fsMargin;
    dst->fsSpan = fsSpan;
    return 1;
}

static inline int snapshotCompare(
    const SnapshotBaseline *base,
    int online,
    int pid,
    int pairedPid,
    int stagesOK,
    int hasDpiStages,
    const unsigned char table[38],
    int activeStage,
    int activeStageOK,
    const int valid[SNAP_KEYS],
    const int val[SNAP_KEYS],
    int fsSupported,
    unsigned char fsFlags,
    unsigned char fsMargin,
    unsigned char fsSpan,
    SnapshotDiffReport *out)
{
    int i, curCnt, cmpCnt;
    if (!out) return SNAP_DIFF_NONE;
    memset(out, 0, sizeof(*out));
    if (!base || !base->valid) {
        out->status = SNAP_DIFF_NONE;
        return out->status;
    }
    if (!online) {
        out->status = SNAP_DIFF_OFFLINE;
        return out->status;
    }
    if (base->pid != pid) {
        out->status = SNAP_DIFF_DEVICE_MISMATCH;
        return out->status;
    }
    if (base->pairedPid != 0 && base->pairedPid != pairedPid) {
        out->status = SNAP_DIFF_DEVICE_MISMATCH;
        return out->status;
    }

    if (base->hasStages) {
        if (!stagesOK || !table) {
            out->missingCount++;
        } else {
            curCnt = hasDpiStages ? (int)table[2] : 1;
            if (curCnt < 0) curCnt = 0;
            if (curCnt > SNAP_STAGES) curCnt = SNAP_STAGES;
            if (curCnt != base->stageCount) {
                out->stageCountDrifted = 1;
                out->driftedCount++;
            }
            cmpCnt = base->stageCount < curCnt ? base->stageCount : curCnt;
            for (i = 0; i < cmpCnt; i++) {
                int cx = snapReadStageAxis(table, i, 0);
                int cy = snapReadStageAxis(table, i, 1);
                if (cx != base->stageX[i]) out->stageDrifted[i] |= 1;
                if (cy != base->stageY[i]) out->stageDrifted[i] |= 2;
                if (out->stageDrifted[i]) out->driftedCount++;
            }
            for (i = cmpCnt; i < base->stageCount; i++) {
                out->stageDrifted[i] |= 3;
                out->driftedCount++;
            }
        }
    }
    if (base->activeStageOK) {
        if (!activeStageOK) {
            out->missingCount++;
        } else if (activeStage != base->activeStage) {
            out->activeStageDrifted = 1;
            out->driftedCount++;
        }
    }

    for (i = 0; i < SNAP_KEYS; i++) {
        if (!base->keyValid[i]) continue;
        if (!valid || !valid[i] || !val) {
            out->keyMissing[i] = 1;
            out->missingCount++;
        } else if (val[i] != base->keyVal[i]) {
            out->keyDrifted[i] = 1;
            out->driftedCount++;
        }
    }

    if (base->fsSupported) {
        if (!fsSupported) {
            out->missingCount++;
        } else {
            unsigned char curMask = (unsigned char)(fsFlags & (FS_FLAG_ENABLE | FS_FLAG_ALLOW_8K));
            if (curMask != base->fsFlags || fsMargin != base->fsMargin || fsSpan != base->fsSpan) {
                out->fsDrifted = 1;
                out->driftedCount++;
            }
        }
    }

    out->status = (out->driftedCount > 0) ? SNAP_DIFF_DRIFT : SNAP_DIFF_MATCH;
    return out->status;
}

/* --- Virtual Center Arc Distortion Sandbox (pure-C math, zero hardware writes) --- */
#define VC_REF_RADIUS_MM 110.0f
#define VC_OFFSET_MIN_MM (-15)
#define VC_OFFSET_MAX_MM 15
#define VC_CPI_MIN 100
#define VC_CPI_STEP 50

typedef struct {
    int offsetMm;
    int baseY;
    int maxDpi;
    float xScale;
    int recX;
    int aspectPct;
} VirtualCenterCalc;

static inline int vcClampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static inline int vcStageBoundsOk(int activeStage, int stageCount) {
    return activeStage >= 1 && activeStage <= SNAP_STAGES && activeStage <= stageCount;
}

static inline void vcCompute(int offsetMm, int baseY, int maxDpi, VirtualCenterCalc *out) {
    float scale, rawX;
    int snapped;
    if (!out) return;
    if (maxDpi < VC_CPI_MIN) maxDpi = VC_CPI_MIN;
    offsetMm = vcClampInt(offsetMm, VC_OFFSET_MIN_MM, VC_OFFSET_MAX_MM);
    baseY = vcClampInt(baseY, VC_CPI_MIN, maxDpi);
    scale = VC_REF_RADIUS_MM / (VC_REF_RADIUS_MM + (float)offsetMm);
    rawX = (float)baseY * scale;
    snapped = ((int)(rawX + (float)(VC_CPI_STEP / 2)) / VC_CPI_STEP) * VC_CPI_STEP;
    snapped = vcClampInt(snapped, VC_CPI_MIN, maxDpi);
    out->offsetMm = offsetMm;
    out->baseY = baseY;
    out->maxDpi = maxDpi;
    out->xScale = scale;
    out->recX = snapped;
    out->aspectPct = (int)(scale * 100.0f + 0.5f);
}

#endif
