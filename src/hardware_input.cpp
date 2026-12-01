#include "global.h"

#include "hardware.hpp"
#include "proc.h"
#include "unknown_data.h"
#include "unknown_funcs.h"

struct UnkStruct_020eea00
{
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
};

struct HardwareProc
{
    PROC_HEADER
    STRUCT_PAD(0x36, 0x5A);
    s16 unk_5a;
};

#define BIOS_EXTRA_BUTTONS *(vu16 *)0x027FFFA8

// TODO: "nds/io_reg.h"
#define REG_KEYINPUT (*(vu16 *)0x04000130)
#define REG_DISPCNT_SUB *(vu32 *)(0x04001000)

EC void func_02010600(ProcPtr proc);
EC void func_020106d8(struct HardwareProc * proc);
EC void func_02010704(ProcPtr proc);
EC void func_0201076c(struct HardwareProc * proc);
EC BOOL func_02010810(void);

u8 data_020e6a00[0x2060] = {};
u8 data_020e8a60[0x18] = {};
u8 data_020e8a78[0x1f88] = {};
u8 data_020eaa00[0x4000] = {};
struct KeyState gKeyStObj = {};
struct UnkStruct_020eea00 data_020eea00 = {};
struct TouchState gTouchStObj = {};

// clang-format off

struct KeyState * gKeySt = &gKeyStObj;
struct TouchState * gTouchSt = &gTouchStObj;

struct ProcCmd data_020ca624[] =
{
    PROC_NAME,
    { PROC_CMD_1C, 0, 0 },
    PROC_SLEEP(0),
    PROC_REPEAT(func_02010600),
    PROC_END,
};

struct ProcCmd ProcScr_020ca64c[] =
{
    PROC_NAME,
    { PROC_CMD_1A, 0, 0 },
    PROC_ONEND(func_0201076c),
    PROC_CALL(func_020106d8),
    PROC_REPEAT(func_02010704),
    PROC_END,
};

// clang-format on

EC void KeyState_Init(void)
{
    gKeySt->previous = gKeySt->held = gKeySt->pressed = gKeySt->repeated = 0;
    gKeySt->repeatClock = 10;
    gKeySt->unk_0a = KEY_SOFT_RESET;

    return;
}

EC void func_02010100(void)
{
    if (!(gKeySt->pressed & KEY_SOFT_RESET))
    {
        return;
    }

    if (gKeySt->held != KEY_SOFT_RESET)
    {
        return;
    }

    if (gKeySt->held == gKeySt->unk_0a)
    {
        return;
    }

    if (func_02010310() == 0)
    {
        return;
    }

    if (func_0201236c() == 0)
    {
        return;
    }

    func_0209f80c();

    REG_DISPCNT_SUB &= ~0x10000;

    func_020ad244(4);
    func_020a3d20();
    func_020a3db0();
    func_020a4b84((*(vu32 *)(0x027FFC20)) + 1);

    return;
}

EC void KeyState_Poll(void)
{
    gKeySt->previous = gKeySt->held;

    if (data_020eea00.unk_00 != 0)
    {
        gKeySt->held = 0;
    }
    else
    {
        gKeySt->held = (((REG_KEYINPUT | BIOS_EXTRA_BUTTONS) ^ KEY_ALL_BUTTONS) & KEY_ALL_BUTTONS);
    }

    if ((gKeySt->held & KEY_DPAD_LEFT) && (gKeySt->held & KEY_DPAD_RIGHT))
    {
        gKeySt->held &= ~(KEY_DPAD_LEFT | KEY_DPAD_RIGHT);
    }

    if ((gKeySt->held & KEY_DPAD_UP) && (gKeySt->held & KEY_DPAD_DOWN))
    {
        gKeySt->held &= ~(KEY_DPAD_UP | KEY_DPAD_DOWN);
    }

    gKeySt->pressed = (gKeySt->held & (gKeySt->held ^ gKeySt->previous));
    gKeySt->repeated = gKeySt->pressed;

    if ((gKeySt->held != 0) && (gKeySt->held == (gKeySt->held & gKeySt->previous)))
    {
        gKeySt->repeatClock--;

        if (gKeySt->repeatClock == 0)
        {
            gKeySt->repeated = gKeySt->held;
            gKeySt->repeatClock = 4;
        }
    }
    else
    {
        gKeySt->repeatClock = 10;
    }

    func_02010100();

    gKeySt->unk_0a = gKeySt->held;

    return;
}

EC BOOL func_020102d8(s32 param_1)
{
    s32 prev;

    if (param_1 != 0)
    {
        prev = data_020eea00.unk_08;
        data_020eea00.unk_08 = prev - 1;
    }
    else
    {
        prev = data_020eea00.unk_08;
        data_020eea00.unk_08 = prev + 1;
    }

    return prev == 0;
}

EC BOOL func_02010310(void)
{
    return data_020eea00.unk_08 == 0;
}

EC void func_0201032c(void)
{
    u8 subroutine_arg0[8];

    func_020aa90c();

    if (func_020aa984(&subroutine_arg0) != 0)
    {
        func_020aaa18(&subroutine_arg0);
    }

    gTouchSt->unk_12 = 0;
    gTouchSt->unk_13 = 0;
    gTouchSt->unk_14 = 0;
    gTouchSt->unk_15 = 0;
    gTouchSt->unk_10 = 0;
    gTouchSt->unk_11 = 10;

    return;
}

EC void func_020aab40(void);
EC BOOL func_020aabd4(void *);
EC void func_020aafb8(void *, void *);

EC void func_02010398(void)
{
    u16 value;
    u8 raw[8];
    u16 pos[4];

    if (data_020eea00.unk_00 != 0)
    {
        gTouchSt->unk_14 = 0;
        gTouchSt->unk_13 = 0;
        gTouchSt->unk_12 = 0;
        gTouchSt->unk_15 = 0;
        gTouchSt->unk_10 = 0;
        gTouchSt->unk_11 = 10;
        return;
    }

    func_020aab40();

    if (func_020aabd4(raw) == 0)
    {
        func_020aafb8(&pos, raw);
    }
    else
    {
        pos[3] = 3;
    }

    if (pos[3] == 0)
    {
        gTouchSt->unk_00 = pos[0];
        gTouchSt->unk_02 = pos[1];

        if (gTouchSt->unk_12 == 0)
        {
            gTouchSt->unk_14 = 1;
            gTouchSt->unk_04 = pos[0];
            gTouchSt->unk_06 = pos[1];
            gTouchSt->unk_0c = pos[0];
            gTouchSt->unk_08 = gTouchSt->unk_0c;
            gTouchSt->unk_0e = pos[1];
            gTouchSt->unk_0a = gTouchSt->unk_0e;
        }
        else
        {
            gTouchSt->unk_14 = 0;
        }

        gTouchSt->unk_12 = 1;
        gTouchSt->unk_15 = 0;

        value = (pos[0] < gTouchSt->unk_08) ? pos[0] : gTouchSt->unk_08;
        gTouchSt->unk_08 = value;

        value = (pos[0] > gTouchSt->unk_0c) ? pos[0] : gTouchSt->unk_0c;
        gTouchSt->unk_0c = value;

        value = (pos[1] < gTouchSt->unk_0a) ? pos[1] : gTouchSt->unk_0a;
        gTouchSt->unk_0a = value;

        value = (pos[1] > gTouchSt->unk_0e) ? pos[1] : gTouchSt->unk_0e;
        gTouchSt->unk_0e = value;

        if (gTouchSt->unk_10 < 255)
        {
            gTouchSt->unk_10++;
        }

        gTouchSt->unk_11--;

        if (gTouchSt->unk_11 == 0)
        {
            gTouchSt->unk_13 = gTouchSt->unk_12;
            gTouchSt->unk_11 = 4;
            return;
        }

        gTouchSt->unk_13 = gTouchSt->unk_14;
    }
    else
    {
        if (gTouchSt->unk_12 == 1)
        {
            gTouchSt->unk_15 = 1;
        }
        else
        {
            gTouchSt->unk_15 = 0;
            gTouchSt->unk_10 = 0;
        }

        gTouchSt->unk_14 = 0;
        gTouchSt->unk_13 = 0;
        gTouchSt->unk_12 = 0;
        gTouchSt->unk_11 = 10;
    }

    return;
}

EC BOOL func_020ac04c(s32);

EC void func_02010600(ProcPtr proc)
{
    if (!func_020ac04c(1))
    {
        return;
    }

    Proc_End(proc);

    return;
}

EC void func_02010624(void)
{
    if (func_020ac04c(1))
    {
        return;
    }

    Proc_Start(data_020ca624, PROC_TREE_5);

    return;
}

EC void func_0201064c(void)
{
    Proc_EndEach(data_020ca624);
    func_020ac04c(0);
    return;
}

EC s32 func_0201239c(void);
EC s32 func_0201f690(void);
EC s32 func_020247d4(void);

EC BOOL func_02010668(void)
{
    if (!func_0201239c())
    {
        return TRUE;
    }

    if (func_0201f690())
    {
        return TRUE;
    }

    if (func_020247d4() != 0)
    {
        return TRUE;
    }

    return FALSE;
}

EC void func_020106a0(void)
{
    func_0201064c();
    data_020eea00.unk_00 = 1;
    return;
}

EC void func_020106bc(void)
{
    func_02010624();
    data_020eea00.unk_00 = 0;
    return;
}

EC void func_020106d8(struct HardwareProc * proc)
{
    if (!func_02010668())
    {
        proc->unk_5a = 0;
        return;
    }

    proc->unk_5a = 1;
    func_020106a0();
    return;
}

EC void func_02010704(ProcPtr proc)
{
    if (((BIOS_EXTRA_BUTTONS & 0x8000) >> 15) == 0 || func_02010810() == 0)
    {
        Proc_Break(proc, 1);
        return;
    }

    if (func_02010668())
    {
        return;
    }

    func_020abd14(12, 0, 0);
    Proc_Break(proc, 1);
    return;
}

EC void func_0201076c(struct HardwareProc * proc)
{
    if (proc->unk_5a != 0)
    {
        func_020106bc();
    }

    func_02014728();
    func_020707f0();
    data_020eea00.unk_00 = 0;

    return;
}

EC void func_0201079c(void)
{
    if (!func_02010810())
    {
        return;
    }

    if (((BIOS_EXTRA_BUTTONS & 0x8000) >> 15) == 0)
    {
        return;
    }

    Proc_Start(ProcScr_020ca64c, PROC_TREE_5);
    return;
}

EC BOOL func_020107d8(s32 param_1)
{
    s32 prev;

    if (param_1 != 0)
    {
        prev = data_020eea00.unk_04;
        data_020eea00.unk_04 = prev - 1;
    }
    else
    {
        prev = data_020eea00.unk_04;
        data_020eea00.unk_04 = prev + 1;
    }

    return prev == 0;
}

EC BOOL func_02010810(void)
{
    if (data_020eea00.unk_04 == 0)
    {
        return TRUE;
    }

    return FALSE;
}
