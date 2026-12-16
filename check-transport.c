/* Compile with devices.c. Its in-memory feature-report peer never opens
   a device, loads hid.dll, or calls SetupAPI. */
#include "transport.c"
#include <stdio.h>

static BYTE sent[REPORT_BYTES];
static int reply, packets, mockOnlyTx = 0;

static BOOLEAN WINAPI simulatedSet(HANDLE h, void *data, ULONG size) {
    if (h != (HANDLE)(ULONG_PTR)1 || size != sizeof sent) return FALSE;
    if (reply >= 6 && reply <= 7) {
        BYTE *report = (BYTE *)data;
        if (report[7] != 0 || report[8] != (packets < 3 ? 0x81 : 0x87) ||
            report[6] != (packets < 3 ? 2 : 4)) return FALSE;
    }
    memcpy(sent, data, size);
    ++packets;
    return TRUE;
}

static BOOLEAN WINAPI simulatedGet(HANDLE h, void *data, ULONG size) {
    BYTE *r = (BYTE *)data;
    if (h != (HANDLE)(ULONG_PTR)1 || size != sizeof sent) return FALSE;
    memcpy(r, sent, size);
    if (reply == 13) {
        /* Only respond on mockOnlyTx (never 0xFF unless explicitly tested). */
        if (sent[2] == mockOnlyTx) {
            r[1] = 2;
            r[9] = 0xaa; r[12] = 0xfc;
        } else if (reply == 14) {
        /* P1-Astra: Short/truncated reply (r[6] < minReplyLen) on status=2 must be rejected with status=-1 */
        r[1] = 2;
        r[6] = 1;
    } else if (reply == 15) {
        /* P1-Astra: Valid shorter 04:86 1-stage reply (r[6]=10 on 80B request); byte 10+ has junk that MUST NOT be copied */
        r[1] = 2;
        r[6] = 10;
        r[19] = 0xEE;
    } else if (reply == 16) {
        /* P1-Astra: r[6] > 80 (81) must be rejected with status=-1 */
        r[1] = 2;
        r[6] = 81;
    } else if (reply == 17) {
        /* P1-Astra: Malformed 0B:86 BUSY (r[6]=1 < 4) must abort immediately without retrying */
        r[1] = 3;
        r[6] = 1;
        r[9] = 0xbb;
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
        /* P1-03: Write gets BUSY on attempt 1, then TIMEOUT (4) on attempt 2 -> must NOT send attempt 3 */
        if (packets == 1) { r[1] = 3; r[9] = 0xbb; }
        else { r[1] = 4; }
    } else if (reply == 11) {
        /* P0-01: Version check replies distinct bytes per TXID */
        r[1] = 2;
        r[9] = 1; r[10] = (sent[2] == RECEIVER_TX) ? 14 : 15; r[11] = (sent[2] == RECEIVER_TX) ? 0 : 9;
    } else if (reply == 12) {
        /* P0-01: Cross-TXID reply must be rejected */
        r[1] = 2;
        r[2] = (sent[2] == MOUSE_TX) ? RECEIVER_TX : MOUSE_TX;
    } else if (reply == 14) {
        /* P1-Astra: Short/truncated reply (r[6] < minReplyLen) on status=2 must be rejected with status=-1 */
        r[1] = 2;
        r[6] = 1;
    } else if (reply == 15) {
        /* P1-Astra: Valid shorter 04:86 1-stage reply (r[6]=10 on 80B request); byte 10+ has junk that MUST NOT be copied */
        r[1] = 2;
        r[6] = 10;
        r[19] = 0xEE;
    } else if (reply == 16) {
        /* P1-Astra: r[6] > 80 (81) must be rejected with status=-1 */
        r[1] = 2;
        r[6] = 81;
    } else if (reply == 17) {
        /* P1-Astra: Malformed 0B:86 BUSY (r[6]=1 < 4) must abort immediately without retrying */
        r[1] = 3;
        r[6] = 1;
        r[9] = 0xbb;
    } else {
        r[1] = reply == 4 ? 4 : reply == 5 ? 5 : 2;
        if (reply == 0) { r[9] = 0xaa; r[12] = 0xfc; }
        if (reply == 3) { r[9] = 0xaa; r[11] ^= 1; }
        if (reply == 6 || (reply == 7 && sent[8] == 0x81)) r[2] ^= 1;
    }
    r[89] = packetXor(r);
    return TRUE;
}

int main(void) {
    int i, foundTx = 0;
    BYTE out[80];
    static const int responses[] = {0, 5, 2, 4, 3, 8, 9};
    static const int expected[]  = {1, 0, 0, -1, -1, -1, 1};
    static const int expPkts[]   = {1, 1, 1, 3, 1, 3, 2};
    active = (HANDLE)(ULONG_PTR)1;
    api.set = simulatedSet;
    api.get = simulatedGet;

    /* P0-01: MOUSE_TX and RECEIVER_TX must be distinct */
    if (MOUSE_TX == RECEIVER_TX || MOUSE_TX != 0x1f || RECEIVER_TX != 0xff) {
        puts("FAIL: TXID constants collided");
        return 10;
    }
    /* P0-01: Wired 00C0 mouseVersion() must actually send and succeed; receiverVersion() must fail */
    activePid = 0xc0; activeDev = lookupRazerDevice(0xc0); activeTx = MOUSE_TX;
    packets = 0; reply = 11;
    if (!mouseVersion(out) || packets != 1 || sent[2] != MOUSE_TX || out[1] != 15 || out[2] != 9) {
        puts("FAIL: wired mouseVersion failed");
        return 11;
    }
    packets = 0;
    if (receiverVersion(out) || packets != 0) {
        puts("FAIL: wired receiverVersion should not send");
        return 12;
    }
    /* P0-01: Wireless 00C1 uses distinct TXIDs for mouse vs receiver, and rejects cross-TXID replies */
    activePid = 0xc1; activeDev = lookupRazerDevice(0xc1); activeTx = MOUSE_TX;
    packets = 0; reply = 11;
    if (!mouseVersion(out) || sent[2] != MOUSE_TX || out[1] != 15) return 13;
    packets = 0;
    if (!receiverVersion(out) || sent[2] != RECEIVER_TX || out[1] != 14) return 14;
    packets = 0; reply = 12;
    if (mouseVersion(out)) return 15;

    for (i = 0; i < 7; i++) {
        packets = 0; reply = responses[i];
        if (probeSensorHook() != expected[i] || packets != expPkts[i] ||
            sent[7] != 11 || sent[8] != 0x86 || sent[9] != 2) {
            printf("FAIL: probe response %d (pkts=%d)\n", reply, packets);
            return 1;
        }
        if (responses[i] == 5 && lastCommandStatus() != 5) {
            puts("FAIL: lastCommandStatus() did not record 5");
            return 16;
        }
    }
    /* Verify write retry on v1.15.09 transient BUSY */
    {
        BYTE a[4] = {1, 13, 0x48, 0xfc};
        packets = 0; reply = 9;
        if (!command(11, 0x86, a, 4, out) || packets != 2 || out[0] != 0xaa) {
            printf("FAIL: write transient BUSY retry (pkts=%d)\n", packets);
            return 5;
        }
        /* P1-03: Write gets BUSY then timeout -> MUST stop at 2 packets, never send 3rd write */
        packets = 0; reply = 10;
        if (command(11, 0x86, a, 4, out) || packets != 2 || lastCommandStatus() != 4) {
            printf("FAIL: write BUSY->timeout sent %d packets (expected 2)\n", packets);
            return 6;
        }
    }
    deviceCount = 2; discoveredPids[0] = 0xc1; discoveredPids[1] = 0xc0;
    if (discoveredPid(-1) || discoveredPid(2) || discoveredPid(0) != 0xc1 || discoveredPid(1) != 0xc0) return 2;
    puts("PASS 14 mock transport, TXID isolation & v1.15.09 BUSY checks; no device access.");

    packets = 0; reply = 6;
    if (respondsOnTx(active, MOUSE_TX) || packets != 6) return 3;
    packets = 0; reply = 7;
    if (!respondsOnTx(active, MOUSE_TX) || packets != 4) return 4;
    puts("PASS 2 mock handshake checks: dual timeout and 00:87 fallback.");

    /* Multi-device TXID probing & generic fallback checks */
    {
        const RazerDeviceInfo *unk = lookupRazerDevice(0x00FF);
        const RazerDeviceInfo *dav3 = lookupRazerDevice(0x00B2);
        const RazerDeviceInfo *v3p = lookupRazerDevice(0x00C1);
        if (findKnownRazerDevice(0x00FF) != NULL || unk->defaultTx != 0x1F ||
            unk->maxDpi != 35000 || unk->maxPollingHz != 8000 ||
            unk->isWireless != 0 || unk->hasHyperPolling != 1 || unk->hasReceiver != 0) {
            puts("FAIL: generic fallback descriptor mismatch");
            return 17;
        }
        if (!dav3 || dav3->isWireless || dav3->hasReceiver || dav3->maxPollingHz != 8000 || dav3->maxDpi != 30000) {
            puts("FAIL: DeathAdder V3 descriptor mismatch");
            return 18;
        }
        /* probeActiveTx finds 0x3F on legacy/alt device and updates activeTx for probeSensorHook */
        reply = 13; mockOnlyTx = 0x3F; foundTx = 0;
        if (!probeActiveTx(active, unk, &foundTx) || foundTx != 0x3F) {
            puts("FAIL: probeActiveTx failed to discover 0x3F");
            return 19;
        }
        activeTx = foundTx;
        if (probeSensorHook() != 1 || sent[2] != 0x3F) {
            puts("FAIL: probeSensorHook did not use activeTx=0x3F");
            return 20;
        }
        /* Asleep wireless device (only 0xFF responds) MUST NOT match probeActiveTx */
        mockOnlyTx = RECEIVER_TX; foundTx = 0;
        if (probeActiveTx(active, v3p, &foundTx)) {
            puts("FAIL: probeActiveTx hijacked 0xFF on wireless device");
            return 21;
        }
        if (!receiverResponds(active)) {
            puts("FAIL: receiverResponds failed when 0xFF replied");
            return 22;
        }
        /* P1-Astra: Unknown PID (0x00FF) refuses writes at transport layer (status 5, 0 packets sent) */
        activePid = 0x00FF; activeDev = lookupRazerDevice(0x00FF); activeTx = MOUSE_TX;
        packets = 0; reply = 11;
        {
            BYTE wargs[2] = {0, 1};
            if (command(0, 0x40, wargs, 2, out) || packets != 0 || lastCommandStatus() != 5) {
                puts("FAIL: unknown PID allowed write command");
                return 23;
            }
        }
        /* P1-Astra: Truncated reply (r[6] < minReplyLen) rejected AND lastCommandStatus() == -1 (never 2!) */
        activePid = 0x00C0; activeDev = lookupRazerDevice(0x00C0); activeTx = MOUSE_TX;
        packets = 0; reply = 14;
        if (mouseVersion(out) || lastCommandStatus() != -1) {
            puts("FAIL: truncated reply accepted or kept status=2");
            return 24;
        }
        /* P1-Astra: Valid shorter 04:86 1-stage reply (r[6]=10) accepted & ONLY 10 bytes copied (out[10]==0) */
        packets = 0; reply = 15;
        {
            BYTE sreq[80] = {1};
            if (!command(4, 0x86, sreq, 80, out) || lastCommandStatus() != 2 || out[10] != 0) {
                puts("FAIL: valid shorter 04:86 reply rejected or copied beyond r[6]");
                return 25;
            }
        }
        /* P1-Astra: r[6] > 80 rejected with status=-1 */
        packets = 0; reply = 16;
        if (mouseVersion(out) || lastCommandStatus() != -1) {
            puts("FAIL: r[6]=81 accepted");
            return 26;
        }
        /* P1-Astra: Malformed 0B:86 BUSY (r[6]=1) aborts immediately without retry (packets==1, status==-1) */
        packets = 0; reply = 17;
        {
            BYTE spiw[4] = {1, 0, 0x40, 0x83};
            if (command(11, 0x86, spiw, 4, out) || packets != 1 || lastCommandStatus() != -1) {
                puts("FAIL: malformed 0B:86 BUSY retried or wrong status");
                return 27;
            }
        }
        activeTx = MOUSE_TX;
    }
    puts("PASS 10 multi-device TXID, unknown read-only, r[6] bounds/copy, BUSY guard & 0xFF isolation checks.");
    return 0;
}
