#include "global.h"

#include "database.hpp"
#include "font.hpp"
#include "hardware.hpp"
#include "map.hpp"
#include "map_menu_base.hpp"
#include "menu.hpp"

#include "unknown_funcs.h"
#include "unknown_types.hpp"

extern struct UnkStruct_02196f20 * data_02196f20;

EC BOOL _IsProcTutCardActive(void);
EC BOOL func_02050304(s32);

EC s32 func_020295ec(struct Font *, char *, void *, void *, u32, u32, u32, u32, u32, u32);

class TutListMenu : public map::BMapScrollMenu
{
public:
    /* 4C */ virtual void vfunc_4c(s32 param_2)
    {
        gMapStateManager->unk_14->unk_25 = Interpolate(0, 0, -16, param_2, 4);
        return;
    }

    // d1 func_ov000_021c6be4
    // d0 func_ov000_021c6c38
};

class TutListMenuItem : public menu::ScrollMenuItem
{
public:
    /* 08 */ virtual s32 vfunc_08(void)
    {
        return 0x10;
    }

    /* 04 */ virtual s32 vfunc_04(void)
    {
        return this->vfunc_08() << 1;
    }

    /* 00 */ virtual char * vfunc_00(s32 param_2)
    {
        return GetText(gFE11Database->unk_3c[param_2].unk_00);
    }

    /* 10 */ virtual void vfunc_10(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
    {
        char * str = this->vfunc_00(arg1);

        if (str == NULL)
        {
            return;
        }

        func_020295ec(
            data_021970c4, str, gpActiveScreenSt->bgTiles[arg2], (void *)arg3, arg4 + 1, arg5, arg6, arg7, 0, 0);

        return;
    }

    /* 48 */ virtual s32 vfunc_48(s32 arg1)
    {
        if (!data_02196f20->flagMgr->GetById(arg1))
        {
            return MENU_NOTSHOWN;
        }

        return MENU_ENABLED;
    }

    /* 1C */ virtual s32 vfunc_1c(menu::ScrollMenu * param_2, s32 param_3)
    {
        if (_IsProcTutCardActive())
        {
            return 0;
        }

        if (func_02050304(param_3))
        {
            return 0;
        }

        StartProcTutCardMaybe(param_3, -1);

        return 0x40;
    }
};

EC void func_02031594(menu::ScrollMenu *, menu::ScrollMenuItem **, s32, s32, s32, ProcPtr, s32);

EC void StartGuideMenu(ProcPtr parent)
{
    static TutListMenuItem sTutListMenuItem;

    // clang-format off
    static menu::ScrollMenuItem * sGuideMenuItems[] =
    {
        &sTutListMenuItem,
    };
    // clang-format on

    func_02031594(new TutListMenu(), sGuideMenuItems, 0x22, 1, 8, parent, 1);

    return;
}
