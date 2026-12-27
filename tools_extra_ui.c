/* Tools tab UI glue: Wake-Up Anti-Amnesia Snapshot Diff Guard & Virtual Center Arc Sandbox.
   Included by main.c right after diagnostics.c. Zero direct HID writes. */
#include <math.h>
#include "tools_extra_core.h"

static SnapshotBaseline snapBaseline;
static SnapshotDiffReport snapLastReport;
static int vcOffsetMm = 0;
static int vcCanvasRegistered = 0;
static int vcDragging = 0;

static void renderToolsExtra(void);

static const wchar_t *snapKeyName(int k) {
    switch (k) {
    case 0:  return tr(L"Polling", L"回报率");
    case 1:  return tr(L"LOD Mode", L"静默高度模式");
    case 2:  return tr(L"Sensor FPS", L"传感器帧率");
    case 3:  return tr(L"Motion Sync", L"动作同步");
    case 4:  return tr(L"CPI Downshift", L"CPI 降档");
    case 5:  return tr(L"Landing Smooth", L"落地平滑");
    case 6:  return tr(L"Angle Snap", L"直线修正");
    case 7:  return tr(L"Rotation", L"旋转角");
    case 8:  return tr(L"Sleep", L"休眠秒数");
    case 9:  return tr(L"Low Batt", L"低电阈值");
    case 10: return tr(L"Asym LOD", L"非对称静默高度");
    case 11: return tr(L"Dyn Sens", L"动态灵敏度");
    case 12: return tr(L"Sensor Smooth", L"传感器平滑");
    case 13: return tr(L"Prevent Sleep", L"禁止传感器休眠");
    case 14: return tr(L"Receiver LED", L"接收器灯效");
    case 15: return tr(L"Deadzone", L"静止死区");
    case 16: return tr(L"HiDPI Smooth", L"高DPI平滑");
    default: return L"?";
    }
}

static void snapRecomputeDiff(void) {
    snapshotCompare(
        &snapBaseline,
        online,
        state.pid,
        state.polling.pairedPid,
        state.stagesOK,
        state.hasDpiStages,
        state.table,
        currentActiveStage(&state),
        state.activeStageOK,
        state.valid,
        state.value,
        state.fs.supported,
        state.fs.flags,
        state.fs.targetMargin,
        state.fs.pSpan,
        &snapLastReport);
}

static int vcActiveStageIndex(void) {
    int cnt = state.stagesOK ? (state.hasDpiStages ? (int)state.table[2] : 1) : 0;
    int act = pendingActive > 0 ? pendingActive : currentActiveStage(&state);
    if (!vcStageBoundsOk(act, cnt)) return -1;
    return act - 1;
}

static int vcCurrentBaseY(void) {
    int row = vcActiveStageIndex();
    int maxDpi = currentMaxDpi();
    int v = 800;
    if (row >= 0) {
        if (!number(430 + row, VC_CPI_MIN, maxDpi, &v)) {
            if (online && state.stagesOK && row < (int)state.table[2])
                v = stageValue(state.table, row, 1);
        }
    }
    return vcClampInt(v, VC_CPI_MIN, maxDpi);
}

static void vcSetOffsetFromY(HWND w, int py) {
    RECT rc;
    int topY, botY, mm;
    float frac;
    GetClientRect(w, &rc);
    topY = rc.top + 18;
    botY = rc.bottom - 26;
    if (botY <= topY) return;
    if (py < topY) py = topY;
    if (py > botY) py = botY;
    /* Top of mouse = +15 mm (forward), bottom = -15 mm (rearward) */
    frac = (float)(py - topY) / (float)(botY - topY);
    mm = (int)(15.0f - frac * 30.0f + (frac <= 0.5f ? 0.5f : -0.5f));
    mm = vcClampInt(mm, VC_OFFSET_MIN_MM, VC_OFFSET_MAX_MM);
    if (mm != vcOffsetMm) {
        vcOffsetMm = mm;
        if (ui(712)) SendMessageW(ui(712), TBSETPOS, 1, vcOffsetMm + 15);
        renderToolsExtra();
    }
}

static LRESULT CALLBACK vcCanvasProc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_LBUTTONDOWN:
        SetCapture(w);
        vcDragging = 1;
        vcSetOffsetFromY(w, (short)HIWORD(lp));
        return 0;
    case WM_MOUSEMOVE:
        if (vcDragging && (wp & MK_LBUTTON)) {
            vcSetOffsetFromY(w, (short)HIWORD(lp));
        }
        return 0;
    case WM_LBUTTONUP:
        if (vcDragging) {
            vcDragging = 0;
            ReleaseCapture();
        }
        return 0;
    case WM_CAPTURECHANGED:
        vcDragging = 0;
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(w, &ps);
        RECT rc;
        HBRUSH bgBrush, bodyBrush, dotBrush, barBg, barFill;
        HPEN borderPen, gridPen, rawPen, compPen, dotPen;
        HGDIOBJ oldPen, oldBrush, oldFont;
        VirtualCenterCalc calc;
        int cx, cy, bodyW, bodyH, topY, botY, dotY;
        int i, bx0, bx1, by0, by1, midX, fillX;
        double ang;

        GetClientRect(w, &rc);
        vcCompute(vcOffsetMm, vcCurrentBaseY(), currentMaxDpi(), &calc);

        int savedDc = SaveDC(dc);
        bgBrush = CreateSolidBrush(RGB(22, 26, 32));
        FillRect(dc, &rc, bgBrush);
        if (bgBrush) DeleteObject(bgBrush);

        cx = (rc.left + rc.right) / 2;
        cy = (rc.top + rc.bottom - 18) / 2;
        bodyW = (rc.right - rc.left) / 2 - 16;
        if (bodyW < 28) bodyW = 28;
        if (bodyW > 46) bodyW = 46;
        bodyH = (rc.bottom - rc.top) - 34;
        if (bodyH < 44) bodyH = 44;

        /* Subtle crosshair grid */
        gridPen = CreatePen(PS_DOT, 1, RGB(58, 66, 78));
        oldPen = SelectObject(dc, gridPen);
        SetBkMode(dc, TRANSPARENT);
        MoveToEx(dc, rc.left + 8, cy, NULL); LineTo(dc, rc.right - 8, cy);
        MoveToEx(dc, cx, rc.top + 8, NULL); LineTo(dc, cx, rc.bottom - 22);

        /* Mouse shell silhouette */
        borderPen = CreatePen(PS_SOLID, 1, RGB(118, 130, 148));
        bodyBrush = CreateSolidBrush(RGB(34, 40, 50));
        SelectObject(dc, borderPen);
        oldBrush = SelectObject(dc, bodyBrush);
        RoundRect(dc, cx - bodyW / 2, cy - bodyH / 2, cx + bodyW / 2, cy + bodyH / 2, 20, 24);

        /* Green dashed raw wrist-arc (uncompensated) */
        rawPen = CreatePen(PS_DASH, 1, RGB(78, 205, 118));
        SelectObject(dc, rawPen);
        for (i = 0; i <= 24; i++) {
            double t = -0.52 + 1.04 * ((double)i / 24.0);
            double r = 46.0 * (1.0 + (double)vcOffsetMm / (double)VC_REF_RADIUS_MM);
            int px = cx + (int)(sin(t) * r);
            int py = cy + 6 - (int)((cos(t) - 1.0) * 32.0);
            if (i == 0) MoveToEx(dc, px, py, NULL);
            else LineTo(dc, px, py);
        }

        /* Blue solid X-scaled compensated arc */
        compPen = CreatePen(PS_SOLID, 2, RGB(78, 168, 255));
        SelectObject(dc, compPen);
        for (i = 0; i <= 24; i++) {
            ang = -0.52 + 1.04 * ((double)i / 24.0);
            int px = cx + (int)(sin(ang) * 46.0);
            int py = cy + 6 - (int)((cos(ang) - 1.0) * 32.0);
            if (i == 0) MoveToEx(dc, px, py, NULL);
            else LineTo(dc, px, py);
        }

        /* Draggable red optical sensor dot */
        topY = rc.top + 18;
        botY = rc.bottom - 26;
        dotY = topY + (int)((15.0f - (float)vcOffsetMm) / 30.0f * (float)(botY - topY));
        dotPen = CreatePen(PS_SOLID, 1, RGB(255, 220, 220));
        dotBrush = CreateSolidBrush(RGB(235, 68, 68));
        SelectObject(dc, dotPen);
        SelectObject(dc, dotBrush);
        Ellipse(dc, cx - 5, dotY - 5, cx + 6, dotY + 6);

        /* Bottom horizontal swipe aspect-ratio distortion bar */
        bx0 = rc.left + 10;
        bx1 = rc.right - 10;
        by0 = rc.bottom - 13;
        by1 = rc.bottom - 6;
        midX = (bx0 + bx1) / 2;
        barBg = CreateSolidBrush(RGB(45, 52, 64));
        {
            RECT br = {bx0, by0, bx1, by1};
            FillRect(dc, &br, barBg);
        }
        fillX = midX + (int)((calc.xScale - 1.0f) * 2.2f * (float)(bx1 - bx0));
        fillX = vcClampInt(fillX, bx0, bx1);
        barFill = CreateSolidBrush(vcOffsetMm == 0 ? RGB(78, 205, 118) : RGB(78, 168, 255));
        {
            RECT fr = {fillX < midX ? fillX : midX, by0, fillX < midX ? midX : fillX, by1};
            if (fr.left == fr.right) { fr.left = midX - 2; fr.right = midX + 2; }
            FillRect(dc, &fr, barFill);
        }

        /* Tiny legend text */
        oldFont = SelectObject(dc, GetStockObject(DEFAULT_GUI_FONT));
        SetTextColor(dc, RGB(195, 206, 220));
        {
            RECT trc = {rc.left + 6, rc.top + 3, rc.right - 6, rc.top + 16};
            DrawTextW(dc, zh ? L"前+15  绿=原弧 蓝=补偿" : L"+15  Grn=Raw Blu=Comp", -1, &trc, DT_LEFT | DT_SINGLELINE);
        }

        SelectObject(dc, oldFont);
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
        if (savedDc) RestoreDC(dc, savedDc);
        if (barFill) DeleteObject(barFill);
        if (barBg) DeleteObject(barBg);
        if (dotBrush) DeleteObject(dotBrush);
        if (dotPen) DeleteObject(dotPen);
        if (compPen) DeleteObject(compPen);
        if (rawPen) DeleteObject(rawPen);
        if (bodyBrush) DeleteObject(bodyBrush);
        if (borderPen) DeleteObject(borderPen);
        if (gridPen) DeleteObject(gridPen);
        EndPaint(w, &ps);
        return 0;
    }
    default:
        return DefWindowProcW(w, msg, wp, lp);
    }
}

static void registerVirtualCenterCanvas(void) {
    WNDCLASSW wc;
    if (vcCanvasRegistered) return;
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc = vcCanvasProc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(32645));
    wc.lpszClassName = L"RazerVirtualCenterCanvas";
    if (RegisterClassW(&wc) || GetLastError() == ERROR_CLASS_ALREADY_EXISTS) vcCanvasRegistered = 1;
}

static void renderToolsExtra(void) {
    wchar_t buf[512], part[128];
    int editable = isDeviceEditable();
    int canFillDrift = 0;
    VirtualCenterCalc calc;
    int row;

    if (!ui(704) || !ui(711) || !ui(713)) return;

    /* --- Upper panel: Snapshot Diff Guard --- */
    snapRecomputeDiff();
    if (!snapBaseline.valid) {
        SetWindowTextW(ui(704), tr(
            L"No baseline pinned yet.\nClick \"Pin Baseline\" after configuring your mouse, then click \"Compare Now\" after wake-up to inspect silent parameter drift.",
            L"尚未固定基准快照。\n调好鼠标参数后点“固定基准快照”，休眠唤醒后点“立即对比”即可核查是否有参数暗中漂移（绝不自动改硬件）。"));
    } else if (snapLastReport.status == SNAP_DIFF_OFFLINE) {
        formatArray(buf, tr(
            L"Baseline pinned (PID 0x%04X, %d stages).\nDevice is currently offline. Reconnect or wake mouse, then click Refresh.",
            L"已固定基准（PID 0x%04X，%d 档 DPI）。\n当前设备离线，请唤醒或重连后点击顶部“刷新”。"),
            snapBaseline.pid, snapBaseline.stageCount);
        SetWindowTextW(ui(704), buf);
    } else if (snapLastReport.status == SNAP_DIFF_DEVICE_MISMATCH) {
        formatArray(buf, tr(
            L"Device mismatch! Baseline PID 0x%04X (paired 0x%04X) != current PID 0x%04X (paired 0x%04X).\nDraft fill is locked to prevent cross-device writes.",
            L"设备不匹配！基准 PID 0x%04X（配对 0x%04X）与当前 PID 0x%04X（配对 0x%04X）不一致。\n已锁定回填草稿以防跨设备误写。"),
            snapBaseline.pid, snapBaseline.pairedPid, state.pid, state.polling.pairedPid);
        SetWindowTextW(ui(704), buf);
    } else if (snapLastReport.status == SNAP_DIFF_MATCH) {
        formatArray(buf, tr(
            L"Baseline matched (PID 0x%04X): 0 drifted, %d unread/missing.\nAll readable settings still match your pinned snapshot.",
            L"对比一致（PID 0x%04X）：0 项漂移，%d 项未读回/缺失。\n所有可读回参数均与基准快照保持一致。"),
            snapBaseline.pid, snapLastReport.missingCount);
        SetWindowTextW(ui(704), buf);
    } else {
        int i, shown = 0;
        formatArray(buf, tr(
            L"DRIFT DETECTED: %d drifted, %d missing (PID 0x%04X).\nItems: ",
            L"检测到唤醒漂移：%d 项漂移，%d 项未读回（PID 0x%04X）。\n漂移项："),
            snapLastReport.driftedCount, snapLastReport.missingCount, snapBaseline.pid);
        if (snapLastReport.stageCountDrifted) {
            appendWide(buf, sizeof(buf) / sizeof(buf[0]), tr(L"Stage Count", L"档位数"));
            shown++;
        }
        if (snapLastReport.activeStageDrifted) {
            if (shown++) appendWide(buf, sizeof(buf) / sizeof(buf[0]), L", ");
            appendWide(buf, sizeof(buf) / sizeof(buf[0]), tr(L"Active Stage", L"当前档位"));
        }
        for (i = 0; i < SNAP_STAGES; i++) {
            if (!snapLastReport.stageDrifted[i]) continue;
            if (shown++) appendWide(buf, sizeof(buf) / sizeof(buf[0]), L", ");
            formatArray(part, L"S%d(%d/%d)", i + 1, snapBaseline.stageX[i], snapBaseline.stageY[i]);
            appendWide(buf, sizeof(buf) / sizeof(buf[0]), part);
        }
        for (i = 0; i < SNAP_KEYS; i++) {
            if (!snapLastReport.keyDrifted[i]) continue;
            if (shown >= 6) {
                appendWide(buf, sizeof(buf) / sizeof(buf[0]), L"...");
                break;
            }
            if (shown++) appendWide(buf, sizeof(buf) / sizeof(buf[0]), L", ");
            appendWide(buf, sizeof(buf) / sizeof(buf[0]), snapKeyName(i));
        }
        if (snapLastReport.fsDrifted) {
            if (shown++) appendWide(buf, sizeof(buf) / sizeof(buf[0]), L", ");
            appendWide(buf, sizeof(buf) / sizeof(buf[0]), tr(L"Frame Sync (manual)", L"帧同步（请去帧同步页核对）"));
        }
        appendWide(buf, sizeof(buf) / sizeof(buf[0]), tr(
            L"\nClick \"Fill Drifted to Draft\" then review & click APPLY.",
            L"\n点“漂移项回填草稿”后核对，再点右下角“应用”写入。"));
        SetWindowTextW(ui(704), buf);
        canFillDrift = editable && (snapLastReport.driftedCount > (snapLastReport.fsDrifted ? 1 : 0));
    }

    EnableWindow(ui(700), online);
    EnableWindow(ui(701), snapBaseline.valid && online);
    EnableWindow(ui(702), canFillDrift);
    EnableWindow(ui(703), snapBaseline.valid);

    /* --- Lower panel: Virtual Center Arc Sandbox --- */
    row = vcActiveStageIndex();
    vcCompute(vcOffsetMm, vcCurrentBaseY(), currentMaxDpi(), &calc);

    if (vcOffsetMm > 0)
        formatArray(buf, tr(L"Sensor Offset: +%d mm (Forward)", L"光头偏置：+%d mm（靠前）"), vcOffsetMm);
    else if (vcOffsetMm < 0)
        formatArray(buf, tr(L"Sensor Offset: %d mm (Rearward)", L"光头偏置：%d mm（靠后）"), vcOffsetMm);
    else
        copyWide(buf, sizeof(buf) / sizeof(buf[0]), tr(L"Sensor Offset: 0 mm (Center)", L"光头偏置：0 mm（居中默认）"));
    SetWindowTextW(ui(711), buf);

    if (ui(712)) {
        SendMessageW(ui(712), WM_USER + 7, 0, 0);
        SendMessageW(ui(712), WM_USER + 8, 1, 30);
        SendMessageW(ui(712), TBSETPOS, 1, vcOffsetMm + 15);
    }

    formatArray(buf, tr(
        L"Ref Radius: 110 mm  |  X Scale: %.3f (%d%%)\nActive Stage S%d: Y = %d -> Rec X = %d CPI\nDrag red dot or slider (preview only, 0 HID writes).",
        L"参考腕半径：110 mm  |  X 缩放：%.3f (%d%%)\n当前档位 S%d：Y = %d -> 建议 X = %d CPI\n拖红点或滑块预览（纯草稿计算，不写硬件）。"),
        (double)calc.xScale, calc.aspectPct, row >= 0 ? row + 1 : 1, calc.baseY, calc.recX);
    SetWindowTextW(ui(713), buf);

    EnableWindow(ui(714), editable && state.stagesOK && row >= 0);
    EnableWindow(ui(715), editable && state.stagesOK && row >= 0);
    if (ui(710)) InvalidateRect(ui(710), NULL, FALSE);
}

static void snapFillDriftedToDraft(void) {
    int i, filled = 0;
    if (!isDeviceEditable() || !snapBaseline.valid) return;
    snapRecomputeDiff();
    if (snapLastReport.status != SNAP_DIFF_DRIFT) return;

    rendering = 1;
    if (snapLastReport.stageCountDrifted && state.stagesOK && state.hasDpiStages &&
        snapBaseline.stageCount >= 1 && snapBaseline.stageCount <= 5) {
        setStageCount(snapBaseline.stageCount);
        filled++;
    }
    if (snapLastReport.activeStageDrifted && state.stagesOK && state.hasDpiStages &&
        snapBaseline.activeStage >= 1 && snapBaseline.activeStage <= 5) {
        pendingActive = snapBaseline.activeStage;
        activeDirty = (pendingActive != currentActiveStage(&state));
        CheckRadioButton(root, 300, 304, 299 + pendingActive);
        filled++;
    }
    for (i = 0; i < SNAP_STAGES; i++) {
        if (!snapLastReport.stageDrifted[i] || !state.stagesOK) continue;
        if (snapLastReport.stageDrifted[i] & 1) {
            int vx = vcClampInt(snapBaseline.stageX[i], VC_CPI_MIN, currentMaxDpi());
            integerText(420 + i, vx);
            SendMessageW(ui(400 + i), TBSETPOS, 1, vx);
        }
        if (snapLastReport.stageDrifted[i] & 2) {
            int vy = vcClampInt(snapBaseline.stageY[i], VC_CPI_MIN, currentMaxDpi());
            integerText(430 + i, vy);
            SendMessageW(ui(410 + i), TBSETPOS, 1, vy);
        }
        stageDirty[i] = 1;
        filled++;
    }
    for (i = 0; i < SNAP_KEYS; i++) {
        int id, v;
        if (!snapLastReport.keyDrifted[i] || !state.valid[i]) continue;
        id = keyToId(i);
        v = snapBaseline.keyVal[i];
        if (i == 0) {
            int j, n = (int)SendMessageW(ui(200), CB_GETCOUNT, 0, 0);
            for (j = 0; j < n; j++) {
                if ((int)SendMessageW(ui(200), CB_GETITEMDATA, j, 0) == v) {
                    choose(200, j);
                    marks[0] = 1;
                    filled++;
                    break;
                }
            }
        } else if (i == 7 || i == 8 || i == 9) {
            integerText(id, v);
            marks[i] = 1;
            filled++;
        } else if (i == 1) {
            if (v < 0 || v > 3 || (v == 3 && !state.hasAsymLod) || (state.spiPmw3389 && v == 1)) continue;
            selectLodValue(v);
            marks[1] = 1;
            if (v == 3 && state.hasAsymLod) {
                int tmpPair;
                EnableWindow(ui(210), 1);
                EnableWindow(ui(211), 1);
                if (!valueFromUI(10, &tmpPair)) {
                    if (snapBaseline.keyValid[10] && snapBaseline.keyVal[10] > 0)
                        setLodPairUI(snapBaseline.keyVal[10] >> 8, snapBaseline.keyVal[10] & 255);
                    else
                        setLodPairUI(2, 1);
                }
                marks[10] = 1;
            } else {
                EnableWindow(ui(210), 0);
                EnableWindow(ui(211), 0);
            }
            filled++;
        } else if (i == 10) {
            if (state.hasAsymLod) {
                setLodPairUI(v >> 8, v & 255);
                marks[10] = 1;
                filled++;
            }
        } else if (v >= 0) {
            int maxChoice = (int)SendMessageW(ui(id), CB_GETCOUNT, 0, 0);
            if (i == 2 && frameSyncLocksFps(&state.fs)) continue;
            if (i == 2 && v >= fpsPresetCountForState(&state)) continue;
            if (i == 5 && v >= LANDING_PRESET_COUNT) continue;
            if (i == 15 && v >= DEADZONE_PRESET_COUNT) continue;
            if (i == 16 && v >= HIGHDPI_PRESET_COUNT) continue;
            if (maxChoice > 0 && v >= maxChoice) continue;
            choose(id, v);
            marks[i] = 1;
            filled++;
        }
    }
    rendering = 0;
    inputsChanged();
    renderToolsExtra();
    if (filled > 0) {
        wchar_t m[160];
        formatArray(m, tr(
            L"Filled %d drifted item(s) into UI draft. Review and click APPLY to write.",
            L"已将 %d 项漂移参数回填到草稿，请核对后点击右下角“应用”写入。"), filled);
        status(m);
    }
}

static int handleToolsExtraCommand(int id, int event) {
    if (id == 700 && event == BN_CLICKED) {
        if (!online) return 1;
        snapshotCapture(
            &snapBaseline, online, state.pid, state.polling.pairedPid, state.isWireless,
            state.stagesOK, state.hasDpiStages, state.table,
            currentActiveStage(&state), state.activeStageOK,
            state.valid, state.value,
            state.fs.supported, state.fs.flags, state.fs.targetMargin, state.fs.pSpan);
        renderToolsExtra();
        status(tr(L"Baseline snapshot pinned in memory.", L"当前设备参数已固定为基准快照。"));
        return 1;
    }
    if (id == 701 && event == BN_CLICKED) {
        renderToolsExtra();
        if (snapLastReport.status == SNAP_DIFF_MATCH)
            status(tr(L"Snapshot compare: all readable settings match.", L"快照对比完成：所有可读回参数均一致。"));
        else if (snapLastReport.status == SNAP_DIFF_DRIFT)
            status(tr(L"Snapshot compare: parameter drift detected.", L"快照对比完成：发现唤醒参数漂移。"));
        else if (snapLastReport.status == SNAP_DIFF_DEVICE_MISMATCH)
            status(tr(L"Snapshot compare blocked: device PID/pairing changed.", L"快照对比提示：当前设备或配对鼠标已变化。"));
        return 1;
    }
    if (id == 702 && event == BN_CLICKED) {
        snapFillDriftedToDraft();
        return 1;
    }
    if (id == 703 && event == BN_CLICKED) {
        memset(&snapBaseline, 0, sizeof(snapBaseline));
        memset(&snapLastReport, 0, sizeof(snapLastReport));
        renderToolsExtra();
        status(tr(L"Baseline snapshot cleared.", L"基准快照已清空。"));
        return 1;
    }
    if (id == 714 && event == BN_CLICKED) {
        int row = vcActiveStageIndex();
        VirtualCenterCalc calc;
        if (!isDeviceEditable() || !state.stagesOK || row < 0) return 1;
        vcCompute(vcOffsetMm, vcCurrentBaseY(), currentMaxDpi(), &calc);
        rendering = 1;
        integerText(420 + row, calc.recX);
        SendMessageW(ui(400 + row), TBSETPOS, 1, calc.recX);
        rendering = 0;
        stageDirty[row] = 1;
        inputsChanged();
        renderToolsExtra();
        {
            wchar_t m[160];
            formatArray(m, tr(
                L"Stage S%d X draft set to %d CPI (Y=%d). Click APPLY to write.",
                L"已将当前档位 S%d 的 X 草稿设为 %d CPI（Y=%d），请点“应用”写入。"),
                row + 1, calc.recX, calc.baseY);
            status(m);
        }
        return 1;
    }
    if (id == 715 && event == BN_CLICKED) {
        int row = vcActiveStageIndex();
        int baseY = vcCurrentBaseY();
        if (!isDeviceEditable() || !state.stagesOK || row < 0) return 1;
        vcOffsetMm = 0;
        rendering = 1;
        integerText(420 + row, baseY);
        SendMessageW(ui(400 + row), TBSETPOS, 1, baseY);
        rendering = 0;
        stageDirty[row] = 1;
        inputsChanged();
        renderToolsExtra();
        status(tr(L"Virtual Center reset to 0 mm and Stage X=Y in draft.", L"已重置虚拟光头偏置为 0 mm，并将当前档位草稿恢复对称 X=Y。"));
        return 1;
    }
    return 0;
}

static int handleToolsExtraHScroll(HWND ctrl) {
    if (!ctrl || GetDlgCtrlID(ctrl) != 712) return 0;
    vcOffsetMm = vcClampInt((int)SendMessageW(ctrl, TBPOS, 0, 0) - 15, VC_OFFSET_MIN_MM, VC_OFFSET_MAX_MM);
    renderToolsExtra();
    return 1;
}
