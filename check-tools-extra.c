/* Unit tests for tools_extra_core.h: Snapshot Diff Guard (SB-01..08) & Virtual Center (VC-01..07). */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "tools_extra_core.h"

static int failures = 0;

static void expect(int cond, const char *name) {
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", name);
        failures++;
    }
}

static void initSampleTable(unsigned char tbl[38], int count) {
    int i;
    memset(tbl, 0, 38);
    tbl[0] = 1;
    tbl[1] = 2;
    tbl[2] = (unsigned char)count;
    for (i = 0; i < 5; i++) {
        int cpi = 400 << i;
        int off = 3 + 7 * i;
        tbl[off] = (unsigned char)(i + 1);
        tbl[off + 1] = (unsigned char)(cpi >> 8);
        tbl[off + 2] = (unsigned char)(cpi & 0xFF);
        tbl[off + 3] = (unsigned char)(cpi >> 8);
        tbl[off + 4] = (unsigned char)(cpi & 0xFF);
    }
}

int main(void) {
    SnapshotBaseline base;
    SnapshotDiffReport rep;
    unsigned char tbl[38], tbl2[38];
    int valid[SNAP_KEYS], val[SNAP_KEYS], valid2[SNAP_KEYS], val2[SNAP_KEYS];
    int i;
    VirtualCenterCalc vc;

    initSampleTable(tbl, 5);
    for (i = 0; i < SNAP_KEYS; i++) { valid[i] = 1; val[i] = i + 10; }
    val[0] = 4000;

    /* SB-01: Unpinned baseline returns SNAP_DIFF_NONE */
    memset(&base, 0, sizeof(base));
    snapshotCompare(&base, 1, 0x00C1, 0x00C1, 1, 1, tbl, 2, 1, valid, val, 1, FS_FLAG_ENABLE, 18, 6, &rep);
    expect(rep.status == SNAP_DIFF_NONE, "SB-01 unpinned baseline -> NONE");

    /* SB-02: Capture & exact match */
    expect(snapshotCapture(&base, 1, 0x00C1, 0x00C1, 1, 1, 1, tbl, 2, 1, valid, val, 1, FS_FLAG_ENABLE, 18, 6) == 1,
           "SB-02 capture succeeds");
    snapshotCompare(&base, 1, 0x00C1, 0x00C1, 1, 1, tbl, 2, 1, valid, val, 1, FS_FLAG_ENABLE, 18, 6, &rep);
    expect(rep.status == SNAP_DIFF_MATCH && rep.driftedCount == 0 && rep.missingCount == 0,
           "SB-02 identical state -> MATCH");

    /* SB-03: Polling + LOD + Stage X/Y drift */
    memcpy(tbl2, tbl, sizeof(tbl));
    memcpy(valid2, valid, sizeof(valid));
    memcpy(val2, val, sizeof(val));
    val2[0] = 1000; /* polling dropped 4000 -> 1000 */
    val2[1] = 0;    /* LOD mode changed */
    tbl2[3 + 7 * 1 + 1] = (unsigned char)(1200 >> 8);
    tbl2[3 + 7 * 1 + 2] = (unsigned char)(1200 & 0xFF);
    snapshotCompare(&base, 1, 0x00C1, 0x00C1, 1, 1, tbl2, 2, 1, valid2, val2, 1, FS_FLAG_ENABLE, 18, 6, &rep);
    expect(rep.status == SNAP_DIFF_DRIFT && rep.driftedCount == 3 && rep.keyDrifted[0] && rep.keyDrifted[1] &&
           rep.stageDrifted[1] == 1 && rep.missingCount == 0,
           "SB-03 polling + LOD + stage X drift detected");

    /* SB-04: Stage count & active stage drift */
    memcpy(tbl2, tbl, sizeof(tbl));
    tbl2[2] = 3;
    snapshotCompare(&base, 1, 0x00C1, 0x00C1, 1, 1, tbl2, 1, 1, valid, val, 1, FS_FLAG_ENABLE, 18, 6, &rep);
    expect(rep.status == SNAP_DIFF_DRIFT && rep.stageCountDrifted && rep.activeStageDrifted && rep.driftedCount == 2,
           "SB-04 stageCount + activeStage drift detected");

    /* SB-05: Missing/unread key separated from drift */
    memcpy(valid2, valid, sizeof(valid));
    valid2[2] = 0;
    valid2[3] = 0;
    snapshotCompare(&base, 1, 0x00C1, 0x00C1, 1, 1, tbl, 2, 1, valid2, val, 1, FS_FLAG_ENABLE, 18, 6, &rep);
    expect(rep.status == SNAP_DIFF_MATCH && rep.driftedCount == 0 && rep.missingCount == 2 &&
           rep.keyMissing[2] && rep.keyMissing[3] && !rep.keyDrifted[2],
           "SB-05 missing keys do not trigger false drift");

    /* SB-06: Cross-PID guard */
    snapshotCompare(&base, 1, 0x00C0, 0x00C0, 1, 1, tbl, 2, 1, valid, val, 1, FS_FLAG_ENABLE, 18, 6, &rep);
    expect(rep.status == SNAP_DIFF_DEVICE_MISMATCH, "SB-06 cross-PID -> DEVICE_MISMATCH");

    /* SB-07: Cross-pairedPid guard (dock paired mouse changed) */
    snapshotCompare(&base, 1, 0x00C1, 0x00B6, 1, 1, tbl, 2, 1, valid, val, 1, FS_FLAG_ENABLE, 18, 6, &rep);
    expect(rep.status == SNAP_DIFF_DEVICE_MISMATCH, "SB-07 cross-pairedPid -> DEVICE_MISMATCH");

    /* SB-08: Offline readback & Frame Sync drift */
    snapshotCompare(&base, 0, 0x00C1, 0x00C1, 1, 1, tbl, 2, 1, valid, val, 1, FS_FLAG_ENABLE, 18, 6, &rep);
    expect(rep.status == SNAP_DIFF_OFFLINE, "SB-08a offline -> SNAP_DIFF_OFFLINE");
    snapshotCompare(&base, 1, 0x00C1, 0x00C1, 1, 1, tbl, 2, 1, valid, val, 1, 0, 18, 6, &rep);
    expect(rep.status == SNAP_DIFF_DRIFT && rep.fsDrifted == 1 && rep.driftedCount == 1,
           "SB-08b Frame Sync enable cleared -> fsDrifted");

    /* SB-09: Stage count shrink marks truncated slots for draft refill */
    {
        unsigned char shrunk[38];
        memcpy(shrunk, tbl, sizeof(shrunk));
        shrunk[2] = 2;
        snapshotCompare(&base, 1, 0x00C1, 0x00C1, 1, 1, shrunk, 2, 1, valid, val, 1, FS_FLAG_ENABLE, 18, 6, &rep);
        expect(rep.status == SNAP_DIFF_DRIFT && rep.stageCountDrifted == 1 &&
               rep.stageDrifted[0] == 0 && rep.stageDrifted[1] == 0 &&
               rep.stageDrifted[2] == 3 && (base.stageCount <= 3 || rep.stageDrifted[3] == 3),
               "SB-09 stageCount shrink marks hidden slots for restore");
    }

    /* VC-01: 0 mm center -> X=Y, scale=1.0 */
    vcCompute(0, 800, 35000, &vc);
    expect(vc.offsetMm == 0 && vc.recX == 800 && vc.aspectPct == 100 && fabsf(vc.xScale - 1.0f) < 1e-5f,
           "VC-01 center 0mm symmetric");

    /* VC-02: +10 mm forward -> scale = 110/120 = 0.9167, 800 * 0.9167 = 733.3 -> 750 */
    vcCompute(10, 800, 35000, &vc);
    expect(vc.offsetMm == 10 && vc.recX == 750 && vc.aspectPct == 92 && vc.xScale < 1.0f,
           "VC-02 +10mm forward reduces X CPI");

    /* VC-03: -10 mm rearward -> scale = 110/100 = 1.10, 800 * 1.10 = 880 -> 900 */
    vcCompute(-10, 800, 35000, &vc);
    expect(vc.offsetMm == -10 && vc.recX == 900 && vc.aspectPct == 110 && vc.xScale > 1.0f,
           "VC-03 -10mm rearward increases X CPI");

    /* VC-04: Offset clamped to [-15, +15] */
    vcCompute(99, 1600, 35000, &vc);
    expect(vc.offsetMm == 15 && vc.recX == 1400, "VC-04a +99 clamped to +15mm");
    vcCompute(-99, 1600, 35000, &vc);
    expect(vc.offsetMm == -15 && vc.recX == 1850, "VC-04b -99 clamped to -15mm");

    /* VC-05: Low DPI floor clamp */
    vcCompute(15, 100, 35000, &vc);
    expect(vc.recX == 100, "VC-05 floor clamp >= 100 CPI");

    /* VC-06: High DPI ceiling clamp */
    vcCompute(-15, 35000, 35000, &vc);
    expect(vc.recX == 35000, "VC-06 ceiling clamp <= maxDpi");

    /* VC-07: Stage bounds check */
    expect(!vcStageBoundsOk(0, 5) && vcStageBoundsOk(1, 5) && vcStageBoundsOk(5, 5) &&
           !vcStageBoundsOk(4, 3) && !vcStageBoundsOk(6, 5),
           "VC-07 stage bounds guard");

    if (failures) {
        fprintf(stderr, "check-tools-extra: %d failure(s)\n", failures);
        return 1;
    }
    printf("PASS check-tools-extra (16/16 assertions)\n");
    return 0;
}
