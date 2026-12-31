/* Compile with devices.c. Its in-memory feature-report peer never opens
   a device, loads hid.dll, or calls SetupAPI. */
#include "transport.c"
#include <stdio.h>
#include <stdlib.h>

static BYTE sent[REPORT_BYTES];
static int reply, packets, polls = 0, mockOnlyTx = 0, mockFailSet = 0, mockFailGet = 0;
static int checks = 0;

#define CHECK(cond) do { ++checks; if (!(cond)) { printf("FAIL line %d: %s\n", __LINE__, #cond); exit(1); } } while (0)

static BOOLEAN WINAPI simulatedSet(HANDLE h, void *data, ULONG size) {
    if (h != (HANDLE)(ULONG_PTR)1 || size != sizeof sent) return FALSE;
    if (mockFailSet) return FALSE;
    if (reply >= 6 && reply <= 7) {
        BYTE *report = (BYTE *)data;
        if (report[7] != 0 || report[8] != (packets < 3 ? 0x81 : 0x87) ||
            report[6] != (packets < 3 ? 2 : 4)) return FALSE;
    }
    memcpy(sent, data, size);
    ++packets;
    polls = 0;
    return TRUE;
}

static BOOLEAN WINAPI simulatedGet(HANDLE h, void *data, ULONG size) {
    BYTE *r = (BYTE *)data;
    if (h != (HANDLE)(ULONG_PTR)1 || size != sizeof sent) return FALSE;
    if (mockFailGet) return FALSE;
    memcpy(r, sent, size);
    if (reply == 13) {
        /* Only respond on mockOnlyTx (never 0xFF unless explicitly tested). */
        if (sent[2] == mockOnlyTx) {
            r[1] = 2;
            r[9] = 0xaa; r[12] = 0xfc;
        } else {
            r[1] = 4;
        }
    } else if (reply == 8) {
        /* v1.15.09 persistent BUSY: status=3, out[0]=0xBB */
        r[1] = 3; r[9] = 0xbb;
    } else if (reply == 9) {
        /* v1.15.09 transient BUSY on first attempt, then ACK on second */
        if (packets == 1) { r[1] = 3; r[9] = 0xbb; }
        else { r[1] = 2; r[9] = 0xaa; r[12] = 0xfc; }
    } else if (reply == 10) {
        /* Write gets BUSY on attempt 1, then TIMEOUT (4) on attempt 2 -> must NOT send attempt 3 */
        if (packets == 1) { r[1] = 3; r[9] = 0xbb; }
        else { r[1] = 4; }
    } else if (reply == 11) {
        /* Version check replies distinct bytes per TXID */
        r[1] = 2;
        r[9] = 1; r[10] = (sent[2] == RECEIVER_TX) ? 14 : 15; r[11] = (sent[2] == RECEIVER_TX) ? 0 : 9;
    } else if (reply == 12) {
        /* Cross-TXID reply must be rejected */
        r[1] = 2;
        r[2] = (sent[2] == MOUSE_TX) ? RECEIVER_TX : MOUSE_TX;
    } else if (reply == 14) {
        /* Short/truncated reply (r[6] < minReplyLen) on status=2 must be rejected with status=-2 */
        r[1] = 2;
        r[6] = 1;
    } else if (reply == 15) {
        /* Valid shorter 04:86 1-stage reply (r[6]=10 on 80B request); byte 10+ has junk that MUST NOT be copied */
        r[1] = 2;
        r[6] = 10;
        r[19] = 0xEE;
    } else if (reply == 16) {
        /* r[6] > 80 (81) must be rejected with status=-1 */
        r[1] = 2;
        r[6] = 81;
    } else if (reply == 17) {
        /* Malformed 0B:86 BUSY (r[6]=1 < 4) must abort immediately without retrying */
        r[1] = 3;
        r[6] = 1;
        r[9] = 0xbb;
    } else if (reply == 91) {
        /* L3-seal regression: truncated 07:95 (r[6]=2 < 3) */
        r[1] = 2; r[6] = 2; r[9] = 2;
    } else if (reply == 92) {
        /* L3-seal regression: truncated 02:84 declaring count=2 in r[6]=2 (< 1+2) */
        r[1] = 2; r[6] = 2; r[9] = 2; r[10] = 1;
    } else if (reply == 18) {
        /* Standard Razer BUSY (status 1) on attempt 1, then ACK on attempt 2 */
        if (packets == 1) { r[1] = 1; }
        else { r[1] = 2; if (sent[7] == 11 && sent[8] == 0x86) r[9] = 0xaa; }
    } else if (reply == 19) {
        /* OpenRazer / DAV3 Pro 00:C0 len=1 reply: r[6]=1 with polling mask in r[10] */
        r[1] = 2;
        r[6] = 1;
        r[9] = 0x00;
        r[10] = 0x01;
    } else if (reply == 20) {
        /* Standard BUSY (status 1) on attempt 1, then TIMEOUT (status 4) on attempt 2 */
        if (packets == 1) { r[1] = 1; }
        else { r[1] = 4; }
    } else if (reply == 21) {
        /* Short reply with r[6] = len - 1 (for testing 0B:8B=3, 0B:85=4, 00:C0 len=2 -> 1, len=1 -> 0) */
        r[1] = 2;
        r[6] = sent[6] > 0 ? (BYTE)(sent[6] - 1) : 0;
    } else if (reply == 22) {
        /* 0B:8B short reply r[6]=3 */
        r[1] = 2; r[6] = 3;
    } else if (reply == 23) {
        /* 0B:85 short reply r[6]=4 */
        r[1] = 2; r[6] = 4;
    } else if (reply == 24) {
        /* Standard BUSY with malformed r[6]=81 */
        r[1] = 1; r[6] = 81;
    } else if (reply == 25) {
        /* Status 0 (echoed frame) on first 2 polls, then ACK (status 2) on 3rd poll */
        ++polls;
        r[1] = (polls <= 2) ? 0 : 2;
    } else if (reply == 26) {
        /* Status 0 throughout attempt 1, then ACK (status 2) on attempt 2 */
        ++polls;
        r[1] = (packets == 1) ? 0 : 2;
    } else if (reply == 27) {
        /* Persistent status 0 across all 3 attempts */
        ++polls;
        r[1] = 0;
    } else if (reply == 28) {
        /* Attempt 1: poll 1 returns BUSY (1), later polls return unrelated Synapse cross-talk; attempt 2 returns ACK */
        ++polls;
        if (packets == 1) {
            if (polls == 1) { r[1] = 1; }
            else { r[1] = 2; r[7] = 0x0f; r[8] = 0x03; }
        } else {
            r[1] = 2;
        }
    } else if (reply == 29) {
        /* SET polling (00:05 / 00:40) returns status 2 with r[6] = 0 */
        r[1] = 2; r[6] = 0;
    } else {
        r[1] = reply == 4 ? 4 : reply == 5 ? 5 : 2;
        if (reply == 0) { r[9] = 0xaa; r[12] = 0xfc; }
        if (reply == 3) { r[9] = 0xaa; r[11] ^= 1; }
        if (reply == 6 || (reply == 7 && sent[8] == 0x81)) r[2] ^= 1;
    }
    r[89] = packetXor(r);
    return TRUE;
}

static DWORD mockFailErr = 0;
static int mockClosedHandles = 0;
static BOOL WINAPI mockCloseTransportHandle(HANDLE h) { (void)h; ++mockClosedHandles; return TRUE; }
static BOOLEAN WINAPI failSetWithErr(HANDLE h, PVOID buf, ULONG len) {
    (void)h; (void)buf; (void)len;
    ++packets;
    SetLastError(mockFailErr);
    return FALSE;
}

int main(void) {
    int i, foundTx = 0, st = 0;
    BYTE out[80];
    static const int responses[] = {0, 5, 2, 4, 3, 8, 9};
    static const int expected[]  = {1, 0, 0, -1, -1, -1, 1};
    static const int expPkts[]   = {1, 1, 1, 3, 1, 3, 2};
    active = (HANDLE)(ULONG_PTR)1;
    api.set = simulatedSet;
    api.get = simulatedGet;

    /* TXID isolation */
    { int mouseTx = MOUSE_TX, rxTx = RECEIVER_TX; CHECK(mouseTx != rxTx && mouseTx == 0x1f && rxTx == 0xff); }

    /* Wired 00C0 mouseVersion() succeeds; receiverVersion() refuses & sets lastStatus=0 */
    activePid = 0xc0; activeDev = lookupRazerDevice(0xc0); activeTx = MOUSE_TX;
    packets = 0; reply = 11;
    CHECK(mouseVersion(out) && packets == 1 && sent[2] == MOUSE_TX && out[1] == 15 && out[2] == 9);
    packets = 0;
    CHECK(!receiverVersion(out) && packets == 0 && lastCommandStatus() == 0);

    /* Wireless 00C1 uses distinct TXIDs for mouse vs receiver, and rejects cross-TXID replies */
    activePid = 0xc1; activeDev = lookupRazerDevice(0xc1); activeTx = MOUSE_TX;
    packets = 0; reply = 11;
    CHECK(mouseVersion(out) && sent[2] == MOUSE_TX && out[1] == 15);
    packets = 0;
    CHECK(receiverVersion(out) && sent[2] == RECEIVER_TX && out[1] == 14);
    packets = 0; reply = 12;
    CHECK(!mouseVersion(out) && lastCommandStatus() == -1);

    for (i = 0; i < 7; i++) {
        packets = 0; reply = responses[i];
        CHECK(probeSensorHook() == expected[i] && packets == expPkts[i] &&
              sent[7] == 11 && sent[8] == 0x86 && sent[9] == 2);
        if (responses[i] == 5) CHECK(lastCommandStatus() == 5);
    }

    /* Write retry on v1.15.09 transient BUSY */
    {
        BYTE a[4] = {1, 13, 0x48, 0xfc};
        packets = 0; reply = 9;
        CHECK(commandStatus(11, 0x86, a, 4, out, &st) && packets == 2 && out[0] == 0xaa && st == 2);
        /* Write gets BUSY then timeout -> MUST stop at 2 packets, never send 3rd write */
        packets = 0; reply = 10;
        CHECK(!commandStatus(11, 0x86, a, 4, out, &st) && packets == 2 && st == 4 && lastCommandStatus() == 4);
    }

    /* 0xBB BUSY retry is not inferred for devices without source-confirmed protocol support. */
    {
        BYTE a[4] = {1, 13, 0x48, 0xfc};
        int savedPid = activePid;
        const RazerDeviceInfo *savedDev = activeDev;
        activePid = 0x00C5;
        activeDev = lookupRazerDevice(0x00C5);
        activeTx = MOUSE_TX;
        packets = 0; reply = 9;
        CHECK(!commandStatus(11, 0x86, a, 4, out, &st) && packets == 0 && st == 5);
        activePid = savedPid;
        activeDev = savedDev;
    }

    deviceCount = 2; discoveredPids[0] = 0xc1; discoveredPids[1] = 0xc0;
    CHECK(!discoveredPid(-1) && !discoveredPid(2) && discoveredPid(0) == 0xc1 && discoveredPid(1) == 0xc0);

    packets = 0; reply = 6;
    CHECK(!respondsOnTx(active, MOUSE_TX) && packets == 6);
    packets = 0; reply = 7;
    CHECK(respondsOnTx(active, MOUSE_TX) && packets == 4);

    /* Multi-device TXID probing & generic fallback checks */
    {
        const RazerDeviceInfo *unk = lookupRazerDevice(0x00FF);
        const RazerDeviceInfo *dav3 = lookupRazerDevice(0x00B2);
        const RazerDeviceInfo *dav3p = lookupRazerDevice(0x00B7);
        const RazerDeviceInfo *dav3pu = lookupRazerDevice(0x00B6);
        const RazerDeviceInfo *hp = lookupRazerDevice(0x00B3);
        const RazerDeviceInfo *v3p = lookupRazerDevice(0x00C1);
        CHECK(findKnownRazerDevice(0x00FF) == NULL && unk->defaultTx == 0x1F &&
              unk->pollingProto == POLL_AUTO && unk->maxDpi == 16000 && unk->maxPollingHz == 8000 &&
              unk->caps == 0);
        CHECK(dav3 && !devHasCap(dav3, DEV_WIRELESS | DEV_RECEIVER | DEV_BATTERY) &&
              dav3->pollingProto == POLL_V2_ONLY && devHasCap(dav3, DEV_HYPERPOLLING | DEV_SPI_ALLOW) &&
              dav3->maxPollingHz == 8000 && dav3->maxDpi == 30000);
        CHECK(dav3p && devHasCap(dav3p, DEV_WIRELESS | DEV_RECEIVER | DEV_BATTERY | DEV_SPI_ALLOW) &&
              !devHasCap(dav3p, DEV_HYPERPOLLING | DEV_RX_LED | DEV_DRY_CELL) &&
              dav3p->pollingProto == POLL_AUTO && dav3p->maxPollingHz == 1000);
        CHECK(dav3pu && !devHasCap(dav3pu, DEV_WIRELESS | DEV_RECEIVER) && devHasCap(dav3pu, DEV_BATTERY | DEV_SPI_ALLOW) &&
              dav3pu->maxPollingHz == 1000);
        CHECK(hp && devHasCap(hp, DEV_WIRELESS | DEV_RECEIVER | DEV_BATTERY | DEV_HYPERPOLLING | DEV_RX_POLLING_PROXY | DEV_RX_LED) && !devHasCap(hp, DEV_SPI_ALLOW) &&
              hp->pollingProto == POLL_V2_ONLY && hp->maxPollingHz == 8000 && hp->maxDpi == 35000);
        {
            const RazerDeviceInfo *dock = lookupRazerDevice(0x00A4);
            const RazerDeviceInfo *v3pse = lookupRazerDevice(0x00DF);
            const RazerDeviceInfo *bt = lookupRazerDevice(0x0095);
            const RazerDeviceInfo *v4p = lookupRazerDevice(0x00E5);
            CHECK(dock && devHasCap(dock, DEV_WIRELESS | DEV_RECEIVER | DEV_BATTERY | DEV_HYPERPOLLING | DEV_RX_POLLING_PROXY | DEV_RX_LED) && !devHasCap(dock, DEV_SPI_ALLOW) &&
                  dock->pollingProto == POLL_V2_ONLY && dock->maxPollingHz == 8000 && dock->maxDpi == 35000);
            CHECK(v3pse && devHasCap(v3pse, DEV_WIRELESS | DEV_RECEIVER | DEV_BATTERY | DEV_SPI_ALLOW) &&
                  !devHasCap(v3pse, DEV_HYPERPOLLING | DEV_RX_LED | DEV_DRY_CELL) &&
                  v3pse->pollingProto == POLL_AUTO && v3pse->maxPollingHz == 1000 && v3pse->maxDpi == 35000);
            CHECK(bt && bt->pollingProto == POLL_BT_FIXED && bt->maxPollingHz == 125 &&
                  devHasCap(bt, DEV_WIRELESS | DEV_BATTERY | DEV_DRY_CELL | DEV_BLUETOOTH) &&
                  !devHasCap(bt, DEV_RECEIVER | DEV_SPI_ALLOW) && !devCanQueryCharge(bt));
            CHECK(v4p && !devHasCap(v4p, DEV_SPI_ALLOW) && devHasCap(v4p, DEV_HYPERPOLLING));
        }

        /* probeActiveTx finds 0x3F on legacy/alt device and updates activeTx for probeSensorHook */
        reply = 13; mockOnlyTx = 0x3F; foundTx = 0;
        CHECK(probeActiveTx(active, unk, &foundTx) && foundTx == 0x3F);
        activeTx = foundTx;
        CHECK(probeSensorHook() == 1 && sent[2] == 0x3F);

        /* Asleep wireless device (only 0xFF responds) MUST NOT match probeActiveTx */
        mockOnlyTx = RECEIVER_TX; foundTx = 0;
        CHECK(!probeActiveTx(active, v3p, &foundTx));
        CHECK(receiverResponds(active));

        /* Unknown PID (0x00FF) refuses writes and blocks ALL 0B:86 ops (including op=2) with 0 packets */
        activePid = 0x00FF; activeDev = lookupRazerDevice(0x00FF); activeTx = MOUSE_TX;
        packets = 0; reply = 11;
        {
            BYTE wargs[2] = {0, 1};
            BYTE spiW[4] = {1, 13, 0x48, 0xfc};
            BYTE spiR[4] = {2, 13, 0x48, 0};
            CHECK(!commandStatus(0, 0x40, wargs, 2, out, &st) && packets == 0 && st == 5);
            CHECK(!commandStatus(11, 0x86, spiW, 4, out, &st) && packets == 0 && st == 5);
            /* Unknown PID lacks DEV_SPI_ALLOW -> 0B:86 read also blocked at transport layer with 0 packets */
            CHECK(!commandStatus(11, 0x86, spiR, 4, out, &st) && packets == 0 && st == 5);
        }

        /* Truncated reply (r[6] < minReplyLen) rejected with ST_SHORT_REPLY (-2), never 2 or -1 */
        activePid = 0x00C0; activeDev = lookupRazerDevice(0x00C0); activeTx = MOUSE_TX;
        packets = 0; reply = 14;
        CHECK(!mouseVersion(out) && lastCommandStatus() == -2);

        /* Valid shorter 04:86 1-stage reply (r[6]=10) accepted & ONLY 10 bytes copied (pre-filled 0xCC cleared to 0) */
        memset(out, 0xCC, sizeof out);
        packets = 0; reply = 15;
        {
            BYTE sreq[80] = {1};
            CHECK(commandStatus(4, 0x86, sreq, 80, out, &st) && st == 2 && out[10] == 0 && out[19] == 0);
        }

        /* r[6] > 80 rejected with ST_IO_ERROR (-1) */
        packets = 0; reply = 16;
        CHECK(!mouseVersion(out) && lastCommandStatus() == -1);

        /* Malformed 0B:86 BUSY (r[6]=1) on source-confirmed wireless PID 00C1 aborts immediately. */
        activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1); activeTx = MOUSE_TX;
        packets = 0; reply = 17;
        {
            BYTE spiw[4] = {1, 0, 0x40, 0x83};
            CHECK(!commandStatus(11, 0x86, spiw, 4, out, &st) && packets == 1 && st == -1);
        }

        /* Ambiguous BUSY on SET is inconclusive: never resend; GET may safely retry. */
        activePid = 0x00B7; activeDev = lookupRazerDevice(0x00B7); activeTx = MOUSE_TX;
        {
            BYTE pargs[2] = {0, 1};
            packets = 0; reply = 18;
            CHECK(!commandStatus(0, 0x40, pargs, 2, out, &st) && packets == 1 && st == 1);
            packets = 0; reply = 20;
            CHECK(!commandStatus(0, 0x40, pargs, 2, out, &st) && packets == 1 && st == 1);
            packets = 0; reply = 24;
            CHECK(!commandStatus(0, 0x40, pargs, 2, out, &st) && packets == 1 && st == -1);
            packets = 0; reply = 18;
            CHECK(commandStatus(0, 0x85, pargs, 2, out, &st) && packets == 2 && st == 2);
        }

        /* OpenRazer / DAV3 Pro 00:C0 len=1 reply preserves rate mask in out[1]; len=2 with r[6]=1 rejected as -2 */
        {
            BYTE q1[1] = {0}, q2[2] = {0, 0};
            packets = 0; reply = 19;
            CHECK(commandStatus(0, 0xc0, q1, 1, out, &st) && st == 2 && out[1] == 0x01);
            packets = 0; reply = 19;
            CHECK(!commandStatus(0, 0xc0, q2, 2, out, &st) && st == -2);
            packets = 0; reply = 21;
            CHECK(!commandStatus(0, 0xc0, q1, 1, out, &st) && st == -2);
        }

        /* Short replies on 0B:8B (r[6]=3) and 0B:85 (r[6]=4) rejected with -2 */
        {
            BYTE lmode[4] = {0, 4, 0, 0}, lpair[11] = {0, 4};
            packets = 0; reply = 22;
            CHECK(!commandStatus(11, 0x8b, lmode, 4, out, &st) && st == -2);
            packets = 0; reply = 23;
            CHECK(!commandStatus(11, 0x85, lpair, 11, out, &st) && st == -2);
        }

        /* Real I/O failures (api.set / api.get returning FALSE) produce status == -1 */
        {
            BYTE q1[1] = {0};
            mockFailSet = 1; packets = 0; reply = 11;
            CHECK(!commandStatus(0, 0x85, q1, 1, out, &st) && packets == 0 && st == -1);
            mockFailSet = 0; mockFailGet = 1; packets = 0;
            CHECK(!commandStatus(0, 0x85, q1, 1, out, &st) && packets == 1 && st == -1);
            mockFailGet = 0;
        }

        /* receiverCommandStatus on non-receiver device returns 0 and status 0 */
        activePid = 0x00B6; activeDev = lookupRazerDevice(0x00B6); activeTx = MOUSE_TX;
        {
            BYTE a[1] = {0};
            CHECK(!receiverCommandStatus(7, 0x90, a, 1, out, &st) && st == 0);
        }

        /* L3 T1: buildTxCandidates filters NULL, 0, 0xFF, deduplicates 0x3F, keeps custom TXID first */
        {
            int c[3] = {0};
            RazerDeviceInfo d0 = { 0x00C1, L"Zero", 0x00, POLL_V2_ONLY, 35000, 8000, DEV_WIRELESS | DEV_RECEIVER | DEV_BATTERY | DEV_HYPERPOLLING };
            RazerDeviceInfo df = { 0x00C1, L"Rx",   0xFF, POLL_V2_ONLY, 35000, 8000, DEV_WIRELESS | DEV_RECEIVER | DEV_BATTERY | DEV_HYPERPOLLING };
            RazerDeviceInfo d3 = { 0x006E, L"Alt",  0x3F, POLL_AUTO, 6400, 1000, 0 };
            RazerDeviceInfo d5 = { 0x00AA, L"Cust", 0x5F, POLL_AUTO, 30000, 1000, DEV_BATTERY };
            CHECK(buildTxCandidates(NULL, c) == 2 && c[0] == 0x1F && c[1] == 0x3F);
            CHECK(buildTxCandidates(&d0, c) == 2 && c[0] == 0x1F && c[1] == 0x3F);
            CHECK(buildTxCandidates(&df, c) == 2 && c[0] == 0x1F && c[1] == 0x3F);
            CHECK(buildTxCandidates(&d3, c) == 2 && c[0] == 0x3F && c[1] == 0x1F);
            CHECK(buildTxCandidates(&d5, c) == 3 && c[0] == 0x5F && c[1] == 0x1F && c[2] == 0x3F);
        }

        /* L3 T2/T3: 0B:86 standard BUSY (r[1]==1) does not retry for op=1 write, but retries for op=2 read; invalid op/len rejected */
        activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1); activeTx = MOUSE_TX;
        {
            BYTE badLen[3] = {1, 0, 0}, badOp[4] = {0, 0, 0, 0};
            BYTE wr[4] = {1, 0, 0x10, 0}, rd[4] = {2, 0, 0x10, 0};
            packets = 0; reply = 20;
            CHECK(!commandStatus(11, 0x86, badLen, 3, out, &st) && packets == 0 && st == 5);
            CHECK(!commandStatus(11, 0x86, badOp, 4, out, &st) && packets == 0 && st == 5);
            packets = 0; reply = 20;
            CHECK(!commandStatus(11, 0x86, wr, 4, out, &st) && packets == 1 && st == 1 && lastCommandStatus() == 1);
            packets = 0; reply = 20;
            CHECK(!commandStatus(11, 0x86, rd, 4, out, &st) && packets == 3 && st == 4 && lastCommandStatus() == 4);
            packets = 0; reply = 24;
            CHECK(!commandStatus(11, 0x86, wr, 4, out, &st) && packets == 1 && st == -1);
            packets = 0; reply = 24;
            CHECK(!commandStatus(11, 0x86, rd, 4, out, &st) && packets == 1 && st == -1);
        }

        /* L3 T4: receiverCommandStatus on hasReceiver==1 (0x00C1 & 0x00B3) uses TXID=0xFF */
        {
            BYTE a[4] = {0};
            activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1);
            packets = 0; reply = 11;
            CHECK(receiverCommandStatus(0, 0x87, a, 4, out, &st) && sent[2] == RECEIVER_TX && st == 2 && lastCommandStatus() == 2);
            activePid = 0x00B3; activeDev = lookupRazerDevice(0x00B3);
            packets = 0; reply = 11;
            CHECK(receiverCommandStatus(0, 0x87, a, 4, out, &st) && sent[2] == RECEIVER_TX && st == 2);
        }

        /* L3 T5: 00:C0 len=1 r[6]=1 only copies 2 bytes (out[2] stays 0) */
        {
            BYTE q1[1] = {0};
            memset(out, 0xCC, sizeof out);
            packets = 0; reply = 19;
            CHECK(commandStatus(0, 0xc0, q1, 1, out, &st) && st == 2 && out[1] == 0x01 && out[2] == 0);
        }

        /* L3 T6: 0B:86 Frame Sync op=0x10/0x11/0x12 + stock echo + unknown PID */
        {
            BYTE fsSet[6] = {0x10, 0x45, 18, 0, 0, 10};
            BYTE fsGet[25] = {0x11};
            BYTE fsRst[4] = {0x12, 0, 0, 0};
            activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1); activeTx = MOUSE_TX;
            packets = 0; reply = 0;
            CHECK(commandStatus(11, 0x86, fsSet, 6, out, &st) && st == 2 && out[0] == 0xaa);
            packets = 0; reply = 0;
            CHECK(commandStatus(11, 0x86, fsGet, 25, out, &st) && st == 2 && out[0] == 0xaa);
            packets = 0; reply = 0;
            CHECK(commandStatus(11, 0x86, fsRst, 4, out, &st) && st == 2 && out[0] == 0xaa);
            packets = 0; reply = 2;
            CHECK(!commandStatus(11, 0x86, fsGet, 25, out, &st) && st == 5);
            /* P1-09: Unknown PID (0x00FF), Gen-3 PIDs (0x00E5/0x00E6) & unverified shared 8K proxies (0x00B3/0x00A4) emit 0 packets for ALL 0B:86 ops */
            {
                unsigned short blockedPids[8] = {0x00FF, 0x00E5, 0x00E6, 0x00B3, 0x00A4, 0x0095, 0x00EA, 0x00F1};
                BYTE spiW2[4] = {1, 13, 0x48, 0xfc};
                BYTE spiR2[4] = {2, 13, 0x48, 0};
                int bi;
                for (bi = 0; bi < 8; bi++) {
                    activePid = blockedPids[bi]; activeDev = lookupRazerDevice(activePid);
                    packets = 0; reply = 0;
                    CHECK(!commandStatus(11, 0x86, spiW2, 4, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, spiR2, 4, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, fsSet, 6, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, fsGet, 25, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, fsRst, 4, out, &st) && packets == 0 && st == 5);
                }
            }
            /* PAW3399 (DEV_SPI_PAW3399): allow 0D:48, 00:40, 07:42; block PAW3950-only regs & Frame Sync */
            {
                unsigned short pawPids[6] = {0x007A, 0x007B, 0x007C, 0x007D, 0x0084, 0x0091};
                BYTE syncW[4] = {1, 13, 0x48, 0xdc}, syncR[4] = {2, 13, 0x48, 0};
                BYTE restW[4] = {1, 0, 0x40, 0x80}, restR[4] = {2, 0, 0x40, 0};
                BYTE fpsW[4]  = {1, 7, 0x42, 0x2f}, fpsR[4]  = {2, 7, 0x42, 0};
                BYTE badDown[4] = {1, 5, 0x44, 0x40}, badFps2[4] = {2, 6, 0x62, 0}, badAng[4] = {2, 0, 0x56, 0};
                int si;
                for (si = 0; si < 6; si++) {
                    activePid = pawPids[si]; activeDev = lookupRazerDevice(activePid);
                    packets = 0; reply = 0;
                    CHECK(!commandStatus(11, 0x86, badDown, 4, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, badFps2, 4, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, badAng, 4, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, fsSet, 6, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, fsGet, 25, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, fsRst, 4, out, &st) && packets == 0 && st == 5);
                    packets = 0; reply = 0; CHECK(probeSensorHook() == 1 && sent[10] == 13 && sent[11] == 0x48);
                    packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, syncW, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                    packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, syncR, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                    packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, restW, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                    packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, restR, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                    packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, fpsW, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                    packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, fpsR, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                }
            }
            /* Focus X 26K (DEV_SPI_FOCUSX26K): allow 00:40, 07:42, 06:62; block 0D:48, PAW3950 regs & Frame Sync */
            {
                unsigned short fxPids[2] = {0x00C4, 0x00C5};
                BYTE restW[4] = {1, 0, 0x40, 0x80}, restR[4] = {2, 0, 0x40, 0};
                BYTE fps1W[4] = {1, 7, 0x42, 0x29}, fps2W[4] = {1, 6, 0x62, 0x20};
                BYTE badSync[4] = {2, 13, 0x48, 0}, badDown[4] = {1, 5, 0x44, 0x40}, badAng[4] = {2, 0, 0x56, 0};
                int si;
                for (si = 0; si < 2; si++) {
                    activePid = fxPids[si]; activeDev = lookupRazerDevice(activePid);
                    packets = 0; reply = 0;
                    CHECK(!commandStatus(11, 0x86, badSync, 4, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, badDown, 4, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, badAng, 4, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, fsSet, 6, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, fsGet, 25, out, &st) && packets == 0 && st == 5);
                    CHECK(!commandStatus(11, 0x86, fsRst, 4, out, &st) && packets == 0 && st == 5);
                    packets = 0; reply = 0; CHECK(probeSensorHook() == 1 && sent[10] == 0 && sent[11] == 0x40);
                    packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, restW, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                    packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, restR, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                    packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, fps1W, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                    packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, fps2W, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                }
            }
            /* PMW3389 (DEV_SPI_PMW3389, 0x0078): bank=0 reg in {0x10,0x11,0x42,0x63}, op in {1,2,3,4,0x1F}, op=2 requires val==0 */
            {
                BYTE pW[4] = {1, 0, 0x11, 0x05}, pR[4] = {2, 0, 0x11, 0}, pClr[4] = {3, 0, 0, 0}, pQry[4] = {4, 0, 0, 0};
                BYTE badBank[4] = {2, 13, 0x48, 0}, badReg[4] = {2, 0, 0x20, 0}, badVal[4] = {2, 0, 0x11, 1};
                BYTE authQ[17] = {0x1F};
                activePid = 0x0078; activeDev = lookupRazerDevice(activePid);
                packets = 0; reply = 0;
                CHECK(!commandStatus(11, 0x86, badBank, 4, out, &st) && packets == 0 && st == 5);
                CHECK(!commandStatus(11, 0x86, badReg, 4, out, &st) && packets == 0 && st == 5);
                CHECK(!commandStatus(11, 0x86, badVal, 4, out, &st) && packets == 0 && st == 5);
                CHECK(!commandStatus(11, 0x86, fsSet, 6, out, &st) && packets == 0 && st == 5);
                CHECK(!commandStatus(11, 0x86, fsGet, 25, out, &st) && packets == 0 && st == 5);
                CHECK(!commandStatus(11, 0x86, fsRst, 4, out, &st) && packets == 0 && st == 5);
                packets = 0; reply = 0; CHECK(probeSensorHook() == 1 && sent[10] == 0 && sent[11] == 0x11);
                packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, pW, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, pR, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, pClr, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, pQry, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
                packets = 0; reply = 0; CHECK(commandStatus(11, 0x86, authQ, 17, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
            }
            activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1);
        }

        activeTx = MOUSE_TX;
    }
        /* L3 T7: op=0x1F */
    { unsigned short ok[3]={0x00C1,0x0091,0x00C5}, no[5]={0x00FF,0x00E5,0x00E6,0x00B3,0x00A4}; BYTE q[17]={0x1F},b16[16]={0x1F},b4[4]={0x1F}; int j;
      for(j=0;j<3;j++){activePid=ok[j];activeDev=lookupRazerDevice(activePid);packets=0;reply=0;CHECK(commandStatus(11,0x86,q,17,out,&st)&&packets==1&&st==2&&out[0]==0xaa);packets=0;reply=0;CHECK(!commandStatus(11,0x86,b16,16,out,&st)&&packets==0);CHECK(!commandStatus(11,0x86,b4,4,out,&st)&&packets==0);packets=0;reply=2;CHECK(!commandStatus(11,0x86,q,17,out,&st)&&packets==1&&st==5);packets=0;reply=21;CHECK(!commandStatus(11,0x86,q,17,out,&st)&&packets==1&&st==-2);}
      for(j=0;j<5;j++){activePid=no[j];activeDev=lookupRazerDevice(activePid);packets=0;reply=0;CHECK(!commandStatus(11,0x86,q,17,out,&st)&&packets==0&&st==5);}
      activePid=0x00C1;activeDev=lookupRazerDevice(activePid); }
    /* Wave-2 wireless status-0, cross-talk BUSY preservation, and 00:05/00:40 zero-len ACK */
    {
        BYTE p5[1] = {2}, p40[2] = {0, 16};
        activePid = 0x00DF; activeDev = lookupRazerDevice(0x00DF);
        packets = 0; reply = 25;
        CHECK(commandStatus(0, 5, p5, 1, out, &st) && packets == 1 && st == 2);
        /* Ambiguous status 0/1 after SET: return inconclusive, never resend the write. */
        packets = 0; reply = 26;
        CHECK(!commandStatus(0, 5, p5, 1, out, &st) && packets == 1 && st == 0);
        packets = 0; reply = 27;
        CHECK(!commandStatus(0, 5, p5, 1, out, &st) && packets == 1 && st == 0);
        packets = 0; reply = 28;
        CHECK(!commandStatus(0, 5, p5, 1, out, &st) && packets == 1 && st == 1);
        /* Read-only requests may retry those statuses and then accept the matching ACK. */
        packets = 0; reply = 26;
        CHECK(commandStatus(0, 0x85, p5, 1, out, &st) && packets == 2 && st == 2);
        packets = 0; reply = 28;
        CHECK(commandStatus(0, 0x85, p5, 1, out, &st) && packets == 2 && st == 2);
        packets = 0; reply = 29;
        CHECK(commandStatus(0, 5, p5, 1, out, &st) && packets == 1 && st == 2);
        activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1);
        packets = 0; reply = 29;
        CHECK(commandStatus(0, 0x40, p40, 2, out, &st) && packets == 1 && st == 2);
    }
    /* 0x00B3 / 0x00A4 dynamic livehook proxy verification: locked by default, unlocks only after 0B:86 0xAA probe */
    {
        unsigned short proxyPids[2] = {0x00B3, 0x00A4};
        BYTE spiW[4] = {1, 13, 0x48, 0xfc}, spiR[4] = {2, 13, 0x48, 0};
        BYTE fsSet[6] = {0x10, 1, 18, 0, 0, 0}, fsGet[25] = {0x11}, fsRst[4] = {0x12, 0, 0, 0};
        BYTE authQ[17] = {0x1F};
        int pi;
        for (pi = 0; pi < 2; pi++) {
            activePid = proxyPids[pi]; activeDev = lookupRazerDevice(activePid);
            proxySpiVerifiedPid = 0;
            /* Unverified proxy still blocks all 0B:86 with 0 packets */
            packets = 0; reply = 0;
            CHECK(!commandStatus(11, 0x86, spiW, 4, out, &st) && packets == 0 && st == 5);
            CHECK(!commandStatus(11, 0x86, fsSet, 6, out, &st) && packets == 0 && st == 5);
            CHECK(!commandStatus(11, 0x86, authQ, 17, out, &st) && packets == 0 && st == 5);
            /* Stock / unpatched mouse behind proxy: probe returns 0 and keeps SPI locked */
            packets = 0; reply = 5;
            CHECK(probeSensorHook() == 0 && packets == 1);
            packets = 0; reply = 0;
            CHECK(!commandStatus(11, 0x86, spiW, 4, out, &st) && packets == 0 && st == 5);
            /* Patched mouse behind proxy: probe returns 1 (0xAA) and unlocks full SPI + Frame Sync + Auth */
            CHECK(!proxySpiVerified());
            packets = 0; reply = 0;
            CHECK(probeSensorHook() == 1 && packets == 1 && sent[10] == 13 && sent[11] == 0x48 && proxySpiVerified());
            packets = 0; reply = 0;
            CHECK(commandStatus(11, 0x86, spiW, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
            packets = 0; reply = 0;
            CHECK(commandStatus(11, 0x86, spiR, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
            packets = 0; reply = 0;
            CHECK(commandStatus(11, 0x86, fsSet, 6, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
            packets = 0; reply = 0;
            CHECK(commandStatus(11, 0x86, fsGet, 25, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
            packets = 0; reply = 0;
            CHECK(commandStatus(11, 0x86, fsRst, 4, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
            packets = 0; reply = 0;
            CHECK(commandStatus(11, 0x86, authQ, 17, out, &st) && packets == 1 && st == 2 && out[0] == 0xaa);
            /* Re-probing a failed/swapped mouse immediately re-locks SPI */
            packets = 0; reply = 5;
            CHECK(probeSensorHook() == 0 && packets == 1 && !proxySpiVerified());
            packets = 0; reply = 0;
            CHECK(!commandStatus(11, 0x86, spiW, 4, out, &st) && packets == 0 && st == 5);
        }
        activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1);
    }
    /* Wave-3 Audit Regressions: 0B:86 read-only BUSY retry vs write non-retry, rateOnlyPacket bounds */
    {
        BYTE spiR[4] = {2, 13, 0x48, 0}, spiW[4] = {1, 13, 0x48, 0xfc};
        BYTE fsGet[25] = {0x11}, fsSet[6] = {0x10, 1, 18, 0, 0, 0}, authQ[17] = {0x1F};
        BYTE oneByte[1] = {0};
        activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1); activeTx = MOUSE_TX;
        packets = 0; reply = 18; CHECK(commandStatus(11, 0x86, spiR, 4, out, &st) && packets == 2 && st == 2 && out[0] == 0xaa);
        packets = 0; reply = 18; CHECK(commandStatus(11, 0x86, fsGet, 25, out, &st) && packets == 2 && st == 2 && out[0] == 0xaa);
        packets = 0; reply = 18; CHECK(commandStatus(11, 0x86, authQ, 17, out, &st) && packets == 2 && st == 2 && out[0] == 0xaa);
        packets = 0; reply = 18; CHECK(!commandStatus(11, 0x86, spiW, 4, out, &st) && packets == 1 && st == 1);
        packets = 0; reply = 18; CHECK(!commandStatus(11, 0x86, fsSet, 6, out, &st) && packets == 1 && st == 1);
        activePid = 0x00B3; activeDev = lookupRazerDevice(0x00B3); proxySpiVerifiedPid = 0;
        packets = 0; reply = 18; CHECK(probeSensorHook() == 1 && packets == 2 && proxySpiVerified());
        activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1);
        CHECK(!proxySpiVerified());
        CHECK(!rateOnlyPacket(0x00F1, 0x40, 0, NULL));
        CHECK(!rateOnlyPacket(0x00F1, 0x40, 1, oneByte));
        CHECK(!rateOnlyPacket(0x00F1, 0x40, 2, NULL));
        /* L3-seal regressions: 07:95 requires 3B; 02:84 requires 1+count B */
        {
            BYTE ledQ[3] = {0}, mapQ[80] = {0};
            activePid = 0x00E6; activeDev = lookupRazerDevice(0x00E6);
            packets = 0; reply = 91;
            CHECK(!receiverCommandStatus(7, 0x95, ledQ, 3, out, &st) && st == -2);
            packets = 0; reply = 11;
            CHECK(receiverCommandStatus(7, 0x95, ledQ, 3, out, &st) && st == 2);
            activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1);
            packets = 0; reply = 92;
            CHECK(!commandStatus(2, 0x84, mapQ, 80, out, &st) && st == -2);
        }
    }
    /* R3_IO_ERR_CLASSIFY + R4_HANDLE_CLOSE: -3 keeps handle, -4 disconnect closes handle once, -4 invalid handle does not close */
    {
        BOOLEAN (WINAPI *savedSet)(HANDLE, PVOID, ULONG) = api.set;
        BOOL (WINAPI *savedClose)(HANDLE) = closeTransportHandle;
        HANDLE savedActive = active;
        int savedPid = activePid;
        const RazerDeviceInfo *savedDev = activeDev;
        BYTE req[1] = {0};
        api.set = failSetWithErr;
        closeTransportHandle = mockCloseTransportHandle;
        activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1); active = (HANDLE)(ULONG_PTR)1;
        mockFailErr = ERROR_ACCESS_DENIED; mockClosedHandles = 0;
        packets = 0; st = 0;
        CHECK(!commandStatus(0, 0x81, req, 1, out, &st) && st == ST_ACCESS_DENIED && packets == 1 && active != INVALID_HANDLE_VALUE && mockClosedHandles == 0);
        mockFailErr = ERROR_DEVICE_NOT_CONNECTED; mockClosedHandles = 0;
        packets = 0; st = 0;
        CHECK(!commandStatus(0, 0x81, req, 1, out, &st) && st == ST_DISCONNECTED && packets == 1 && active == INVALID_HANDLE_VALUE && activePid == 0 && mockClosedHandles == 1);
        activePid = 0x00C1; activeDev = lookupRazerDevice(0x00C1); active = (HANDLE)(ULONG_PTR)1;
        mockFailErr = ERROR_INVALID_HANDLE; mockClosedHandles = 0;
        packets = 0; st = 0;
        CHECK(!commandStatus(0, 0x81, req, 1, out, &st) && st == ST_DISCONNECTED && packets == 1 && active == INVALID_HANDLE_VALUE && activePid == 0 && mockClosedHandles == 0);
        api.set = savedSet; closeTransportHandle = savedClose; active = savedActive; activePid = savedPid; activeDev = savedDev;
    }
    printf("PASS %d mock transport, TXID isolation, unknown read-only, short-reply (-2), I/O (-1) & BUSY checks.\n", checks);
    return 0;
}
