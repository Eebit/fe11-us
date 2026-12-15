#include "global.h"

#include <new>

#include "menu.hpp"
#include "proc_ex.hpp"
#include "hardware.hpp"
#include "hashtable.hpp"
#include "item.hpp"
#include "unknown_data.h"
#include "unknown_funcs.h"
#include "unknown_types.h"
#include "unknown_types.hpp"
#include "button.hpp"
#include "event.hpp"
#include "map.hpp"
#include "font.hpp"
#include "face.hpp"
#include "talk.hpp"
#include "sound_manager.hpp"
#include "heap.hpp"
#include "constants/sounds.h"
#include "oam.h"

EC BOOL func_020514a4(void);

namespace shop
{
class ShopConst;
class Shop;
class ProcItemHelpBrightOBJ;
class _ShopMenu;
class ShopMenu;
class ShopHowMenu;
class ShopRefineParamMenu;
class ShopRefineYesNoMenu;
class ShopYesNoMenu;
class ShopMenuItem;
class HowBuy;
class HowSell;
class HowRefine;
class RefineDecide;
class RefineParamMenuItem;
class RefinePower;
class RefineHit;
class RefineCritical;
class RefineWeight;
class RefineYes;
class RefineNo;
class ShopYes;
class ShopNo;
class ShopListItem;
class BuyItem;
class SellItem;
class RefineItem;
class ShopWhoMenuItem;
class ShopListMenu;
class SellMenu;
class ShopWhoMenu;
} // namespace shop

EC shop::Shop * func_020518d0(void);
EC void StartChildMenu(Menu * menu, MenuItem ** menuItems, ProcPtr parent, u32 param_4, u8 param_5);
EC void func_02053bfc(shop::Shop * proc);
EC void func_02053c38(shop::Shop * proc);
EC void func_02031594(menu::ScrollMenu *, menu::ScrollMenuItem *, s32, s32, s32, ProcPtr, s32);
EC void func_020113d0(u16 * dst, u32 tile, u32 pal);
EC BOOL func_020514dc(void);
EC void func_02051964(shop::Shop * proc);
EC void func_020518e4(shop::Shop * proc, char * label, s32 unk);
EC void func_020b6e08(char *, char *);
EC s32 func_020529b4(s16 * entry);
EC void func_020529e4(s16 * list, s32 count, s32 (*getKey)(s16 *));
EC void func_020529fc(s16 * list, s32 left, s32 right, s32 (*getKey)(s16 *));
EC void func_02052ad4(s16 * a, s16 * b);
EC void StartSoundWaitTo_02017518(SoundHandle *, SoundHandle *, s32, s32, s32);
EC void func_02051a60(shop::Shop * proc);
EC void func_02051c1c(shop::Shop * proc);
EC void func_02051cd8(shop::Shop * proc);
EC void func_02051e0c(void);
EC void func_02051ec4(shop::Shop * proc);
EC void func_02052bac(shop::Shop * proc);
EC void func_02051fc0(shop::Shop * proc);
EC void func_02051fec(shop::Shop * proc);
EC void func_020523b0(shop::Shop * proc);
EC void func_02052478(shop::Shop * proc);
EC void func_02052558(shop::Shop * proc);
EC void func_02052640(shop::Shop * proc);
EC void func_0205266c(shop::Shop * proc);
EC void func_02052ae8(shop::Shop * proc);
EC void func_02052b70(shop::Shop * proc);
EC void func_02052c58(shop::Shop * proc);
EC void func_02052d38(shop::Shop * proc);
EC void func_02052ef4(shop::Shop * proc);
EC void func_02052f14(shop::Shop * proc);
EC void func_02053054(shop::Shop * proc);
EC void func_020534cc(shop::Shop * proc);
EC void func_020535a4(shop::Shop * proc);
EC void func_02053a58(shop::Shop * proc);
EC void func_02053aac(shop::Shop * proc);
EC void func_02069d74(shop::Shop *, char *, Button *);
EC void func_0201122c(u16 * src, u16 * dst, s32 w, s32 h, s32 sx, s32 sy, u8 flipX, u8 flipY);
EC void func_01ff9948(u8);
EC void func_02051858(s32);
EC void func_020515c0(ProcPtr parent, s32 unk1, s32 unk2, s32 unk3);
EC void func_02033efc(menu::ScrollMenu * menu);
EC s32 func_02032f6c(menu::ScrollMenu *, s32);
EC s32 func_02032f94(menu::ScrollMenu *, s32);

class UnkStruct_02197564
{
public:
    /* 00 */ ItemData * unk_00;
    /* 04 */ s32 unk_04;

    inline BOOL IsEmpty(void)
    {
        return this->unk_00 == NULL;
    }

    inline BOOL IsSoldOut(void)
    {
        if (this->unk_04 == 0)
        {
            return FALSE;
        }

        if (data_02196f0c->valueMgr->GetByName((char *)this->unk_04) > 0)
        {
            return FALSE;
        }

        return TRUE;
    }
};

#define SHOP_ITEM_COUNT 40

enum
{
    SHOP_KIND_ARMORY = 0,
    SHOP_KIND_VENDOR = 1,
    SHOP_KIND_SECRET_SHOP = 2,
};

EC s32 func_020550f8(UnkStruct_02197564 * entry);
EC void func_02055110(UnkStruct_02197564 * list, s32 count, s32 (*getKey)(UnkStruct_02197564 *));
EC void func_02055128(UnkStruct_02197564 * list, s32 left, s32 right, s32 (*getKey)(UnkStruct_02197564 *));
EC void func_02055200(UnkStruct_02197564 * a, UnkStruct_02197564 * b);

extern Unit ** data_02197544;
extern BOOL data_02197560;
extern UnkStruct_02197564 * data_02197564;
extern s16 * data_0219758c;

inline s32 GetFontBg(void);
inline s32 GetWindowBg(void);
inline s32 GetDialogBg(void);
inline void SetMapMenuGraphics(Menu * menu);
inline void LoadUnitSelectGraphics(void);
inline void LoadShopWindow(void);
static inline BOOL IsBuyListSoldOut(void);
static inline s32 GetRefineStat(u8 value);
static inline u8 GetRefineNewParam(s32 param);
static inline u8 IsSameParam(s32 base, s32 value);
static inline s32 GetRefinePrice(void);
static inline void LoadShopWindowOutsideMap(void);
inline void LoadShopMenuRect(Menu * menu);
inline void DrawShopGoldTo(s32 bg);
static inline void DrawShopGold(void);
static inline void RefreshConvoyList(void);
inline void ResetMoneyWindow(void);
inline void LoadShopObjGraphics(void);
inline void LoadRefineMoneyWindow(void);
inline void DrawRefinePrice(void);
inline void DrawShopItemHelp(ItemData * data);

namespace shop
{
class ShopConst
{
};

class Shop : public ProcEx, public ShopConst
{
public:
    /* 38 */ Unit * unk_38;
    /* 3C */ s32 unk_3c;
    /* 40 */ s32 unk_40;
    /* 44 */ s32 unk_44;
    /* 48 */ s32 unk_48;
    /* 4C */ Button * unk_4c;
    /* 50 */ s32 unk_50;
    /* 54 */ s32 unk_54;
    /* 58 */ u8 unk_58;
    /* 59 */ u8 unk_59;
    /* 5A */ u8 unk_5a;
    /* 5B */ u8 unk_5b;
    /* 5C */ u8 unk_5c[REFINE_PARAM_COUNT];
    /* 60 */ u8 unk_60;
    /* 61 */ u8 unk_61;

    inline BOOL HasSilverCard(void)
    {
        Unit * unit;

        if (!func_020514a4())
        {
            return FALSE;
        }

        unit = func_020518d0()->unk_38;
        return unit != NULL && unit->GetItemAttributes(IA_SILVER_CARD);
    }

    Shop(Unit * unit, s32 kind)
    {
        s32 pal;
        ScreenState * screen;
        Unit * it;
        s32 bg;
        s32 chr;
        struct VmMap_Common * vmMap;

        func_02055110(data_02197564, SHOP_ITEM_COUNT, func_020550f8);
        data_02197560 = FALSE;
        func_02039eac("shop");

        if (!func_020514a4())
        {
            data_02197544 = static_cast<Unit **>(gHeap.Alloc(UNIT_LIST_COUNT * sizeof(Unit *)));
            this->unk_58 = 0;
            Force::Get(0);

            for (it = GetLeaderUnitForFaction(5); it != NULL; it = it->_0203bdd0(5))
            {
                data_02197544[this->unk_58] = it;
                this->unk_58++;
            }

            data_02197544[this->unk_58] = NULL;
            this->unk_58++;

            data_0219758c = static_cast<s16 *>(gHeap.Alloc(CONVOY_ITEM_COUNT * sizeof(s16)));
        }

        this->unk_38 = unit;
        this->unk_40 = kind;
        this->unk_50 = 0;
        this->unk_54 = 0;
        this->unk_5a = 0;

        if (!func_020514a4())
        {
            func_0200f318();
            func_0209ffe0(1);
            func_0209fa54(2);
            func_0209fce4(0x10);
            func_020a01b8(0x20);
            func_0209ff34(0x40);

            screen = gpActiveScreenSt;
            gpActiveScreenSt = gpMainScreenSt;
            func_02010c84(NULL);
            gpActiveScreenSt->dispIo->dispcnt.bit_12 = 1;
            gpActiveScreenSt->dispIo->dispcnt.bit_13_14 = 1;
            func_02050aa8(this, 3, 12);
            gpActiveScreenSt = screen;

            this->unk_4c = StartButton(this, BUTTON_KIND_B_CANCEL, 0x80, 7, 2);
            this->unk_4c->SetPosition(0x70, 0);
        }

        DrawShopGold();

        LoadShopObjGraphics();

        LoadShopWindow();

        if (func_020514a4())
        {
            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_BG2Free"));
            bg = vmMap->unk_07;
            chr = vmMap->unk_04;
            pal = vmMap->unk_06;
        }
        else
        {
            bg = GetWindowBg();
            chr = 0;
            pal = 2;
        }

        func_020a8f40("/shop");
        func_0201177c("money.cg", static_cast<u8 *>(gpActiveScreenSt->bgTiles[bg]) + chr * 0x20);
        func_02011a70("money.cl", pal * 0x20, 0, 0);
        func_02011a30("money.rect", gpActiveScreenSt->tilemap[bg] + 0x10, chr, pal);
        gpActiveScreenSt->unk_3e |= 1 << bg;

        if (func_020514a4())
        {
            gMapStateManager->inputHandler->ShowButton(0);
        }
        else
        {
            func_020518d0()->unk_4c->func_020354bc(0);
        }

        this->unk_60 = data_02196f24->enableBgm;
        this->unk_61 = data_02196f24->enableSoundEffects;

        if (func_020514a4())
        {
            return;
        }

        if (func_020514dc())
        {
            return;
        }

        data_02196f24->enableBgm = TRUE;
        data_02196f24->enableSoundEffects = TRUE;

        return;
    }

    /* 00 */ virtual ~Shop()
    {
        s32 bg;
        struct VmMap_Common * vmMap;

        data_02196f24->enableBgm = this->unk_60;
        data_02196f24->enableSoundEffects = this->unk_61;

        bg = GetFontBg();
        func_02010f98(gpActiveScreenSt->tilemap[bg] + 20 + 2 * 0x20, 11, 2);
        gpActiveScreenSt->unk_3e |= 1 << bg;

        if (func_020514a4())
        {
            gMapStateManager->inputHandler->HideButton(0);
        }
        else
        {
            func_020518d0()->unk_4c->func_020354a0();
        }

        if (func_020514a4())
        {
            gpActiveScreenSt->dispIo->bldcnt.effect = 0;
            gMapStateManager->inputHandler->HideButton(1);
            bg = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Window"))->unk_07;
        }
        else
        {
            bg = GetWindowBg();
        }

        func_01ff9948(bg);
        gpActiveScreenSt->unk_3e |= 1 << bg;

        if (func_020514a4())
        {
            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Window"));
            func_0202a68c(gpActiveScreenSt->bgTiles[vmMap->unk_07], vmMap->unk_04);
            func_0202a6a8(vmMap->unk_06, data_ov000_021e3324->phase);
        }

        if (!func_020514a4())
        {
            gHeap.Free(data_02197544);
            gHeap.Free(data_0219758c);
        }

        func_02039f00("shop", 0);
    }
};
} // namespace shop

inline s32 GetFontBg(void)
{
    if (!func_020514a4())
    {
        return 1;
    }

    return static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Font"))->unk_07;
}

inline s32 GetWindowBg(void)
{
    if (!func_020514a4())
    {
        return 2;
    }

    return static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Window"))->unk_07;
}

inline s32 GetDialogBg(void)
{
    if (!func_020514a4())
    {
        return 0;
    }

    return static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Dialog"))->unk_07;
}

inline void SetMapMenuGraphics(Menu * menu)
{
    struct VmMap_Common * vmMap;

    vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Font"));
    menu->unk_2c = vmMap->unk_07;
    menu->unk_14 = vmMap->unk_04 + 0xc0;
    menu->unk_18 = vmMap->unk_06;

    vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Window"));
    menu->unk_30 = vmMap->unk_07;
    menu->unk_1c = vmMap->unk_04;
    menu->unk_20 = vmMap->unk_06;

    vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_MenuCursor"));
    menu->unk_24 = vmMap->unk_04;
    menu->unk_28 = vmMap->unk_06;

    menu->unk_41 = 1;
    menu->unk_42 = 2;

    if (data_02196f24->controlSettings == CONTROL_SETTINGS_BUTTONS)
    {
        menu->unk_44 = 0;
    }

    return;
}

inline void LoadUnitSelectGraphics(void)
{
    s32 bg;

    bg = GetWindowBg();

    func_020a8f40("/shop");
    func_0201177c("unitselect.cg", static_cast<u8 *>(gpActiveScreenSt->bgTiles[bg]) + 0x800);
    func_02011a70("unitselect.cl", 0xa0, 0, 0);
}

inline void LoadShopWindow(void)
{
    struct VmMap_Common * vmMap;
    s32 bg;
    s32 chr;
    s32 pal;

    if (func_020514a4())
    {
        gpActiveScreenSt->dispIo->bldcnt.effect = 1;
        gpActiveScreenSt->dispIo->blend_coeff_a = 14;
        gpActiveScreenSt->dispIo->blend_coeff_b = 2;

        gpActiveScreenSt->dispIo->bldcnt.target1_bg0_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target1_bg1_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target1_bg2_on = 1;
        gpActiveScreenSt->dispIo->bldcnt.target1_bg3_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target1_obj_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target1_bd_on = 0;

        gpActiveScreenSt->dispIo->bldcnt.target2_bg0_on = 1;
        gpActiveScreenSt->dispIo->bldcnt.target2_bg1_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target2_bg2_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target2_bg3_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target2_obj_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target2_bd_on = 1;

        gMapStateManager->inputHandler->ShowButton(1);

        vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Window"));
        bg = vmMap->unk_07;
        chr = vmMap->unk_04;
        pal = vmMap->unk_06;
    }
    else
    {
        bg = GetWindowBg();
        chr = 0x40;
        pal = 5;
    }

    func_020a8f40("/shop");
    func_0201177c("shop.cg", static_cast<u8 *>(gpActiveScreenSt->bgTiles[bg]) + chr * 0x20);
    func_02011a70("shop.cl", pal * 0x20, 0, 0);
    func_020356c8(gpActiveScreenSt->objVram + 0x900);
    func_020356dc(0x16);
}

static inline BOOL IsBuyListSoldOut(void)
{
    s32 i;

    for (i = 0; i < SHOP_ITEM_COUNT; i++)
    {
        if (!(data_02197564[i].IsEmpty() || data_02197564[i].IsSoldOut()))
        {
            return FALSE;
        }
    }

    return TRUE;
}

static inline s32 GetRefineStat(u8 value)
{
    return value;
}

static inline u8 GetRefineNewParam(s32 param)
{
    return func_020518d0()->unk_5c[param];
}

static inline u8 IsSameParam(s32 base, s32 value)
{
    return base == value ? TRUE : FALSE;
}

static inline s32 GetRefinePrice(void)
{
    shop::Shop * proc;
    ItemData * data;
    s32 basePrice;
    s32 total;
    s32 price;
    s32 i;
    s32 step;
    s32 count;
    s32 rest;
    s32 diff;
    Item * item;
    Unit * unit;
    s32 index;

    proc = func_020518d0();
    index = func_020518d0()->unk_5b;
    unit = func_020518d0()->unk_38;

    if (unit != NULL)
    {
        item = &unit->items[index];
    }
    else if (data_0219758c[index] == -1)
    {
        item = NULL;
    }
    else
    {
        item = &gConvoy[data_0219758c[index]];
    }

    data = item != NULL ? item->GetData() : NULL;
    total = 0;

    if (data->uses != 0)
    {
        basePrice = data->price;
        basePrice *= data->uses;
    }
    else
    {
        basePrice = data->price;
    }

    for (i = 0; i < REFINE_PARAM_COUNT; i++)
    {
        diff = proc->unk_5c[i] - data->GetRefineBaseParam(i);
        diff = ABS(diff);

        switch (i)
        {
            case REFINE_PARAM_MIGHT:
                step = 1;
                break;

            case REFINE_PARAM_HIT:
                step = 5;
                break;

            case REFINE_PARAM_CRITICAL:
                step = 3;
                break;

            case REFINE_PARAM_WEIGHT:
                step = 1;
                break;

            default:
                step = 0;
                break;
        }

        func_020208b0(diff, step, &count, &rest);

        price = basePrice * (count * (count + 1) >> 1);

        if (rest != 0)
        {
            count++;
            price += IntSys_Div(rest * (basePrice * (count * (count + 1) >> 1) - price), step);
        }

        total += price;
    }

    return (total + basePrice) >> 1;
}

static inline void LoadShopWindowOutsideMap(void)
{
    if (!func_020514a4())
    {
        LoadShopWindow();
    }
}

inline void LoadShopMenuRect(Menu * menu)
{
    u16 * tilemap;

    tilemap = gpActiveScreenSt->tilemap[2] + 0x400;

    LoadShopWindowOutsideMap();

    func_020a8f40("/shop");

    if (!func_020514dc())
    {
        func_02011a30("menu.rect", tilemap + 0x12B, menu->unk_1c, menu->unk_20);
        menu->unk_35 = 10;
    }
    else
    {
        func_02011a30("menusally.rect", tilemap + 0x10B, menu->unk_1c, menu->unk_20);
        menu->unk_35 = 9;
    }
}

inline void DrawShopGoldTo(s32 bg)
{
    struct VmMap_Common * vmMap;
    u32 pal;
    u32 chr;

    if (!func_020514a4())
    {
        chr = 1;
        pal = 0;
    }
    else
    {
        vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Font"));
        chr = vmMap->unk_04 + 1;
        pal = vmMap->unk_06;
    }

    func_02010f98(gpActiveScreenSt->tilemap[bg] + 20 + 2 * 0x20, 11, 2);

    chr += func_020295ec(data_021970c4, GetText("MD_MONEY"), gpActiveScreenSt->bgTiles[bg],
                         gpActiveScreenSt->tilemap[bg], 20, 2, chr, pal, 0, 0);
    chr += func_020295ec(data_021970c4, GetText("MD_GOLD"), gpActiveScreenSt->bgTiles[bg],
                         gpActiveScreenSt->tilemap[bg], 30, 2, chr, pal, 0, 0);
    func_02029850(data_021970c4, data_02196f20->unk_190, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg],
                  29, 2, chr, pal, 0);

    gpActiveScreenSt->unk_3e |= 1 << bg;
}

static inline void DrawShopGold(void)
{
    DrawShopGoldTo(GetFontBg());
}

static inline void RefreshConvoyList(void)
{
    shop::Shop * shop;
    s32 i;

    shop = func_020518d0();
    shop->unk_59 = 0;

    for (i = 0; i < CONVOY_ITEM_COUNT; i++)
    {
        if (GetItemDBIndex(gConvoy[i].GetData()) != 0)
        {
            data_0219758c[shop->unk_59] = i;
            shop->unk_59++;
        }
    }

    for (i = shop->unk_59; i < CONVOY_ITEM_COUNT; i++)
    {
        data_0219758c[i] = -1;
    }

    if (shop->unk_59 >= 2)
    {
        func_020529e4(data_0219758c, shop->unk_59, func_020529b4);
    }
}

inline void ResetMoneyWindow(void)
{
    s32 bg;

    bg = GetWindowBg();
    func_02010f98(gpActiveScreenSt->tilemap[bg] + 0x10, 16, 7);
    func_020a8f40("/shop");
    func_02011a30("money.rect", gpActiveScreenSt->tilemap[bg] + 0x10, 0, 2);
    gpActiveScreenSt->unk_3e |= 1 << bg;

    func_020518d0();

    bg = GetFontBg();
    func_02010f98(gpActiveScreenSt->tilemap[bg] + 20 + 4 * 0x20, 11, 2);
    gpActiveScreenSt->unk_3e |= 1 << bg;
}

inline void LoadShopObjGraphics(void)
{
    u32 dst;

    if (func_020514a4())
    {
        return;
    }

    func_0202a4dc(0, 0);
    func_0202a4dc(0x14, 0);
    func_020356dc(4);
    func_0202b294((void *)gpActiveScreenSt->objVram, 0, 0);

    func_020a8f40("/shop");
    dst = (u32)gpActiveScreenSt->bgTiles[0];
    dst += 0x800;
    func_0201177c("unitselect.cg", (void *)dst);

    func_020a8f40("/window");
    dst = gpActiveScreenSt->objVram;
    dst += 0x3b00;
    func_0201177c("nameplate.cg", (void *)dst);
    func_02011a70("nameplate.cl", 0x360, 0, 0);
    dst = 0x4300;
    dst += gpActiveScreenSt->objVram;
    func_0201177c("levelupobjex4.cg", (void *)dst);
    func_02011a70("levelupobj.cl", 0x3a0, 0, 0);

    return;
}

inline void LoadRefineMoneyWindow(void)
{
    s32 bg;

    bg = GetWindowBg();
    func_020a8f40("/shop");
    func_02011a30("money2.rect", gpActiveScreenSt->tilemap[bg] + 0x10, 0, 2);
    gpActiveScreenSt->unk_3e |= 1 << bg;
}

inline void DrawRefinePrice(void)
{
    s32 basePrice;
    s32 rest;
    s32 step;
    s32 count;
    ItemData * data;
    s32 diff;
    s32 i;
    s32 price;
    u32 chr;
    s32 bg;
    shop::Shop * proc;
    s32 total;
    s32 cost;
    Item * item;
    Unit * unit;
    s32 index;

    func_020518d0();

    bg = GetFontBg();
    func_02010f98(gpActiveScreenSt->tilemap[bg] + 20 + 4 * 0x20, 11, 2);

    chr = 0x1dc;
    chr += func_020295ec(data_021970c4, GetText("MD_PRICE2"), gpActiveScreenSt->bgTiles[bg],
                         gpActiveScreenSt->tilemap[bg], 20, 4, chr, 0, 0, 0);

    proc = func_020518d0();
    index = func_020518d0()->unk_5b;
    unit = func_020518d0()->unk_38;

    if (unit != NULL)
    {
        item = &unit->items[index];
    }
    else if (data_0219758c[index] == -1)
    {
        item = NULL;
    }
    else
    {
        item = &gConvoy[data_0219758c[index]];
    }

    data = item != NULL ? item->GetData() : NULL;
    total = 0;

    if (data->uses != 0)
    {
        basePrice = data->price;
        basePrice *= data->uses;
    }
    else
    {
        basePrice = data->price;
    }

    for (i = 0; i < REFINE_PARAM_COUNT; i++)
    {
        diff = proc->unk_5c[i] - data->GetRefineBaseParam(i);
        diff = ABS(diff);

        switch (i)
        {
            case REFINE_PARAM_MIGHT:
                step = 1;
                break;

            case REFINE_PARAM_HIT:
                step = 5;
                break;

            case REFINE_PARAM_CRITICAL:
                step = 3;
                break;

            case REFINE_PARAM_WEIGHT:
                step = 1;
                break;

            default:
                step = 0;
                break;
        }

        func_020208b0(diff, step, &count, &rest);

        price = basePrice * (count * (count + 1) >> 1);

        if (rest != 0)
        {
            count++;
            price += IntSys_Div(rest * (basePrice * (count * (count + 1) >> 1) - price), step);
        }

        total += price;
    }

    cost = (total + basePrice) >> 1;

    if (data_02196f20->unk_190 < cost)
    {
        data_021970c4->colorTable = data_021970cc[MENU_COLOR_GRAY];
    }

    chr += func_020295ec(data_021970c4, GetText("MD_GOLD"), gpActiveScreenSt->bgTiles[bg],
                         gpActiveScreenSt->tilemap[bg], 30, 4, chr, 0, 0, 0);
    func_02029850(data_021970c4, cost, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 29, 4, chr, 0, 0);

    data_021970c4->colorTable = data_021970cc[MENU_COLOR_WHITE];
    gpActiveScreenSt->unk_3e |= 1 << bg;
}

inline void DrawShopItemHelp(ItemData * data)
{
    static s32 data_021975a0;
    s32 bg;
    s32 chr;
    s32 pal;
    struct VmMap_Common * vmMap;

    bg = GetFontBg();

    if (!func_020514a4())
    {
        chr = 0x2a0;
        pal = 0;
    }
    else
    {
        vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Font"));
        chr = vmMap->unk_04 + 0x2a0;
        pal = vmMap->unk_06;
    }

    if (data_021975a0 & 1)
    {
        chr += 0x80;
    }

    data_021975a0++;
    data_021975a0 &= 1;

    func_02039854(data, bg, 0, 20, chr, pal);
}

namespace shop
{
class ProcItemHelpBrightOBJ : public ProcEx
{
public:
    /* 38 */ s32 unk_38;
    /* 3C */ s32 unk_3c;

    ProcItemHelpBrightOBJ(s32 chr, s32 pal, s32 coeff)
    {
        this->unk_38 = chr;
        this->unk_3c = pal;

        func_020a5734(-1, (void *)(gpActiveScreenSt->objVram + chr * 0x20), 0x400);
        func_020a5734(0, static_cast<u8 *>(gpActiveScreenSt->unk_30) + (pal + 16) * 0x20, 0x20);
        gpActiveScreenSt->unk_3e |= 0x10;

        gpActiveScreenSt->dispIo->bldcnt.effect = 1;
        gpActiveScreenSt->dispIo->blend_coeff_a = coeff;
        gpActiveScreenSt->dispIo->blend_coeff_b = 16 - coeff;

        gpActiveScreenSt->dispIo->bldcnt.target1_bg0_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target1_bg1_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target1_bg2_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target1_bg3_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target1_obj_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target1_bd_on = 0;

        gpActiveScreenSt->dispIo->bldcnt.target2_bg0_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target2_bg1_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target2_bg2_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target2_bg3_on = 1;
        gpActiveScreenSt->dispIo->bldcnt.target2_obj_on = 0;
        gpActiveScreenSt->dispIo->bldcnt.target2_bd_on = 0;
    }

    /* 0C */ virtual void Init(void);
};

class _ShopMenu : public Menu
{
public:
    _ShopMenu()
    {
        if (func_020514a4())
        {
            gMapStateManager->inputHandler->HideButton(0);
        }
        else
        {
            func_020518d0()->unk_4c->func_020354a0();
        }
    }

    /* 000 */ virtual void vfunc_00(void)
    {
        if (func_020514a4())
        {
            SetMapMenuGraphics(this);
        }
        else
        {
            this->unk_2c = GetFontBg();
            this->unk_14 = 0xc0;
            this->unk_18 = 0;
            this->unk_30 = GetWindowBg();
            this->unk_1c = 0x40;
            this->unk_20 = 5;
            this->unk_24 = 0;
            this->unk_28 = 0;
            this->unk_41 = 1;
            this->unk_42 = 2;
        }

        return;
    }

    /* 0A0 */ virtual BOOL vfunc_a0(void)
    {
        if (func_020514a4())
        {
            if (gMapStateManager->inputHandler->_021a5650(0))
            {
                return TRUE;
            }
        }
        else
        {
            if (func_020518d0()->unk_4c->func_02035450())
            {
                return TRUE;
            }
        }

        return FALSE;
    }

    /* 130 */ virtual ~_ShopMenu()
    {
        if (func_020514a4())
        {
            gMapStateManager->inputHandler->ShowButton(0);
        }
        else
        {
            func_020518d0()->unk_4c->func_020354bc(0);
        }
    }
};

class ShopMenu : public _ShopMenu
{
public:
    /* 028 */ virtual s32 vfunc_28(s32 param_1)
    {
        func_020518d0()->unk_3c = 0;
        return param_1;
    }
};

class ShopHowMenu : public ShopMenu
{
public:
    /* 000 */ virtual void vfunc_00(void)
    {
        if (func_020514a4())
        {
            SetMapMenuGraphics(this);
        }
        else
        {
            this->unk_2c = GetFontBg();
            this->unk_14 = 0xc0;
            this->unk_18 = 0;
            this->unk_30 = GetWindowBg();
            this->unk_1c = 0x40;
            this->unk_20 = 5;
            this->unk_24 = 0;
            this->unk_28 = 0;
            this->unk_41 = 1;
            this->unk_42 = 2;
        }

        this->unk_40 = 1;

        LoadShopMenuRect(this);

        return;
    }

    /* 0E8 */ virtual void vfunc_e8(void)
    {
        s32 y;
        s32 h;
        s32 scale;
        u16 * src;
        u16 * tilemap;

        src = gpActiveScreenSt->tilemap[2] + 0x400;
        scale = Interpolate(0, 0, 0x100, this->vfunc_cc(), 4);

        if (!func_020514dc())
        {
            y = 9;
            h = 8;
        }
        else
        {
            y = 8;
            h = 10;
        }

        tilemap = gpActiveScreenSt->tilemap[2];
        tilemap += 0x400;
        this->vfunc_f8(tilemap, this->unk_0c[this->unk_38].unk_04, this->unk_0c[this->unk_38].unk_05, this->unk_36 - 2,
                       this->unk_0c[this->unk_38].unk_07);

        func_0201122c(src + 0xb + (y << 5), gpActiveScreenSt->tilemap[this->unk_30] + 0xb + (y << 5), 10, (u16)h, scale,
                      0x100, 0, 0);

        tilemap = gpActiveScreenSt->tilemap[2];
        tilemap += 0x400;
        this->vfunc_104(tilemap, this->unk_0c[this->unk_38].unk_04, this->unk_0c[this->unk_38].unk_05, this->unk_36 - 2,
                        this->unk_0c[this->unk_38].unk_07);

        gpActiveScreenSt->unk_3e |= 1 << this->unk_30;

        return;
    }

    /* 0EC */ virtual void vfunc_ec(void)
    {
        s32 scale;
        s32 h;
        s32 y;

        scale = Interpolate(0, 0, 0x100, this->vfunc_cc(), 4);

        if (!func_020514dc())
        {
            h = 8;
            y = 9;
        }
        else
        {
            h = 10;
            y = 8;
        }

        func_020111a4(gpActiveScreenSt->tilemap[this->unk_30] + 0xb + y * 0x20, 10, (u16)h, scale, 0x100);
        gpActiveScreenSt->unk_3e |= 1 << this->unk_30;

        return;
    }
};

class ShopRefineParamMenu : public ShopMenu
{
public:
    /* 50 */ Button * unk_50[REFINE_PARAM_COUNT];
    /* 60 */ Button * unk_60[REFINE_PARAM_COUNT];

    /* 000 */ virtual void vfunc_00(void)
    {
        u16 * tilemap;

        if (func_020514a4())
        {
            SetMapMenuGraphics(this);
        }
        else
        {
            this->unk_2c = GetFontBg();
            this->unk_14 = 0xc0;
            this->unk_18 = 0;
            this->unk_30 = GetWindowBg();
            this->unk_1c = 0x40;
            this->unk_20 = 5;
            this->unk_24 = 0;
            this->unk_28 = 0;
            this->unk_41 = 1;
            this->unk_42 = 2;
        }

        this->unk_40 = 1;

        tilemap = gpActiveScreenSt->tilemap[2];

        func_020a8f40("/shop");
        func_0201177c("refine.cg", static_cast<u8 *>(gpActiveScreenSt->bgTiles[this->unk_30]) + this->unk_1c * 0x20);
        func_0201177c("refine.sc", tilemap + 0x400);
        func_02011a70("refine.cl", this->unk_20 * 0x20, 0, 0);
        func_02010d98(tilemap + 0x400, 0x800, (u16)this->unk_1c, (u16)this->unk_20);

        this->unk_40 = 0;
        this->unk_34 = 1;
        this->unk_35 = 7;

        return;
    }

    /* 058 */ virtual s32 vfunc_58(s32 unused)
    {
        if (this->unk_39 == this->unk_38 && this->unk_38 != 4)
        {
            this->vfunc_bc();
        }

        func_0202fd1c(this, 4, 0);

        return 0x200;
    }

    /* 0BC */ virtual void vfunc_bc(void)
    {
        s32 i;

        if (gTouchSt->unk_14)
        {
            for (i = 0; i < REFINE_PARAM_COUNT; i++)
            {
                if (this->unk_50[i]->func_020353e0(gTouchSt->unk_00, gTouchSt->unk_02))
                {
                    return;
                }

                if (this->unk_60[i]->func_020353e0(gTouchSt->unk_00, gTouchSt->unk_02))
                {
                    return;
                }
            }
        }

        this->Menu::vfunc_bc();
        return;
    }

    /* 0E0 */ virtual void vfunc_e0(void)
    {
        ItemData * data;
        Item * item;
        s32 bg;
        s32 i;
        Unit * unit;
        s32 index;

        for (i = 0; i < REFINE_PARAM_COUNT; i++)
        {
            this->unk_50[i] = StartButton(this->unk_10, BUTTON_KIND_L_REFINE, 0x8c, 9, 0x12);
            this->unk_50[i]->SetPosition(0x40, (this->unk_35 + 1 + i * 3) * 8);

            this->unk_60[i] = StartButton(this->unk_10, BUTTON_KIND_R_REFINE, 0x90, 9, 0x12);
            this->unk_60[i]->SetPosition(0x90, (this->unk_35 + 1 + i * 3) * 8);
        }

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        bg = this->unk_2c;

        if (data->weaponIcon != 0)
        {
            func_0203565c(static_cast<u8 *>(gpActiveScreenSt->bgTiles[bg]) + 0x150 * 0x20, data->weaponIcon, 1);
            func_020113d0(gpActiveScreenSt->tilemap[bg] + 2 + 4 * 0x20, 0x150, 4);
        }

        func_020295ec(data_021970c4, func_0203802c(data), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 4, 4,
                      0x154, 0, 0, 0);

        if (data->uses == 0)
        {
            return;
        }

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        func_02029850(data_021970c4, item->uses, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 13, 4, 0x162,
                      0, 0);

        return;
    }

    /* 0E4 */ virtual void vfunc_e4(void)
    {
        s32 i;
        s32 bg;

        for (i = 0; i < REFINE_PARAM_COUNT; i++)
        {
            Proc_End(this->unk_50[i]);
            Proc_End(this->unk_60[i]);
        }

        bg = this->unk_2c;
        func_02010f98(gpActiveScreenSt->tilemap[bg] + 2 + 4 * 0x20, 15, 2);
        gpActiveScreenSt->unk_3e |= 1 << bg;

        return;
    }

    /* 0E8 */ virtual void vfunc_e8(void)
    {
        s32 scale;
        u16 * src;
        u16 * tilemap;
        MenuItemState * item;

        src = gpActiveScreenSt->tilemap[2] + 0x400;
        scale = Interpolate(0, 0, 0x100, this->vfunc_cc(), 4);

        tilemap = gpActiveScreenSt->tilemap[2];
        tilemap += 0x400;
        item = &this->unk_0c[this->unk_38];
        this->vfunc_f8(tilemap, item->unk_04, item->unk_05, this->unk_36 - 2, item->unk_07);

        func_0201122c(src + 1 + 7 * 0x20, gpActiveScreenSt->tilemap[this->unk_30] + 1 + 7 * 0x20, 22, 16, scale, 0x100, 0,
                      0);

        item = &this->unk_0c[this->unk_38];
        tilemap = gpActiveScreenSt->tilemap[2];
        this->vfunc_104(tilemap + 0x400, item->unk_04, item->unk_05, this->unk_36 - 2, item->unk_07);

        tilemap = gpActiveScreenSt->tilemap[this->unk_30];
        tilemap += 3 * 0x20;
        func_0201122c(src + 3 * 0x20, tilemap, 16, 4, scale, 0x100, 0, 0);

        gpActiveScreenSt->unk_3e |= 1 << this->unk_30;

        return;
    }

    /* 0EC */ virtual void vfunc_ec(void)
    {
        s32 scale;

        scale = Interpolate(0, 0, 0x100, this->vfunc_cc(), 4);

        func_020111a4(gpActiveScreenSt->tilemap[this->unk_30] + 1 + 7 * 0x20, 22, 16, scale, 0x100);
        func_020111a4(gpActiveScreenSt->tilemap[this->unk_30] + 3 * 0x20, 16, 4, scale, 0x100);
        gpActiveScreenSt->unk_3e |= 1 << this->unk_30;

        return;
    }
};

class ShopRefineYesNoMenu : public ShopMenu
{
public:
    /* 000 */ virtual void vfunc_00(void)
    {
        if (func_020514a4())
        {
            SetMapMenuGraphics(this);
        }
        else
        {
            this->unk_2c = GetFontBg();
            this->unk_14 = 0xc0;
            this->unk_18 = 0;
            this->unk_30 = GetWindowBg();
            this->unk_1c = 0x40;
            this->unk_20 = 5;
            this->unk_24 = 0;
            this->unk_28 = 0;
            this->unk_41 = 1;
            this->unk_42 = 2;
        }

        this->unk_40 = 1;
        this->unk_14 += 0x50;
        this->unk_34 = 24;
        this->unk_35 = 12;

        return;
    }

    /* 0E8 */ virtual void vfunc_e8(void)
    {
        s32 scale;
        u16 * src;
        u16 * tilemap;
        MenuItemState * item;

        src = gpActiveScreenSt->tilemap[2];
        scale = Interpolate(0, 0, 0x100, this->vfunc_cc(), 4);

        tilemap = gpActiveScreenSt->tilemap[2] + 0x400;
        tilemap = tilemap + 9 + 12 * 0x20;
        item = &this->unk_0c[this->unk_38];
        this->vfunc_f8(tilemap, item->unk_04, item->unk_05, this->unk_36 - 2, item->unk_07);

        func_0201122c(src + 0x700, gpActiveScreenSt->tilemap[this->unk_30] + 23 + 11 * 0x20, 9, 8, scale, 0x100, 0, 0);

        item = &this->unk_0c[this->unk_38];
        tilemap = gpActiveScreenSt->tilemap[2] + 0x400;
        tilemap = tilemap + 9 + 12 * 0x20;
        this->vfunc_104(tilemap, item->unk_04, item->unk_05, this->unk_36 - 2, item->unk_07);

        gpActiveScreenSt->unk_3e |= 1 << this->unk_30;

        return;
    }

    /* 0EC */ virtual void vfunc_ec(void)
    {
        s32 scale;

        scale = Interpolate(0, 0, 0x100, this->vfunc_cc(), 4);

        func_020111a4(gpActiveScreenSt->tilemap[this->unk_30] + 0x17 + 11 * 0x20, 9, 8, scale, 0x100);
        gpActiveScreenSt->unk_3e |= 1 << this->unk_30;

        return;
    }
};

class ShopYesNoMenu : public DialogBase
{
public:
    /* 000 */ virtual void vfunc_00(void)
    {
        struct VmMap_Common * vmMap;

        if (func_020514a4())
        {
            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_DialogFont"));
            this->unk_14 = vmMap->unk_04;
            this->unk_18 = vmMap->unk_06;

            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Dialog"));
            this->unk_30 = vmMap->unk_07;

            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Window"));
            this->unk_1c = vmMap->unk_04;
            this->unk_20 = vmMap->unk_06;

            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_MenuCursor"));
            this->unk_24 = vmMap->unk_04;
            this->unk_28 = vmMap->unk_06;

            if (data_02196f24->controlSettings == CONTROL_SETTINGS_BUTTONS)
            {
                this->unk_44 = 0;
            }
        }
        else
        {
            this->unk_14 = 100;
            this->unk_18 = 4;
            this->unk_30 = GetDialogBg();
            this->unk_1c = 0x40;
            this->unk_20 = 5;
            this->unk_24 = 0;
            this->unk_28 = 0;
        }

        this->unk_40 = 1;
        this->unk_34 = 20;
        this->unk_35 = 8;

        return;
    }

    /* 028 */ virtual s32 vfunc_28(s32 arg0)
    {
        if ((arg0 & 0x3f) == 0 ? TRUE : FALSE)
        {
            return arg0;
        }

        return this->unk_0c[1].unk_00->vfunc_24(this, &this->unk_0c[1]);
    }

    /* 0A0 */ virtual BOOL vfunc_a0(void)
    {
        if (func_020514a4())
        {
            if (gMapStateManager->inputHandler->_021a5650(0))
            {
                return TRUE;
            }
        }
        else
        {
            if (func_020518d0()->unk_4c->func_02035450())
            {
                return TRUE;
            }
        }

        return FALSE;
    }

    /* 0F0 */ virtual void vfunc_f0(s32 arg1, s32 arg2, s32 arg3, s32 arg4)
    {
        func_0202ab44(gpActiveScreenSt->tilemap[this->unk_30], arg1, arg2, arg3, arg4, this->unk_1c, this->unk_20);
        return;
    }

    /* 130 */ virtual ~ShopYesNoMenu()
    {
        func_0202a4dc(this->unk_18 + 0x10, 0);
    }
};

class ShopMenuItem : public MenuItem
{
public:
    /* C4 */ virtual u32 vfunc_c4(void)
    {
        return 6;
    }
};

class HowBuy : public ShopMenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        return GetText("MSHOP_買う");
    }

    /* 14 */ virtual s32 vfunc_14(void)
    {
        if (!func_020514a4())
        {
            return 0;
        }

        return IsBuyListSoldOut() ? TRUE : FALSE;
    }

    /* 1C */ virtual s32 vfunc_1c(void)
    {
        func_020518d0()->unk_3c = 3;
        func_020518d0()->unk_48 = 3;
        return MENU_ACTION_x40 | MENU_ACTION_x1;
    }
};

class HowSell : public ShopMenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        return GetText("MSHOP_売る");
    }

    /* 14 */ virtual s32 vfunc_14(void)
    {
        if (!func_020514a4())
        {
            return 0;
        }

        if (static_cast<u8>(func_020518d0()->unk_38->items[0].id ? TRUE : FALSE))
        {
            return 0;
        }
        else
        {
            return 1;
        }
    }

    /* 1C */ virtual s32 vfunc_1c(void)
    {
        func_020518d0()->unk_3c = 4;
        func_020518d0()->unk_48 = 4;
        return MENU_ACTION_x40 | MENU_ACTION_x1;
    }
};

class HowRefine : public ShopMenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        return GetText("MSHOP_練成");
    }

    /* 14 */ virtual s32 vfunc_14(void)
    {
        if (!func_020514dc())
        {
            return 2;
        }

        if (!func_0204151c())
        {
            return 1;
        }

        return data_02196f0c->state & GAME_STATE_UNK_12 ? TRUE : FALSE;
    }

    /* 1C */ virtual s32 vfunc_1c(void)
    {
        func_020518d0()->unk_3c = 5;
        func_020518d0()->unk_48 = 5;
        return MENU_ACTION_x40 | MENU_ACTION_x1;
    }
};

class RefineDecide : public ShopMenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        return GetText("MSHOP_決定");
    }

    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * unused)
    {
        s32 i;

        func_020518d0()->unk_3c = 1;
        LockMenu(menu);

        for (i = 0; i < REFINE_PARAM_COUNT; i++)
        {
            static_cast<shop::ShopRefineParamMenu *>(menu)->unk_50[i]->func_020354bc(0);
            static_cast<shop::ShopRefineParamMenu *>(menu)->unk_60[i]->func_020354bc(0);
        }

        return MENU_ACTION_x40;
    }

    /* AC */ virtual s32 vfunc_ac(MenuItemState * menuItemState, s32 bg, s32 tileNum, s32 param_5, s32 unused)
    {
        ScreenState * screenSt;
        s32 width;

        width = 0;
        screenSt = gpActiveScreenSt;

        width += func_0202972c(data_021970c4, this->vfunc_00(), screenSt->bgTiles[bg], screenSt->tilemap[bg],
                               menuItemState->unk_04 + 8, menuItemState->unk_05, tileNum, param_5, 32, 0, 0);

        return width;
    }
};

class RefineParamMenuItem : public ShopMenuItem
{
public:
    /* 24 */ virtual s32 vfunc_24(Menu * menu, MenuItemState * unused)
    {
        s32 i;

        if (gTouchSt->unk_12 != 0 || gTouchSt->unk_15 != 0)
        {
            return 0;
        }

        func_020518d0()->unk_3c = 1;
        LockMenu(menu);

        for (i = 0; i < REFINE_PARAM_COUNT; i++)
        {
            static_cast<shop::ShopRefineParamMenu *>(menu)->unk_50[i]->func_020354bc(0);
            static_cast<shop::ShopRefineParamMenu *>(menu)->unk_60[i]->func_020354bc(0);
        }

        return MENU_ACTION_x40;
    }

    /* 6C */ virtual s32 vfunc_6c(Menu * menu, MenuItemState * unused)
    {
        s32 value;

        if (gKeySt->repeated & KEY_DPAD_LEFT)
        {
            value = this->vfunc_d8();
            if (value > this->vfunc_e4())
            {
                gSoundManager->unk_b0->vfunc_28(SE_SYS_CURSOL2_WIN2, 0, 0);
                this->vfunc_dc(value - 1);
                menu->vfunc_dc();
                menu->vfunc_d8();
                DrawRefinePrice();
            }
        }

        if (gKeySt->repeated & KEY_DPAD_RIGHT)
        {
            value = this->vfunc_d8();
            if (value < this->vfunc_e8())
            {
                gSoundManager->unk_b0->vfunc_28(SE_SYS_CURSOL2_WIN2, 0, 0);
                this->vfunc_dc(value + 1);
                menu->vfunc_dc();
                menu->vfunc_d8();
                DrawRefinePrice();
            }
        }

        return 0;
    }

    /* A8 */ virtual void vfunc_a8(Menu * menu, MenuItemState * menuItemState)
    {
        ItemData * data;
        s32 value;
        s32 base;
        s32 num;
        s32 digit;
        s32 x;
        s32 pal;
        s32 diff;
        s32 y;
        Item * item;
        Unit * unit;
        s32 index;

        if (static_cast<shop::ShopRefineParamMenu *>(menu)->unk_50[menuItemState->unk_08]->func_02035450())
        {
            value = this->vfunc_d8();
            if (value > this->vfunc_e4())
            {
                gSoundManager->unk_b0->vfunc_28(SE_SYS_CURSOL2_WIN2, 0, 0);
                this->vfunc_dc(value - 1);
                menu->vfunc_dc();
                menu->vfunc_d8();
                DrawRefinePrice();
            }
        }

        if (static_cast<shop::ShopRefineParamMenu *>(menu)->unk_60[menuItemState->unk_08]->func_02035450())
        {
            value = this->vfunc_d8();
            if (value < this->vfunc_e8())
            {
                gSoundManager->unk_b0->vfunc_28(SE_SYS_CURSOL2_WIN2, 0, 0);
                this->vfunc_dc(value + 1);
                menu->vfunc_dc();
                menu->vfunc_d8();
                DrawRefinePrice();
            }
        }

        pal = 13;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        base = data->GetRefineBaseParam(menuItemState->unk_08);
        diff = this->vfunc_d8() - base;

        if (diff == 0)
        {
            return;
        }

        x = (menuItemState->unk_04 + 12) * 8;
        y = (menuItemState->unk_05 + 1) * 8;
        num = diff < 0 ? -diff : diff;

        if (this->vfunc_ec())
        {
            if (diff < 0)
            {
                pal++;
            }
        }
        else
        {
            if (diff > 0)
            {
                pal++;
            }
        }

        if (diff >= 0)
        {
            func_01ffc404(OAM1_X(x), OAM0_Y(y),
                          (u16)(OAM2_PAL(pal) | OAM2_CHR(0x218 >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14)), Sprite_8x8,
                          0);
        }
        else
        {
            func_01ffc404(OAM1_X(x), OAM0_Y(y),
                          (u16)(OAM2_PAL(pal) | OAM2_CHR(0x21c >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14)), Sprite_8x8,
                          0);
        }

        x += 14;

        while (num != 0)
        {
            func_020208b0(num, 10, &num, &digit);
            func_01ffc404(OAM1_X(x), OAM0_Y(y),
                          (u16)(OAM2_PAL(pal) | OAM2_CHR((digit * 4 + 0x220) >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14)),
                          Sprite_8x8, 0);
            x -= 7;
        }

        return;
    }

    /* AC */ virtual s32 vfunc_ac(MenuItemState * menuItemState, s32 bg, s32 tileNum, s32 pal, s32 unused)
    {
        ScreenState * screenSt;
        char * text;
        s32 x;
        s32 y;
        s32 width;
        s32 num;

        x = menuItemState->unk_04;
        y = menuItemState->unk_05;

        screenSt = gpActiveScreenSt;
        width = 0;
        text = this->vfunc_04(menuItemState);
        width += func_0202972c(
            data_021970c4, text, screenSt->bgTiles[bg], screenSt->tilemap[bg], x, y, tileNum, pal, 32, 0, 0);

        if (!this->vfunc_e0())
        {
            data_021970c4->colorTable = data_021970cc[MENU_COLOR_BLUE];
        }

        screenSt = gpActiveScreenSt;
        num = this->vfunc_d8();
        func_02029850(data_021970c4, num, screenSt->bgTiles[bg], screenSt->tilemap[bg], x + 11, y, tileNum + width, pal, 0);

        data_021970c4->colorTable = data_021970cc[MENU_COLOR_WHITE];

        width += 6;
        return width;
    }

    /* C4 */ virtual u32 vfunc_c4(void)
    {
        return 20;
    }

    /* D0 */ virtual u32 vfunc_d0(void)
    {
        return 1;
    }

    /* D8 */ virtual u8 vfunc_d8(void) = 0;
    /* DC */ virtual void vfunc_dc(s32) = 0;
    /* E0 */ virtual BOOL vfunc_e0(void) = 0;
    /* E4 */ virtual s32 vfunc_e4(void) = 0;
    /* E8 */ virtual s32 vfunc_e8(void) = 0;

    /* EC */ virtual s32 vfunc_ec(void)
    {
        return 1;
    }
};

class RefinePower : public RefineParamMenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        return GetText("MP_POW");
    }

    /* D8 */ virtual u8 vfunc_d8(void)
    {
        return func_020518d0()->unk_5c[REFINE_PARAM_MIGHT];
    }

    /* DC */ virtual void vfunc_dc(s32 value)
    {
        func_020518d0()->unk_5c[REFINE_PARAM_MIGHT] = value;
        return;
    }

    /* E0 */ virtual BOOL vfunc_e0(void)
    {
        u8 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->might;
        return IsSameParam(value, this->vfunc_d8());
    }

    /* E4 */ virtual s32 vfunc_e4(void)
    {
        s32 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->might - 10;
        if (value < 0)
        {
            value = 0;
        }

        return value;
    }

    /* E8 */ virtual s32 vfunc_e8(void)
    {
        s32 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->might + 10;
        if (value > 30)
        {
            value = 30;
        }

        return value;
    }
};

class RefineHit : public RefineParamMenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        return GetText("MP_HIT");
    }

    /* D8 */ virtual u8 vfunc_d8(void)
    {
        return func_020518d0()->unk_5c[REFINE_PARAM_HIT];
    }

    /* DC */ virtual void vfunc_dc(s32 value)
    {
        func_020518d0()->unk_5c[REFINE_PARAM_HIT] = value;
        return;
    }

    /* E0 */ virtual BOOL vfunc_e0(void)
    {
        u8 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->hit;
        return IsSameParam(value, this->vfunc_d8());
    }

    /* E4 */ virtual s32 vfunc_e4(void)
    {
        s32 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->hit - 50;
        if (value < 0)
        {
            value = 0;
        }

        return value;
    }

    /* E8 */ virtual s32 vfunc_e8(void)
    {
        s32 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->hit + 50;
        if (value > 200)
        {
            value = 200;
        }

        return value;
    }
};

class RefineCritical : public RefineParamMenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        return GetText("MP_CRIT");
    }

    /* D8 */ virtual u8 vfunc_d8(void)
    {
        return func_020518d0()->unk_5c[REFINE_PARAM_CRITICAL];
    }

    /* DC */ virtual void vfunc_dc(s32 value)
    {
        func_020518d0()->unk_5c[REFINE_PARAM_CRITICAL] = value;
        return;
    }

    /* E0 */ virtual BOOL vfunc_e0(void)
    {
        u8 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->critical;
        return IsSameParam(value, this->vfunc_d8());
    }

    /* E4 */ virtual s32 vfunc_e4(void)
    {
        s32 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->critical - 30;
        if (value < 0)
        {
            value = 0;
        }

        return value;
    }

    /* E8 */ virtual s32 vfunc_e8(void)
    {
        s32 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->critical + 30;
        if (value > 50)
        {
            value = 50;
        }

        return value;
    }
};

class RefineWeight : public RefineParamMenuItem
{
public:
    /* 00 */ virtual char * vfunc_00(void)
    {
        return GetText("MP_WEI");
    }

    /* D8 */ virtual u8 vfunc_d8(void)
    {
        return func_020518d0()->unk_5c[REFINE_PARAM_WEIGHT];
    }

    /* DC */ virtual void vfunc_dc(s32 value)
    {
        func_020518d0()->unk_5c[REFINE_PARAM_WEIGHT] = value;
        return;
    }

    /* E0 */ virtual BOOL vfunc_e0(void)
    {
        u8 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->weight;
        return IsSameParam(value, this->vfunc_d8());
    }

    /* E4 */ virtual s32 vfunc_e4(void)
    {
        s32 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->weight - 10;
        if (value < 1)
        {
            value = 1;
        }

        return value;
    }

    /* E8 */ virtual s32 vfunc_e8(void)
    {
        s32 value;
        Item * item;
        ItemData * data;
        Unit * unit;
        s32 index;

        index = func_020518d0()->unk_5b;
        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;
        value = data->weight + 10;
        if (value > 30)
        {
            value = 30;
        }

        return value;
    }

    /* EC */ virtual s32 vfunc_ec(void)
    {
        return 0;
    }
};

class RefineYes : public MenuItem
{
public:
    /* 04 */ virtual char * vfunc_04(MenuItemState * unused)
    {
        return GetText("M_はい");
    }

    /* 1C */ virtual s32 vfunc_1c(void)
    {
        func_020518d0()->unk_3c = 1;
        UnlockMenu(func_0202ffd8(NULL));
        return MENU_ACTION_x40 | MENU_ACTION_x4;
    }

    /* C4 */ virtual u32 vfunc_c4(void)
    {
        return MENU_COLOR_GREEN;
    }
};

class RefineNo : public MenuItem
{
public:
    /* 04 */ virtual char * vfunc_04(MenuItemState * unused)
    {
        return GetText("M_いいえ");
    }

    /* 24 */ virtual s32 vfunc_24(Menu * unused, MenuItemState * unused2)
    {
        func_020518d0()->unk_3c = 2;
        return MENU_ACTION_x80 | MENU_ACTION_x1;
    }

    /* C4 */ virtual u32 vfunc_c4(void)
    {
        return MENU_COLOR_GREEN;
    }
};

class ShopYes : public DialogItem
{
public:
    /* 04 */ virtual char * vfunc_04(MenuItemState * unused)
    {
        return GetText("M_はい");
    }

    /* 1C */ virtual s32 vfunc_1c(void)
    {
        func_020518d0()->unk_3c = 1;
        return MENU_ACTION_x40 | MENU_ACTION_x1;
    }
};

class ShopNo : public DialogItem
{
public:
    /* 04 */ virtual char * vfunc_04(MenuItemState * unused)
    {
        return GetText("M_いいえ");
    }

    /* 24 */ virtual s32 vfunc_24(Menu * unused, MenuItemState * unused2)
    {
        func_020518d0()->unk_3c = 2;
        return MENU_ACTION_x80 | MENU_ACTION_x1;
    }
};

class ShopListItem : public menu::ScrollMenuItem
{
public:
    /* 04 */ virtual s32 vfunc_04(void)
    {
        return 40;
    }

    /* 08 */ virtual s32 vfunc_08(void)
    {
        return 25;
    }
};

class BuyItem : public ShopListItem
{
public:
    /* 14 */ virtual void
    vfunc_14(menu::ScrollMenu * menu, s32 index, s32 bg, u16 * tilemap, s32 x, u32 y, s32 chr, u32 pal)
    {
        s32 iconPal;
        struct VmMap_Common * vmMap;
        s32 color;
        Unit * unit;
        ItemData * data;
        shop::Shop * proc;
        s32 price;

        data = data_02197564[index].unk_00;

        if (data->weaponIcon != 0)
        {
            if (!func_020514a4())
            {
                iconPal = 4;
            }
            else
            {
                vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_IconItem"));
                iconPal = vmMap->unk_06;
            }

            func_0203565c(static_cast<u8 *>(gpActiveScreenSt->bgTiles[bg]) + chr * 0x20, data->weaponIcon, 1);
            func_020113d0(tilemap + (x + 1) + y * 0x20, (u16)chr, (u16)iconPal);
        }

        proc = func_020518d0();
        unit = proc->unk_38;

        if (unit == NULL)
        {
            color = MENU_COLOR_WHITE;
        }
        else if (unit->CanEquip(data, 1))
        {
            color = MENU_COLOR_WHITE;
        }
        else if (data->IsUsableBy(unit))
        {
            color = MENU_COLOR_WHITE;
        }
        else
        {
            color = MENU_COLOR_GRAY;
        }

        if (data->attributes & IA_UNK_63)
        {
            data_021970c4->colorTable = data_021970cc[MENU_COLOR_BLUE];
        }
        else
        {
            data_021970c4->colorTable = data_021970cc[color];
        }

        func_020295ec(data_021970c4, func_0203802c(data), gpActiveScreenSt->bgTiles[bg], tilemap, x + 3, y, chr + 4, pal, 0,
                      0);

        data_021970c4->colorTable = data_021970cc[color];

        if (data->uses != 0)
        {
            func_02029850(data_021970c4, data->uses, gpActiveScreenSt->bgTiles[bg], tilemap, x + 15, y, chr + 18, pal, 0);
        }

        color = this->vfunc_4c(index, menu->unk_20[index]);

        if (color == MENU_COLOR_WHITE && proc->HasSilverCard())
        {
            color = MENU_COLOR_BLUE;
        }

        data_021970c4->colorTable = data_021970cc[color];

        data = data_02197564[index].unk_00;
        price = data->uses != 0 ? data->price * data->uses : data->price;

        if (func_020518d0()->HasSilverCard())
        {
            price >>= 1;
        }

        func_02029850(data_021970c4, price, gpActiveScreenSt->bgTiles[bg], tilemap, x + 23, y, chr + 22, pal, 0);
        func_020295ec(data_021970c4, GetText("MD_GOLD"), gpActiveScreenSt->bgTiles[bg], tilemap, x + 24, y, chr + 32, pal, 0,
                      0);

        return;
    }

    /* 1C */ virtual s32 vfunc_1c(menu::ScrollMenu * menu, s32 index)
    {
        ItemData * data;
        s32 price;

        data = data_02197564[index].unk_00;
        price = data->uses != 0 ? data->price * data->uses : data->price;

        if (func_020518d0()->HasSilverCard())
        {
            price >>= 1;
        }

        func_02039f40(0, price);
        func_020518d0()->unk_3c = index + 6;
        func_02033fd8(menu);

        return 0x40;
    }

    /* 34 */ virtual void vfunc_34(s32 index)
    {
        DrawShopItemHelp(data_02197564[index].unk_00);
        return;
    }

    /* 3C */ virtual void vfunc_3c(void)
    {
        s32 bg;

        bg = GetFontBg();

        func_02010f98(gpActiveScreenSt->tilemap[bg] + 0x280, 0x20, 4);
        gpActiveScreenSt->unk_3e |= 1 << bg;

        return;
    }

    /* 48 */ virtual s32 vfunc_48(s32 index)
    {
        UnkStruct_02197564 * entry;
        ItemData * data;
        s32 price;

        func_020518d0();
        entry = &data_02197564[index];

        if (entry->IsEmpty())
        {
            return 2;
        }

        if (entry->IsSoldOut())
        {
            return 2;
        }

        data = data_02197564[index].unk_00;
        price = data->uses != 0 ? data->price * data->uses : data->price;

        if (func_020518d0()->HasSilverCard())
        {
            price >>= 1;
        }

        return price > data_02196f20->unk_190 ? 1 : 0;
    }
};

class SellItem : public ShopListItem
{
public:
    /* 14 */ virtual void
    vfunc_14(menu::ScrollMenu * menu, s32 index, s32 bg, u16 * tilemap, s32 x, u32 y, s32 chr, u32 pal)
    {
        ItemData * data;
        Item * item;
        s32 iconPal;
        s32 color;
        Unit * unit;
        struct VmMap_Common * vmMap;
        u8 uses;
        s32 price;

        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;

        if (data->weaponIcon != 0)
        {
            if (!func_020514a4())
            {
                iconPal = 4;
            }
            else
            {
                vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_IconItem"));
                iconPal = vmMap->unk_06;
            }

            func_0203565c(static_cast<u8 *>(gpActiveScreenSt->bgTiles[bg]) + chr * 0x20, data->weaponIcon, 1);
            func_020113d0(tilemap + (x + 1) + y * 0x20, (u16)chr, (u16)iconPal);
        }

        unit = func_020518d0()->unk_38;

        if (unit == NULL)
        {
            color = MENU_COLOR_WHITE;
        }
        else if (unit->CanEquip(data, 1))
        {
            color = MENU_COLOR_WHITE;
        }
        else if (data->IsUsableBy(unit))
        {
            color = MENU_COLOR_WHITE;
        }
        else
        {
            color = MENU_COLOR_GRAY;
        }

        if (data->attributes & IA_UNK_63)
        {
            data_021970c4->colorTable = data_021970cc[MENU_COLOR_BLUE];
        }
        else
        {
            data_021970c4->colorTable = data_021970cc[color];
        }

        func_020295ec(data_021970c4, func_0203802c(data), gpActiveScreenSt->bgTiles[bg], tilemap, x + 3, y, chr + 4, pal, 0,
                      0);

        data_021970c4->colorTable = data_021970cc[color];

        if (data->uses != 0)
        {
            unit = func_020518d0()->unk_38;

            if (unit != NULL)
            {
                item = &unit->items[index];
            }
            else if (data_0219758c[index] == -1)
            {
                item = NULL;
            }
            else
            {
                item = &gConvoy[data_0219758c[index]];
            }

            func_02029850(data_021970c4, item->uses, gpActiveScreenSt->bgTiles[bg], tilemap, x + 14, y, chr + 18, pal, 0);
            func_020295ec(data_021970c4, "／", gpActiveScreenSt->bgTiles[bg], tilemap, x + 15, y, chr + 22, pal, 0, 0);
            func_02029850(data_021970c4, data->uses, gpActiveScreenSt->bgTiles[bg], tilemap, x + 17, y, chr + 24, pal, 0);
        }

        if (menu->unk_20[index] == 1)
        {
            return;
        }

        data_021970c4->colorTable = data_021970cc[this->vfunc_4c(index, menu->unk_20[index])];

        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        uses = item->uses;
        data = item->GetData();
        price = data->uses != 0 ? data->price * uses : data->price;

        func_02029850(data_021970c4, price >> 1, gpActiveScreenSt->bgTiles[bg], tilemap, x + 23, y, chr + 28, pal, 0);
        func_020295ec(data_021970c4, GetText("MD_GOLD"), gpActiveScreenSt->bgTiles[bg], tilemap, x + 24, y, chr + 38, pal, 0,
                      0);

        return;
    }

    /* 1C */ virtual s32 vfunc_1c(menu::ScrollMenu * menu, s32 index)
    {
        Item * item;
        ItemData * data;
        u8 uses;
        s32 price;
        Unit * unit;

        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        uses = item->uses;
        data = item->GetData();
        price = data->uses != 0 ? data->price * uses : data->price;
        func_02039f40(0, price >> 1);
        func_020518d0()->unk_3c = index + 6;
        func_02033fd8(menu);
        return 0x40;
    }

    /* 34 */ virtual void vfunc_34(s32 index)
    {
        Item * item;
        ItemData * data;
        Unit * unit;

        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = (item != NULL) ? item->GetData() : NULL;
        DrawShopItemHelp(data);
        return;
    }

    /* 3C */ virtual void vfunc_3c(void)
    {
        s32 bg;

        bg = GetFontBg();

        func_02010f98(gpActiveScreenSt->tilemap[bg] + 0x280, 0x20, 4);
        gpActiveScreenSt->unk_3e |= 1 << bg;

        return;
    }

    /* 48 */ virtual s32 vfunc_48(s32 index)
    {
        Item * item;
        ItemData * data;
        Unit * unit;

        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;

        if (data == NULL || GetItemDBIndex(data) == 0)
        {
            return 2;
        }

        return (data->attributes & (IA_UNSELLABLE | IA_FIRE_EMBLEM)) != 0;
    }
};

class RefineItem : public ShopListItem
{
public:
    /* 14 */ virtual void
    vfunc_14(menu::ScrollMenu * menu, s32 index, s32 bg, u16 * tilemap, s32 x, u32 y, s32 chr, u32 pal)
    {
        ItemData * data;
        Item * item;
        s32 iconPal;
        s32 color;
        Unit * unit;
        struct VmMap_Common * vmMap;

        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;

        if (data->weaponIcon != 0)
        {
            if (!func_020514a4())
            {
                iconPal = 4;
            }
            else
            {
                vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_IconItem"));
                iconPal = vmMap->unk_06;
            }

            func_0203565c(static_cast<u8 *>(gpActiveScreenSt->bgTiles[bg]) + chr * 0x20, data->weaponIcon, 1);
            func_020113d0(tilemap + (x + 1) + y * 0x20, (u16)chr, (u16)iconPal);
        }

        unit = func_020518d0()->unk_38;

        if (unit == NULL)
        {
            color = MENU_COLOR_WHITE;
        }
        else if (unit->CanEquip(data, 1))
        {
            color = MENU_COLOR_WHITE;
        }
        else if (data->IsUsableBy(unit))
        {
            color = MENU_COLOR_WHITE;
        }
        else
        {
            color = MENU_COLOR_GRAY;
        }

        if (data->attributes & IA_UNK_63)
        {
            data_021970c4->colorTable = data_021970cc[MENU_COLOR_BLUE];
        }
        else
        {
            data_021970c4->colorTable = data_021970cc[color];
        }

        func_020295ec(data_021970c4, func_0203802c(data), gpActiveScreenSt->bgTiles[bg], tilemap, x + 3, y, chr + 4, pal, 0,
                      0);

        data_021970c4->colorTable = data_021970cc[color];

        if (data->uses != 0)
        {
            unit = func_020518d0()->unk_38;

            if (unit != NULL)
            {
                item = &unit->items[index];
            }
            else if (data_0219758c[index] == -1)
            {
                item = NULL;
            }
            else
            {
                item = &gConvoy[data_0219758c[index]];
            }

            func_02029850(data_021970c4, item->uses, gpActiveScreenSt->bgTiles[bg], tilemap, x + 14, y, chr + 18, pal, 0);
            func_020295ec(data_021970c4, "／", gpActiveScreenSt->bgTiles[bg], tilemap, x + 15, y, chr + 22, pal, 0, 0);
            func_02029850(data_021970c4, data->uses, gpActiveScreenSt->bgTiles[bg], tilemap, x + 17, y, chr + 24, pal, 0);
        }

        data_021970c4->colorTable = data_021970cc[this->vfunc_4c(index, menu->unk_20[index])];

        if (menu->unk_20[index] != 1)
        {
            func_0202972c(data_021970c4, GetText("MSHOP_可"), gpActiveScreenSt->bgTiles[bg], tilemap, x + 22, y, chr + 28, pal,
                          16, 0, 0);
        }
        else
        {
            func_0202972c(data_021970c4, GetText("MSHOP_不可"), gpActiveScreenSt->bgTiles[bg], tilemap, x + 22, y, chr + 28,
                          pal, 16, 0, 0);
        }

        return;
    }

    /* 1C */ virtual s32 vfunc_1c(menu::ScrollMenu * menu, s32 index)
    {
        func_020518d0()->unk_3c = index + 6;
        func_02033fd8(menu);
        return 0x40;
    }

    /* 34 */ virtual void vfunc_34(s32 index)
    {
        Item * item;
        ItemData * data;
        Unit * unit;

        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = (item != NULL) ? item->GetData() : NULL;
        DrawShopItemHelp(data);
        return;
    }

    /* 3C */ virtual void vfunc_3c(void)
    {
        s32 bg;

        bg = GetFontBg();

        func_02010f98(gpActiveScreenSt->tilemap[bg] + 0x280, 0x20, 4);
        gpActiveScreenSt->unk_3e |= 1 << bg;

        return;
    }

    /* 48 */ virtual s32 vfunc_48(s32 index)
    {
        Item * item;
        ItemData * data;
        Unit * unit;

        unit = func_020518d0()->unk_38;

        if (unit != NULL)
        {
            item = &unit->items[index];
        }
        else if (data_0219758c[index] == -1)
        {
            item = NULL;
        }
        else
        {
            item = &gConvoy[data_0219758c[index]];
        }

        data = item != NULL ? item->GetData() : NULL;

        if (data == NULL || GetItemDBIndex(data) == 0)
        {
            return 2;
        }

        return !data->IsRefinableItem() ? 1 : 0;
    }
};

class ShopWhoMenuItem : public menu::ScrollMenuItem
{
public:
    /* 04 */ virtual s32 vfunc_04(void)
    {
        return 12;
    }

    /* 08 */ virtual s32 vfunc_08(void)
    {
        return 9;
    }

    /* 0C */ virtual s32 vfunc_0c(void)
    {
        return 3;
    }

    /* 14 */ virtual void
    vfunc_14(menu::ScrollMenu * menu, s32 index, s32 bg, u16 * tilemap, s32 x, u32 y, s32 chr, u32 pal)
    {
        Unit * unit;
        char * name;

        unit = data_02197544[index];

        data_021970c4->colorTable = data_021970cc[this->vfunc_4c(index, menu->unk_20[index])];

        if (unit != NULL)
        {
            name = unit->_0203c284();
        }
        else
        {
            name = GetText("MPID_TRANSPORTER");
        }

        func_0202972c(data_021970c4, name, gpActiveScreenSt->bgTiles[bg], tilemap, x + 3, y + 1, chr, pal, 48, 0, 0);

        return;
    }

    /* 1C */ virtual s32 vfunc_1c(menu::ScrollMenu * menu, s32 index)
    {
        s32 x;
        s32 y;
        Unit * unit;

        if (menu->unk_20[index] == 1)
        {
            return MENU_ACTION_x100;
        }

        x = menu->unk_52;
        func_020518d0()->unk_50 = x;
        y = menu->unk_54;
        func_020518d0()->unk_54 = y;
        unit = data_02197544[index];
        func_020518d0()->unk_38 = unit;
        func_020518d0()->unk_3c = 1;

        return MENU_ACTION_x40 | MENU_ACTION_x1;
    }

    /* 34 */ virtual void vfunc_34(s32 index)
    {
        s32 bg;
        char * name;
        s32 i;
        ItemData * data;
        s32 color;
        s32 chr;
        s32 y;
        shop::Shop * proc;
        u8 face;
        struct FaceInfo * info;
        void * buf;
        s32 ofs;
        Item * item;
        Unit * unit;

        unit = data_02197544[index];
        bg = GetFontBg();
        chr = 0x150;

        if (unit != NULL)
        {
            name = unit->_0203c284();
        }
        else
        {
            name = GetText("MPID_TRANSPORTER");
        }

        func_0202972c(data_021970c4, name, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 1, 11, 0x1dc, 0, 40,
                      1, 0);

        for (i = 0, y = 13; i < UNIT_ITEM_COUNT; i++)
        {
            if (unit != NULL)
            {
                item = &unit->items[i];
            }
            else if (data_0219758c[i] == -1)
            {
                item = NULL;
            }
            else
            {
                item = &gConvoy[data_0219758c[i]];
            }

            if (item == NULL)
            {
                break;
            }

            data = item->GetData();

            if (GetItemDBIndex(data) == 0)
            {
                break;
            }

            if (data->weaponIcon != 0)
            {
                func_0203565c(static_cast<u8 *>(gpActiveScreenSt->bgTiles[bg]) + chr * 0x20, data->weaponIcon, 1);
                func_020113d0(gpActiveScreenSt->tilemap[bg] + 2 + (y << 5), (u16)chr, 4);
            }

            if (unit == NULL)
            {
                color = MENU_COLOR_WHITE;
            }
            else if (unit->CanEquip(data, 1))
            {
                color = MENU_COLOR_WHITE;
            }
            else if (data->IsUsableBy(unit))
            {
                color = MENU_COLOR_WHITE;
            }
            else
            {
                color = MENU_COLOR_GRAY;
            }

            if (data->attributes & IA_UNK_63)
            {
                data_021970c4->colorTable = data_021970cc[MENU_COLOR_BLUE];
            }
            else
            {
                data_021970c4->colorTable = data_021970cc[color];
            }

            func_020295ec(data_021970c4, func_0203802c(data), gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg],
                          4, y, chr + 4, 0, 0, 0);

            data_021970c4->colorTable = data_021970cc[color];

            if (data->uses != 0)
            {
                func_02029850(data_021970c4, item->uses, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 13,
                              y, chr + 18, 0, 0);
                func_020295ec(data_021970c4, "／", gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 14, y,
                              chr + 22, 0, 0, 0);
                func_02029850(data_021970c4, data->uses, gpActiveScreenSt->bgTiles[bg], gpActiveScreenSt->tilemap[bg], 16,
                              y, chr + 24, 0, 0);
            }

            chr += 28;
            y += 2;
        }

        data_021970c4->colorTable = data_021970cc[MENU_COLOR_WHITE];
        gpActiveScreenSt->unk_3e |= 1 << bg;

        proc = func_020518d0();
        face = proc->unk_5a + 1;
        face &= 1;
        proc->unk_5a = face;
        ofs = face * 0xa2 + 0x94;

        if (unit != NULL)
        {
            info = static_cast<struct FaceInfo *>(func_02037f88(unit->pPersonData, unit));
        }
        else
        {
            info = static_cast<struct FaceInfo *>(HashTable::Get1("FID_P_CARRIER"));
        }

        func_020a8f40("/sf");
        func_0201177c(info->sfImgFile, (void *)(gpActiveScreenSt->objVram + ofs * 0x20));

        buf = gHeap.Alloc(0x100);
        LoadFileWithOffset(info->sfPalFile, static_cast<u16 *>(buf), gHeap.SizeOf(buf), 0);
        func_0202079c((s32)buf, 0, face * 0x200, gHeap.SizeOf(buf), 1);

        return;
    }

    /* 3C */ virtual void vfunc_3c(void)
    {
        s32 bg;

        bg = GetFontBg();

        func_02010f98(gpActiveScreenSt->tilemap[bg] + 1 + 11 * 0x20, 5, 2);
        func_02010f98(gpActiveScreenSt->tilemap[bg] + 2 + 13 * 0x20, 15, 10);
        gpActiveScreenSt->unk_3e |= 1 << bg;

        return;
    }

    /* 48 */ virtual s32 vfunc_48(s32 unused)
    {
        return 0;
    }
};

class ShopListMenu : public menu::ScrollMenu
{
public:
    STRUCT_PAD(0x80, 0x84);

    ShopListMenu()
    {
        if (func_020514a4())
        {
            gMapStateManager->inputHandler->HideButton(0);
        }
        else
        {
            func_020518d0()->unk_4c->func_020354a0();
        }
    }

    /* 10 */ virtual void vfunc_10(void)
    {
        struct VmMap_Common * vmMap;
        u16 * tilemap;

        if (func_020514a4())
        {
            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Font"));
            this->unk_44 = vmMap->unk_07;
            this->unk_24 = vmMap->unk_04 + 0xC0;
            this->unk_28 = vmMap->unk_06;

            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Window"));
            this->unk_48 = vmMap->unk_07;
            this->unk_2c = vmMap->unk_04;
            this->unk_30 = vmMap->unk_06;

            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_MenuCursor"));
            this->unk_34 = vmMap->unk_04;
            this->unk_38 = vmMap->unk_06;

            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_OBJFree2"));
            this->unk_3c = vmMap->unk_04;
            this->unk_40 = vmMap->unk_06;

            this->unk_56 = 1;
            this->unk_57 = 2;

            if (data_02196f24->controlSettings == CONTROL_SETTINGS_BUTTONS)
            {
                this->unk_7f = 0;
            }
        }
        else
        {
            this->unk_44 = GetFontBg();
            this->unk_24 = 0xC0;
            this->unk_28 = 0;
            this->unk_48 = GetWindowBg();
            this->unk_2c = 0x40;
            this->unk_30 = 5;
            this->unk_34 = 0;
            this->unk_38 = 0;
            this->unk_3c = 8;
            this->unk_40 = 1;
            this->unk_56 = 1;
            this->unk_57 = 2;
        }

        tilemap = gpActiveScreenSt->tilemap[2];

        if (!func_020514a4())
        {
            LoadShopWindow();
        }

        func_020a8f40("/shop");
        func_02011a30("list.rect", tilemap + 0x4A0, this->unk_2c, this->unk_30);

        this->unk_4d = 8;

        return;
    }

    /* 4C */ virtual void vfunc_4c(s32 frame)
    {
        s32 brightness;

        brightness = Interpolate(0, 0, -16, frame, 4);

        if (func_020514a4())
        {
            gMapStateManager->unk_14->unk_26 = brightness;
        }
        else
        {
            func_02051858(ABS(brightness) >> 1);
        }

        return;
    }

    /* 54 */ virtual void vfunc_54(void)
    {
        u8 width;
        u16 * src;
        s32 page;
        s32 scale;
        u8 height;

        src = gpActiveScreenSt->tilemap[2] + 0x400;
        scale = Interpolate(0, 0, 0x100, this->vfunc_1c(), 4);

        width = this->unk_60;
        height = this->unk_61;
        page = IntSys_Div(this->unk_54, this->unk_5d);
        this->vfunc_2c(gpActiveScreenSt->tilemap[2] + 0x400, this->unk_4c + 1,
                       this->unk_4d + 1 + height * page, width, height);
        func_0201122c(src + 1 + 5 * 0x20, gpActiveScreenSt->tilemap[this->unk_48] + 1 + 5 * 0x20, 30, 17, scale, 0x100, 0,
                      0);
        width = this->unk_60;
        page = IntSys_Div(this->unk_54, this->unk_5d);
        this->vfunc_38(gpActiveScreenSt->tilemap[2] + 0x400, this->unk_4c + 1,
                       this->unk_4d + 1 + this->unk_61 * page, width, this->unk_61);

        gpActiveScreenSt->unk_3e |= 1 << this->unk_48;

        return;
    }

    /* 58 */ virtual void vfunc_58(void)
    {
        s32 scale;

        scale = Interpolate(0, 0, 0x100, this->vfunc_1c(), 4);

        func_020111a4(gpActiveScreenSt->tilemap[this->unk_48] + 1 + 5 * 0x20, 30, 17, scale, 0x100);
        gpActiveScreenSt->unk_3e |= 1 << this->unk_48;

        return;
    }

    /* 7C */ virtual s32 vfunc_7c(s32 action)
    {
        func_020518d0()->unk_3c = 0;
        return action;
    }

    /* AC */ virtual BOOL vfunc_ac(void)
    {
        if (func_020514a4())
        {
            if (gMapStateManager->inputHandler->_021a5650(0))
            {
                return TRUE;
            }
        }
        else
        {
            if (func_020518d0()->unk_4c->func_02035450())
            {
                return TRUE;
            }
        }

        return FALSE;
    }

    /* DC */ virtual void vfunc_dc(void)
    {
        struct VmMap_Common * vmMap;
        s32 bg;
        s32 chr;
        s32 pal;

        bg = this->unk_44;

        if (func_020514a4())
        {
            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_Font"));
            chr = vmMap->unk_04 + 0x80;
            pal = vmMap->unk_06;
        }
        else
        {
            chr = 0x80;
            pal = 0;
        }

        chr += func_020295ec(data_021970c4, GetText("MD_GOODS"), gpActiveScreenSt->bgTiles[bg],
                             gpActiveScreenSt->tilemap[bg], 6, 6, chr, pal, 0, 0);
        chr += func_020295ec(data_021970c4, GetText("MD_TIMES"), gpActiveScreenSt->bgTiles[bg],
                             gpActiveScreenSt->tilemap[bg], 17, 6, chr, pal, 0, 0);

        if (func_020518d0()->unk_48 != 5)
        {
            func_020295ec(data_021970c4, GetText("MD_PRICE"), gpActiveScreenSt->bgTiles[bg],
                          gpActiveScreenSt->tilemap[bg], 25, 6, chr, pal, 0, 0);
        }
        else
        {
            func_020295ec(data_021970c4, GetText("MD_REFINE"), gpActiveScreenSt->bgTiles[bg],
                          gpActiveScreenSt->tilemap[bg], 25, 6, chr, pal, 0, 0);
        }

        return;
    }

    /* E4 */ virtual void vfunc_e4(void)
    {
        func_02010f98(gpActiveScreenSt->tilemap[this->unk_44] + 3 + 6 * 0x20, 26, 2);
        return;
    }

    /* E8 */ virtual void vfunc_e8(void)
    {
        func_02033efc(this);

        if (!func_020514a4())
        {
            func_020515c0(this->unk_18, 504, 12, 0);
        }

        return;
    }

    /* EC */ virtual ~ShopListMenu()
    {
        if (func_020514a4())
        {
            gMapStateManager->unk_14->unk_26 = 0;
        }

        if (func_020514a4())
        {
            gMapStateManager->inputHandler->ShowButton(0);
        }
        else
        {
            func_020518d0()->unk_4c->func_020354bc(0);
        }
    }
};

class SellMenu : public ShopListMenu
{
public:
    /* 84 */ s32 unk_84;

    SellMenu()
    {
        this->unk_84 = -1;
    }

    /* 48 */ virtual void vfunc_48(void)
    {
        s32 index;
        s32 x;
        s32 y;
        s32 chr;
        s32 pal;
        struct VmMap_Common * vmMap;

        index = this->unk_84;

        if (index == -1)
        {
            return;
        }

        x = func_02032f6c(this, 0) * 8 + 4;
        y = func_02032f94(this, index) * 8 + 4;

        if (!((y >= (this->unk_4d + 1) * 8) & (y + 12 <= (this->unk_4d + 1 + this->unk_61 * this->unk_5e) * 8)))
        {
            return;
        }

        if (!func_020514a4())
        {
            chr = 72;
            pal = 6;
        }
        else
        {
            vmMap = static_cast<struct VmMap_Common *>(HashTable::Get2("VmMap_IconEquip"));
            chr = vmMap->unk_04;
            pal = vmMap->unk_06;
        }

        func_01ffc404(OAM1_X(x), OAM0_Y(y),
                      (u16)(OAM2_PAL(pal) | OAM2_LAYER(1) | OAM2_CHR(chr >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14)),
                      Sprite_16x16, 1);

        return;
    }

    /* D8 */ virtual void vfunc_d8(void)
    {
        s32 i;
        u16 index;
        Unit * unit;
        Item * item;

        this->menu::ScrollMenu::vfunc_d8();

        this->unk_84 = -1;

        for (i = 0; i < this->unk_64; i++)
        {
            index = this->unk_1c[i];

            unit = func_020518d0()->unk_38;

            if (unit != NULL)
            {
                item = &unit->items[index];
            }
            else if (data_0219758c[index] == -1)
            {
                item = NULL;
            }
            else
            {
                item = &gConvoy[data_0219758c[index]];
            }

            if (item->flags & ITEM_FLAG_EQUIPPED)
            {
                this->unk_84 = index;
                return;
            }
        }

        return;
    }
};

class ShopWhoMenu : public UnitScrollMenu
{
public:
    ShopWhoMenu()
    {
        if (func_020514a4())
        {
            gMapStateManager->inputHandler->HideButton(0);
        }
        else
        {
            func_020518d0()->unk_4c->func_020354a0();
        }
    }

    /* 10 */ virtual void vfunc_10(void)
    {
        u16 * tilemap;

        this->unk_44 = GetFontBg();
        this->unk_24 = 0xc0;
        this->unk_28 = 0;
        this->unk_48 = GetWindowBg();
        this->unk_2c = 0x40;
        this->unk_30 = 5;
        this->unk_34 = 0;
        this->unk_38 = 0;
        this->unk_3c = 8;
        this->unk_40 = 1;
        this->unk_4c = 19;
        this->unk_4d = 6;
        this->unk_52 = func_020518d0()->unk_50;
        this->unk_54 = func_020518d0()->unk_54;

        tilemap = gpActiveScreenSt->tilemap[2];

        LoadUnitSelectGraphics();

        func_020a8f40("/shop");
        func_0201177c("unitselect.sc", tilemap + 0x400);
        func_02010d98(tilemap + 0x400, 0x600, (u16)this->unk_2c, (u16)this->unk_30);

        RefreshConvoyList();
        return;
    }

    /* 48 */ virtual void vfunc_48(void)
    {
        u8 face;
        Unit * unit;
        s32 i;
        Item * item;

        this->UnitScrollMenu::vfunc_48();

        face = func_020518d0()->unk_5a;
        func_01ffc404(OAM1_X(12), OAM0_Y(12) | OAM0_256COLORS,
                      (u16)(OAM2_PAL(face) | OAM2_LAYER(2) |
                            OAM2_CHR((face * 0xa2 + 0x94) >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14)),
                      GetSmallFaceSprite(), 1);
        func_01ffc404(OAM1_X(0), OAM0_Y(80),
                      (u16)(OAM2_PAL(11) | OAM2_LAYER(2) | OAM2_CHR(0x1d8 >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14)),
                      Sprite_64x32, 0);

        unit = this->vfunc_f4(this->unk_1c[this->unk_52 * this->unk_5d + this->unk_54]);

        if (unit == NULL)
        {
            return;
        }

        item = unit->items;

        for (i = 0; i < UNIT_ITEM_COUNT; i++, item++)
        {
            if (item->flags & ITEM_FLAG_EQUIPPED)
            {
                func_01ffc404(OAM1_X(20), OAM0_Y(108),
                              (u16)(OAM2_PAL(6) | OAM2_LAYER(1) | OAM2_CHR(72 >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14)),
                              Sprite_16x16, 0);
            }
        }

        return;
    }

    /* 54 */ virtual void vfunc_54(void)
    {
        s32 scale;
        u16 * src;

        src = gpActiveScreenSt->tilemap[2] + 0x400;
        scale = Interpolate(0, 0, 0x100, this->vfunc_1c(), 4);

        this->vfunc_2c(gpActiveScreenSt->tilemap[2] + 0x400, this->unk_4c + 1,
                       this->unk_61 * IntSys_Div(this->unk_54, this->unk_5d) + this->unk_4d + 1, this->unk_60, this->unk_61);
        func_0201122c(src + 19 + 6 * 0x20, gpActiveScreenSt->tilemap[this->unk_48] + 19 + 6 * 0x20, 13, 17, scale,
                      0x100, 0, 0);
        this->vfunc_38(gpActiveScreenSt->tilemap[2] + 0x400, this->unk_4c + 1,
                       this->unk_61 * IntSys_Div(this->unk_54, this->unk_5d) + this->unk_4d + 1, this->unk_60, this->unk_61);
        func_0201122c(src + 1 * 0x20, gpActiveScreenSt->tilemap[this->unk_48] + 1 * 0x20, 12, 10, scale, 0x100, 0, 0);
        func_0201122c(src + 1 + 12 * 0x20, gpActiveScreenSt->tilemap[this->unk_48] + 1 + 12 * 0x20, 17, 12, scale,
                      0x100, 0, 0);

        gpActiveScreenSt->unk_3e |= 1 << this->unk_48;
    }

    /* 58 */ virtual void vfunc_58(void)
    {
        s32 scale;

        scale = Interpolate(0, 0, 0x100, this->vfunc_1c(), 4);

        func_020111a4(gpActiveScreenSt->tilemap[this->unk_48] + 19 + 6 * 0x20, 13, 17, scale, 0x100);
        func_020111a4(gpActiveScreenSt->tilemap[this->unk_48] + 1 * 0x20, 12, 10, scale, 0x100);
        func_020111a4(gpActiveScreenSt->tilemap[this->unk_48] + 1 + 12 * 0x20, 17, 12, scale, 0x100);
        gpActiveScreenSt->unk_3e |= 1 << this->unk_48;

        return;
    }

    /* 7C */ virtual s32 vfunc_7c(s32 action)
    {
        func_020518d0()->unk_50 = 0;
        func_020518d0()->unk_54 = 0;
        func_020518d0()->unk_3c = 0;
        return action;
    }

    /* AC */ virtual BOOL vfunc_ac(void)
    {
        if (func_020514a4())
        {
            if (gMapStateManager->inputHandler->_021a5650(0))
            {
                return TRUE;
            }
        }
        else
        {
            if (func_020518d0()->unk_4c->func_02035450())
            {
                return TRUE;
            }
        }

        return FALSE;
    }

    /* EC */ virtual ~ShopWhoMenu()
    {
        if (func_020514a4())
        {
            gMapStateManager->inputHandler->ShowButton(0);
        }
        else
        {
            func_020518d0()->unk_4c->func_020354bc(0);
        }
    }

    /* F4 */ virtual Unit * vfunc_f4(s32 index)
    {
        return data_02197544[index];
    }
};
} // namespace shop

EC BOOL func_020514a4(void)
{
    if (data_02196f0c->IsBattlePrep())
    {
        return FALSE;
    }

    return data_02196f0c->state & GAME_STATE_UNK_25 ? FALSE : TRUE;
}

EC BOOL func_020514dc(void)
{
    if (data_02196f0c->state & GAME_STATE_UNK_25)
    {
        return FALSE;
    }

    return data_02196f0c->IsBattlePrep() ? TRUE : FALSE;
}

EC void func_02051514(shop::ProcItemHelpBrightOBJ * proc)
{
    proc->Init();
    return;
}

void shop::ProcItemHelpBrightOBJ::Init(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        func_01ffc404(OAM1_X(i * 64), OAM0_Y(160) | OAM0_BLEND,
                      (u16)(OAM2_PAL(this->unk_3c) | OAM2_LAYER(3) |
                            OAM2_CHR(this->unk_38 >> gpActiveScreenSt->dispIo->dispcnt.bit_13_14)),
                      Sprite_64x32, 128);
    }

    return;
}

EC void func_02053c58(shop::Shop * unused);
EC void func_02054478(shop::Shop * proc);
EC void func_02053dc0(shop::Shop * proc);
EC void func_02053d88(shop::Shop * proc);
EC void func_02053df8(shop::Shop * proc);
EC void func_02053e10(shop::Shop * proc);
EC void func_02053e1c(shop::Shop * proc);
EC void func_02053e28(shop::Shop * proc);
EC void func_02053e80(shop::Shop * proc);
EC void func_02053e8c(shop::Shop * proc);
EC void func_02053e98(shop::Shop * proc);
EC void func_02053eb0(shop::Shop * unused);
EC void func_02053ebc(shop::Shop * proc);
EC void func_02053ec8(shop::Shop * proc);
EC void func_02053ee0(shop::Shop * proc);
EC void func_02053eec(shop::Shop * proc);
EC void func_02053ef8(shop::Shop * proc);
EC void func_02054044(shop::Shop * proc);
EC void func_02053f10(shop::Shop * proc);
EC void func_02053f1c(shop::Shop * proc);
EC void func_02053fe8(shop::Shop * proc);
EC void func_02054000(shop::Shop * proc);
EC void func_02054018(shop::Shop * proc);
EC void func_02054050(shop::Shop * proc);
EC void func_02054068(shop::Shop * proc);
EC void func_02054080(shop::Shop * proc);
EC void func_0205408c(shop::Shop * proc);
EC void func_02054098(shop::Shop * proc);
EC void func_020540b0(shop::Shop * proc);
EC void func_020540bc(shop::Shop * proc);
EC void func_020540c8(shop::Shop * proc);
EC void func_02054170(shop::Shop * proc);
EC void func_020540e0(shop::Shop * proc);
EC void func_02054158(shop::Shop * proc);
EC void func_0205417c(shop::Shop * proc);
EC void func_02054194(shop::Shop * proc);
EC void func_020541a0(shop::Shop * proc);
EC void func_020541b8(shop::Shop * proc);
EC void func_020541c4(shop::Shop * proc);
EC void func_02054284(shop::Shop * proc);
EC void func_020541d0(shop::Shop * proc);
EC void func_020544b8(shop::Shop * unused);
EC void func_020541dc(shop::Shop * proc);
EC void func_020541f4(shop::Shop * proc);
EC void func_02054200(shop::Shop * proc);
EC void func_0205423c(shop::Shop * proc);
EC void func_0205420c(shop::Shop * proc);
EC void func_02054224(shop::Shop * proc);
EC void func_02054230(shop::Shop * proc);
EC void func_02054248(shop::Shop * proc);
EC void func_020542cc(shop::Shop * proc);
EC void func_0205435c(shop::Shop * unused);
EC void func_02054260(shop::Shop * proc);
EC void func_02054278(shop::Shop * proc);
EC void func_0205429c(shop::Shop * proc);
EC void func_020542b4(shop::Shop * proc);
EC void func_02054448(shop::Shop * proc);
EC void func_02053d20(shop::Shop * unused);
EC void func_02054498(shop::Shop * proc);

enum
{
    L_SHOP_HOW = 0,
    L_SHOP_HOW_MENU = 1,
    L_SHOP_WHO = 2,
    L_SHOP_BUY = 3,
    L_SHOP_BUY_PRICE = 4,
    L_SHOP_BUY_NO_MONEY = 5,
    L_SHOP_6 = 6,
    L_SHOP_BUY_YES = 7,
    L_SHOP_BUY_NO = 8,
    L_SHOP_FULL = 9,
    L_SHOP_GO_CONVOY = 10,
    L_SHOP_BUY_NO_GOODS = 11,
    L_SHOP_SELL = 12,
    L_SHOP_SELL_VALUABLE = 13,
    L_SHOP_SELL_PRICE = 14,
    L_SHOP_15 = 15,
    L_SHOP_SELL_YES = 16,
    L_SHOP_SELL_NO = 17,
    L_SHOP_SELL_NO_GOODS = 18,
    L_SHOP_REFINE_MATERIAL = 19,
    L_SHOP_REFINE_DISABLE = 20,
    L_SHOP_21 = 21,
    L_SHOP_REFINE_NO_GOODS = 22,
    L_SHOP_REFINE_PARAMETER = 23,
    L_SHOP_24 = 24,
    L_SHOP_REFINE_NO_MONEY = 25,
    L_SHOP_REFINE_NAMING = 26,
    L_SHOP_REFINE_COMPLETE = 27,
    L_SHOP_REFINE_PRICE = 28,
    L_SHOP_29 = 29,
    L_SHOP_REFINE_NO_MORE = 30,
    L_SHOP_END = 31,
};

extern struct ProcCmd data_020d6a88[];
extern struct ProcCmd ProcScr_Shop[];

EC void func_020515c0(ProcPtr parent, s32 chr, s32 pal, s32 coeff)
{
    new (Proc_Start(data_020d6a88, parent)) shop::ProcItemHelpBrightOBJ(chr, pal, coeff);
}

EC void func_02051858(s32 coeff)
{
    if (Proc_Find(data_020d6a88) == NULL)
    {
        return;
    }

    gpActiveScreenSt->dispIo->bldcnt.effect = 1;
    gpActiveScreenSt->dispIo->blend_coeff_a = coeff;
    gpActiveScreenSt->dispIo->blend_coeff_b = 16 - coeff;

    return;
}

EC shop::Shop * func_020518d0(void)
{
    return static_cast<shop::Shop *>(Proc_Find(ProcScr_Shop));
}

EC void func_020518e4(shop::Shop * proc, char * label, s32 unk)
{
    static char sBuffer[0x20];

    if (proc->unk_40 == SHOP_KIND_ARMORY)
    {
        func_020b6c98(sBuffer, "M武器屋_");
    }
    else if (proc->unk_40 == SHOP_KIND_VENDOR)
    {
        func_020b6c98(sBuffer, "M道具屋_");
    }
    else
    {
        func_020b6c98(sBuffer, "M秘密店_");
    }

    func_020b6e08(sBuffer, label);
    StartTalk(sBuffer, proc, unk);
    return;
}

s16 * data_0219758c;

// clang-format off

struct ProcCmd ProcScr_Shop[] =
{
    PROC_NAME,
    PROC_NAME,
    PROC_SLEEP(0),
    PROC_CALL(func_0204b39c),
    PROC_WHILE(_IsProcTutCardActive),
    PROC_CALL(func_02053c58),
    PROC_CALL(func_02054478),
    PROC_CALL(func_0204ac18),
    PROC_CALL(func_02053dc0),

PROC_LABEL(L_SHOP_HOW),
    PROC_REPEAT(func_02053d88),
    PROC_CALL(func_02053df8),

PROC_LABEL(L_SHOP_HOW_MENU),
    PROC_CALL(func_02053e10),
    PROC_CALL(func_02053e1c),

PROC_LABEL(L_SHOP_WHO),
    PROC_REPEAT(func_02053d88),
    PROC_CALL(func_02053e28),
    PROC_CALL(func_02053e80),
    PROC_CALL(func_02053e8c),

PROC_LABEL(L_SHOP_BUY),
    PROC_CALL(func_02053e98),
    PROC_CALL(func_02053eb0),

PROC_LABEL(L_SHOP_6),
    PROC_REPEAT(func_02053d88),
    PROC_CALL(func_02053ebc),
    PROC_02,

PROC_LABEL(L_SHOP_BUY_PRICE),
    PROC_CALL(func_02053ec8),
    PROC_CALL(func_02053ee0),
    PROC_CALL(func_02053eec),
    PROC_02,

PROC_LABEL(L_SHOP_BUY_NO_MONEY),
    PROC_CALL(func_02053ef8),
    PROC_CALL(func_02054044),
    PROC_GOTO(L_SHOP_6),

PROC_LABEL(L_SHOP_BUY_YES),
    PROC_CALL(func_02053f10),
    PROC_CALL(func_02053f1c),
    PROC_CALL(func_02054044),
    PROC_GOTO(L_SHOP_6),

PROC_LABEL(L_SHOP_BUY_NO),
    PROC_CALL(func_02053fe8),
    PROC_CALL(func_02054044),
    PROC_GOTO(L_SHOP_6),

PROC_LABEL(L_SHOP_FULL),
    PROC_CALL(func_02054000),
    PROC_CALL(func_02054044),
    PROC_GOTO(L_SHOP_6),

PROC_LABEL(L_SHOP_GO_CONVOY),
    PROC_CALL(func_02054018),
    PROC_CALL(func_02054044),
    PROC_GOTO(L_SHOP_6),

PROC_LABEL(L_SHOP_BUY_NO_GOODS),
    PROC_CALL(func_02054050),
    PROC_GOTO(L_SHOP_HOW),

PROC_LABEL(L_SHOP_SELL),
    PROC_CALL(func_02054068),
    PROC_CALL(func_02054080),

PROC_LABEL(L_SHOP_15),
    PROC_REPEAT(func_02053d88),
    PROC_CALL(func_0205408c),

PROC_LABEL(L_SHOP_SELL_PRICE),
    PROC_CALL(func_02054098),
    PROC_CALL(func_020540b0),
    PROC_CALL(func_020540bc),
    PROC_02,

PROC_LABEL(L_SHOP_SELL_VALUABLE),
    PROC_CALL(func_020540c8),
    PROC_CALL(func_02054170),
    PROC_GOTO(L_SHOP_15),

PROC_LABEL(L_SHOP_SELL_YES),
    PROC_CALL(func_020540e0),
    PROC_CALL(func_02054170),
    PROC_GOTO(L_SHOP_15),

PROC_LABEL(L_SHOP_SELL_NO),
    PROC_CALL(func_02054158),
    PROC_CALL(func_02054170),
    PROC_GOTO(L_SHOP_15),

PROC_LABEL(L_SHOP_SELL_NO_GOODS),
    PROC_CALL(func_0205417c),
    PROC_CALL(func_02054194),
    PROC_02,

PROC_LABEL(L_SHOP_REFINE_MATERIAL),
    PROC_CALL(func_020541a0),
    PROC_CALL(func_020541b8),

PROC_LABEL(L_SHOP_21),
    PROC_REPEAT(func_02053d88),
    PROC_CALL(func_020541c4),
    PROC_02,

PROC_LABEL(L_SHOP_REFINE_DISABLE),
    PROC_CALL(func_02054284),
    PROC_CALL(func_020541d0),
    PROC_GOTO(L_SHOP_21),

PROC_LABEL(L_SHOP_REFINE_PARAMETER),
    PROC_REPEAT(func_02053d88),
    PROC_CALL(func_020544b8),
    PROC_CALL(func_020541dc),
    PROC_CALL(func_020541f4),

PROC_LABEL(L_SHOP_24),
    PROC_REPEAT(func_02053d88),
    PROC_CALL(func_02054200),
    PROC_02,

PROC_LABEL(L_SHOP_REFINE_NO_MONEY),
    PROC_CALL(func_02053ef8),
    PROC_CALL(func_0205423c),
    PROC_GOTO(L_SHOP_6),

PROC_LABEL(L_SHOP_REFINE_PRICE),
    PROC_CALL(func_0205420c),
    PROC_CALL(func_02054224),
    PROC_CALL(func_02054230),
    PROC_02,

PROC_LABEL(L_SHOP_29),
    PROC_CALL(func_020541dc),
    PROC_CALL(func_0205423c),
    PROC_GOTO(L_SHOP_24),

PROC_LABEL(L_SHOP_REFINE_NAMING),
    PROC_CALL(func_02054248),
    PROC_REPEAT(func_02053d88),
    PROC_CALL(func_020542cc),
    PROC_CALL(func_0205435c),
    PROC_GOTO(L_SHOP_REFINE_COMPLETE),

PROC_LABEL(L_SHOP_REFINE_COMPLETE),
    PROC_CALL(func_02054260),
    PROC_CALL(func_02054278),
    PROC_GOTO(L_SHOP_HOW_MENU),

PROC_LABEL(L_SHOP_REFINE_NO_GOODS),
    PROC_CALL(func_0205429c),
    PROC_GOTO(L_SHOP_WHO),

PROC_LABEL(L_SHOP_REFINE_NO_MORE),
    PROC_CALL(func_020542b4),
    PROC_GOTO(L_SHOP_HOW),

PROC_LABEL(L_SHOP_END),
    PROC_REPEAT(func_02053d88),
    PROC_CALL(func_02054448),
    PROC_CALL(func_02053d20),
    PROC_CALL(func_0204aca8),
    PROC_CALL(func_02054498),
    PROC_CALL(func_0204b3b8),
    PROC_END,
};

// clang-format on

EC void func_02051964(shop::Shop * proc)
{
    static shop::HowBuy sHowBuy;
    static shop::HowSell sHowSell;
    static shop::HowRefine sHowRefine;
    static MenuItem * sShopHowMenuItems[] = {
        &sHowBuy, &sHowSell, &sHowRefine, NULL,
    };

    StartChildMenu(new shop::ShopHowMenu(), sShopHowMenuItems, proc, 1, 0);
    return;
}

EC void func_02051a60(shop::Shop * proc)
{
    switch (proc->unk_3c)
    {
        case 0:
            Proc_Goto(proc, L_SHOP_END, 0);
            return;

        case 3:
            if (IsBuyListSoldOut())
            {
                Proc_Goto(proc, L_SHOP_BUY_NO_GOODS, 0);
                return;
            }

            if (!func_020514a4())
            {
                Proc_Goto(proc, L_SHOP_WHO, 0);
                return;
            }

            Proc_Goto(proc, L_SHOP_BUY, 0);
            return;

        case 4:
            if (!func_020514a4())
            {
                Proc_Goto(proc, L_SHOP_WHO, 0);
                return;
            }

            if (static_cast<u8>(proc->unk_38->items[0].id ? TRUE : FALSE))
            {
                Proc_Goto(proc, L_SHOP_SELL, 0);
                return;
            }

            Proc_Goto(proc, L_SHOP_SELL_NO_GOODS, 0);
            return;

        case 5:
            if (!func_0204151c())
            {
                Proc_Goto(proc, L_SHOP_REFINE_NO_MORE, 0);
                return;
            }

            if (data_02196f0c->state & GAME_STATE_UNK_12)
            {
                Proc_Goto(proc, L_SHOP_REFINE_NO_MORE, 0);
                return;
            }

            Proc_Goto(proc, L_SHOP_WHO, 0);
            return;
    }
}

BOOL data_02197560;

EC void func_02051c1c(shop::Shop * proc)
{
    static shop::ShopWhoMenuItem sShopWhoMenuItem;
    shop::ShopWhoMenu * menu;
    s32 index;

    menu = new shop::ShopWhoMenu();
    index = func_020518d0()->unk_58;

    func_02031594(menu, &sShopWhoMenuItem, index, 1, 5, proc, 1);
    return;
}

EC void func_02051cd8(shop::Shop * proc)
{
    if (proc->unk_3c == 0)
    {
        Proc_Goto(proc, L_SHOP_HOW, 0);
        return;
    }

    switch (proc->unk_48)
    {
        case 3:
            Proc_Goto(proc, L_SHOP_BUY, 0);
            break;

        case 4:
            if (proc->unk_38 == NULL)
            {
                if (CountConvoyItems() != 0)
                {
                    Proc_Goto(proc, L_SHOP_SELL, 0);
                }
                else
                {
                    Proc_Goto(proc, L_SHOP_SELL_NO_GOODS, 0);
                }
            }
            else
            {
                if ((proc->unk_38->items[0].id != 0 ? TRUE : FALSE) & 0xFF)
                {
                    Proc_Goto(proc, L_SHOP_SELL, 0);
                }
                else
                {
                    Proc_Goto(proc, L_SHOP_SELL_NO_GOODS, 0);
                }
            }
            break;

        case 5:
            if (proc->unk_38 == NULL)
            {
                if (CountConvoyItems() != 0)
                {
                    Proc_Goto(proc, L_SHOP_REFINE_MATERIAL, 0);
                }
                else
                {
                    Proc_Goto(proc, L_SHOP_REFINE_NO_GOODS, 0);
                }
            }
            else
            {
                if ((proc->unk_38->items[0].id != 0 ? TRUE : FALSE) & 0xFF)
                {
                    Proc_Goto(proc, L_SHOP_REFINE_MATERIAL, 0);
                }
                else
                {
                    Proc_Goto(proc, L_SHOP_REFINE_NO_GOODS, 0);
                }
            }
            break;
    }

    return;
}

EC void func_02051e0c(void)
{
    static shop::BuyItem sBuyItem;

    func_02031594(new shop::ShopListMenu(), &sBuyItem, SHOP_ITEM_COUNT, 1, 5, NULL, 1);
    return;
}

EC void func_02051ec4(shop::Shop * proc)
{
    s32 index;
    s32 price;
    ItemData * data;

    if (proc->unk_3c == 0)
    {
        if (func_020514a4())
        {
            Proc_Goto(proc, L_SHOP_HOW, 0);
        }
        else
        {
            Proc_Goto(proc, L_SHOP_WHO, 0);
        }

        return;
    }

    index = proc->unk_3c - 6;
    func_020518d0()->unk_44 = index;

    data = data_02197564[index].unk_00;
    price = data->uses != 0 ? data->price * data->uses : data->price;

    if (func_020518d0()->HasSilverCard())
    {
        price >>= 1;
    }

    if (price > data_02196f20->unk_190)
    {
        Proc_Goto(proc, L_SHOP_BUY_NO_MONEY, 0);
    }
    else
    {
        Proc_Goto(proc, L_SHOP_BUY_PRICE, 0);
    }

    return;
}

EC void func_02051fc0(shop::Shop * proc)
{
    if (proc->unk_3c == 1)
    {
        Proc_Goto(proc, L_SHOP_BUY_YES, 0);
    }
    else
    {
        Proc_Goto(proc, L_SHOP_BUY_NO, 0);
    }

    return;
}

EC void func_020523b0(shop::Shop * proc)
{
    if (!IsBuyListSoldOut())
    {
        func_02053bfc(proc);
        return;
    }

    func_02053c38(proc);
    Proc_Goto(proc, L_SHOP_HOW, 0);
    return;
}

Unit ** data_02197544;
UnkStruct_02197564 * data_02197564;

EC void func_02052478(shop::Shop * proc)
{
    static shop::SellItem sSellItem;
    shop::SellMenu * menu;
    s32 count;

    menu = new shop::SellMenu();
    count = UNIT_ITEM_COUNT;

    if (func_020518d0()->unk_38 == NULL)
    {
        count = CONVOY_ITEM_COUNT;
    }

    func_02031594(menu, &sSellItem, count, 1, 5, NULL, 1);
    return;
}

EC void func_02052558(shop::Shop * proc)
{
    s32 index;
    Item * item;
    ItemData * data;
    Unit * unit;

    if (proc->unk_3c == 0)
    {
        if (func_020514a4())
        {
            Proc_Goto(proc, L_SHOP_HOW, 0);
        }
        else
        {
            Proc_Goto(proc, L_SHOP_WHO, 0);
        }

        return;
    }

    index = proc->unk_3c - 6;
    func_020518d0()->unk_44 = index;

    unit = func_020518d0()->unk_38;

    if (unit != NULL)
    {
        item = &unit->items[index];
    }
    else if (data_0219758c[index] == -1)
    {
        item = NULL;
    }
    else
    {
        item = &gConvoy[data_0219758c[index]];
    }

    data = item != NULL ? item->GetData() : NULL;

    if (data->attributes & (IA_UNSELLABLE | IA_FIRE_EMBLEM))
    {
        Proc_Goto(proc, L_SHOP_SELL_VALUABLE, 0);
    }
    else
    {
        Proc_Goto(proc, L_SHOP_SELL_PRICE, 0);
    }

    return;
}

EC void func_02052640(shop::Shop * proc)
{
    if (proc->unk_3c == 1)
    {
        Proc_Goto(proc, L_SHOP_SELL_YES, 0);
    }
    else
    {
        Proc_Goto(proc, L_SHOP_SELL_NO, 0);
    }

    return;
}

EC s32 func_020529b4(s16 * entry)
{
    return *entry | (gConvoy[*entry].GetData()->unk_38 << 16);
}

EC void func_020529e4(s16 * list, s32 count, s32 (*getKey)(s16 *))
{
    func_020529fc(list, 0, count - 1, getKey);
    return;
}

EC void func_020529fc(s16 * list, s32 left, s32 right, s32 (*getKey)(s16 *))
{
    s32 i;
    s32 j;
    s32 pivot;

    pivot = getKey(&list[(left + right) >> 1]);
    i = left;
    j = right;

    while (TRUE)
    {
        while (getKey(&list[i]) < pivot)
        {
            i++;
        }

        while (getKey(&list[j]) > pivot)
        {
            j--;
        }

        if (i >= j)
        {
            break;
        }

        func_02052ad4(&list[i], &list[j]);
        i++;
        j--;
    }

    if (left < i - 1)
    {
        func_020529fc(list, left, i - 1, getKey);
    }

    if (j + 1 < right)
    {
        func_020529fc(list, j + 1, right, getKey);
    }

    return;
}

EC void func_02052ad4(s16 * a, s16 * b)
{
    s16 temp;

    temp = *a;
    *a = *b;
    *b = temp;

    return;
}

EC void func_02052ae8(shop::Shop * proc)
{
    BOOL hasItem;

    hasItem = TRUE;

    if (proc->unk_38 == NULL)
    {
        if (CountConvoyItems() == 0)
        {
            hasItem = FALSE;
        }
    }
    else
    {
        if (!((proc->unk_38->items[0].id != 0 ? TRUE : FALSE) & 0xFF))
        {
            hasItem = FALSE;
        }
    }

    if (hasItem)
    {
        func_02053bfc(proc);
        return;
    }

    func_02053c38(proc);

    if (func_020514a4())
    {
        Proc_Goto(proc, L_SHOP_HOW, 0);
    }
    else
    {
        Proc_Goto(proc, L_SHOP_WHO, 0);
    }

    return;
}

EC void func_02052b70(shop::Shop * proc)
{
    if (func_020514a4())
    {
        Proc_Goto(proc, L_SHOP_HOW, 0);
    }
    else
    {
        Proc_Goto(proc, L_SHOP_WHO, 0);
    }

    return;
}

EC void func_02052bac(shop::Shop * proc)
{
    static shop::ShopYes sShopYes;
    static shop::ShopNo sShopNo;
    static MenuItem * sShopYesNoItems[] = {
        &sShopYes,
        &sShopNo,
        NULL,
    };

    StartChildMenu(new shop::ShopYesNoMenu(), sShopYesNoItems, proc, 1, 0);

    return;
}

// clang-format off
struct ProcCmd data_020d6a88[] =
{
    PROC_NAME,
    PROC_06(0, func_02051514),
    PROC_02,
    PROC_END,
};
// clang-format on

EC void func_02052c58(shop::Shop * proc)
{
    static shop::RefineItem sRefineItem;
    shop::SellMenu * menu;
    s32 count;

    menu = new shop::SellMenu();
    count = UNIT_ITEM_COUNT;

    if (func_020518d0()->unk_38 == NULL)
    {
        count = CONVOY_ITEM_COUNT;
    }

    func_02031594(menu, &sRefineItem, count, 1, 5, NULL, 1);
    return;
}

EC void func_02052d38(shop::Shop * proc)
{
    s32 i;
    Item * item;
    ItemData * data;
    shop::Shop * shopProc;
    Unit * unit;

    if (proc->unk_3c == 0)
    {
        Proc_Goto(proc, L_SHOP_WHO, 0);
        return;
    }

    i = proc->unk_3c - 6;
    func_020518d0()->unk_44 = i;

    unit = func_020518d0()->unk_38;

    if (unit != NULL)
    {
        item = &unit->items[i];
    }
    else if (data_0219758c[i] == -1)
    {
        item = NULL;
    }
    else
    {
        item = &gConvoy[data_0219758c[i]];
    }

    data = item != NULL ? item->GetData() : NULL;

    if (!data->IsRefinableItem())
    {
        Proc_Goto(proc, L_SHOP_REFINE_DISABLE, 0);
        return;
    }

    func_02053c38(proc);
    func_020518d0()->unk_5b = i;

    unit = func_020518d0()->unk_38;

    if (unit != NULL)
    {
        item = &unit->items[i];
    }
    else if (data_0219758c[i] == -1)
    {
        item = NULL;
    }
    else
    {
        item = &gConvoy[data_0219758c[i]];
    }

    data = item != NULL ? item->GetData() : NULL;
    shopProc = func_020518d0();

    for (i = 0; i < REFINE_PARAM_COUNT; i++)
    {
        shopProc->unk_5c[i] = data->GetRefineBaseParam(i);
    }

    Proc_Goto(proc, L_SHOP_REFINE_PARAMETER, 0);
    return;
}

EC void func_02052ef4(shop::Shop * proc)
{
    func_02053bfc(proc);
    Proc_Goto(proc, L_SHOP_21, 0);
    return;
}

EC void func_02052f14(shop::Shop * proc)
{
    static shop::RefinePower sRefinePower;
    static shop::RefineHit sRefineHit;
    static shop::RefineCritical sRefineCritical;
    static shop::RefineWeight sRefineWeight;
    static shop::RefineDecide sDecide;
    static MenuItem * sRefineParamMenuItems[] = {
        &sRefinePower, &sRefineHit, &sRefineCritical, &sRefineWeight, &sDecide, NULL,
    };

    StartChildMenu(new shop::ShopRefineParamMenu(), sRefineParamMenuItems, proc, 0, 0);
    return;
}

EC void func_02053054(shop::Shop * proc)
{
    if (proc->unk_3c == 0)
    {
        ResetMoneyWindow();
        Proc_Goto(proc, L_SHOP_REFINE_MATERIAL, 0);
        return;
    }

    if (data_02196f20->unk_190 < GetRefinePrice())
    {
        Proc_Goto(proc, L_SHOP_REFINE_NO_MONEY, 0);
    }
    else
    {
        func_02039f40(0, GetRefinePrice());
        Proc_Goto(proc, L_SHOP_REFINE_PRICE, 0);
    }

    return;
}

EC void func_020534cc(shop::Shop * proc)
{
    static shop::RefineYes sRefineYes;
    static shop::RefineNo sRefineNo;
    static MenuItem * sShopRefineYesNoItems[] = {
        &sRefineYes, &sRefineNo, NULL,
    };

    StartChildMenu(new shop::ShopRefineYesNoMenu(), sShopRefineYesNoItems, proc, 1, 0);
    return;
}

EC void func_02053a58(shop::Shop * proc)
{
    shop::ShopRefineParamMenu * menu;
    s32 i;

    menu = static_cast<shop::ShopRefineParamMenu *>(func_0202ff8c(NULL));
    UnlockMenu(menu);

    for (i = 0; i < REFINE_PARAM_COUNT; i++)
    {
        menu->unk_50[i]->func_020354a0();
        menu->unk_60[i]->func_020354a0();
    }

    Proc_Goto(proc, L_SHOP_24, 0);
    return;
}

EC void func_02053aac(shop::Shop * unused)
{
    ItemData * data;
    s32 id;
    Item * item;
    Unit * unit;
    s32 index;

    index = func_020518d0()->unk_5b;
    unit = func_020518d0()->unk_38;

    if (unit != NULL)
    {
        item = &unit->items[index];
    }
    else if (data_0219758c[index] == -1)
    {
        item = NULL;
    }
    else
    {
        item = &gConvoy[data_0219758c[index]];
    }

    data = item != NULL ? item->GetData() : NULL;

    id = func_02041294(
        GetItemDBIndex(data), func_02068ae4(), GetRefineNewParam(REFINE_PARAM_MIGHT) - GetRefineStat(data->might),
        GetRefineNewParam(REFINE_PARAM_HIT) - GetRefineStat(data->hit),
        GetRefineNewParam(REFINE_PARAM_CRITICAL) - GetRefineStat(data->critical),
        GetRefineNewParam(REFINE_PARAM_WEIGHT) - GetRefineStat(data->weight), 0, 1);

    index = func_020518d0()->unk_5b;
    unit = func_020518d0()->unk_38;

    if (unit != NULL)
    {
        item = &unit->items[index];
    }
    else if (data_0219758c[index] == -1)
    {
        item = NULL;
    }
    else
    {
        item = &gConvoy[data_0219758c[index]];
    }

    item->id = id;
    data_02196f0c->state |= GAME_STATE_UNK_12;
    return;
}

EC void func_02053bfc(shop::Shop * unused)
{
    s32 value;

    value = func_02034008(0);
    func_02033fe8();
    func_020316a8(value, -1, -1, 0, 1);
    return;
}

EC void func_02053c38(shop::Shop * unused)
{
    s32 value;

    value = func_02034008(0);
    func_02033fe8();
    func_02033f88(value);
    return;
}

EC void func_02053c58(shop::Shop * unused)
{
    s32 songId;

    switch (func_020518d0()->unk_40)
    {
        default:
        case SHOP_KIND_ARMORY:
            songId = BGM_SYS_BUKIYA1;
            break;

        case SHOP_KIND_VENDOR:
            songId = BGM_SYS_DOUGUYA1;
            break;

        case SHOP_KIND_SECRET_SHOP:
            songId = BGM_SYS_SECRET1;
            break;
    }

    if (!func_020514a4() && !func_020514dc())
    {
        gSoundManager->unk_a4->vfunc_3c(0x10, songId, 0);
    }
    else if (data_02196f24->enableBgm)
    {
        StartSoundWaitTo_02017518(gSoundManager->unk_a8, gSoundManager->unk_a4, 0x10, songId, 0x10);
    }

    return;
}

EC void func_02053d20(shop::Shop * unused)
{
    if (!func_020514a4() && !func_020514dc())
    {
        gSoundManager->unk_a4->vfunc_3c(0x10, 0x49, 0);
    }
    else if (data_02196f24->enableBgm != 0)
    {
        MapBattle_021a43e8();
    }

    return;
}

EC void func_02053d88(shop::Shop * proc)
{
    if (func_0202ffb4(NULL) == NULL && !func_02034030(0))
    {
        Proc_Break(proc, 1);
    }

    return;
}

EC void func_02053dc0(shop::Shop * proc)
{
    func_020518e4(proc, "WELCOME", 0);

    if (!func_020514a4())
    {
        StartBlockingFadeInFromBlack((struct Proc *)proc, 16, 0);
    }

    return;
}

EC void func_02053df8(shop::Shop * proc)
{
    func_020518e4(proc, "HOW", 0);
    return;
}

EC void func_02053e10(shop::Shop * proc)
{
    func_02051964(proc);
    return;
}

EC void func_02053e1c(shop::Shop * proc)
{
    func_02051a60(proc);
    return;
}

EC void func_02053e28(shop::Shop * proc)
{
    char * label;

    switch (proc->unk_48)
    {
        case 3:
            label = "WHO_BUY";
            break;

        case 4:
            label = "WHO_SELL";
            break;

        case 5:
            label = "WHO_ART";
            break;

        default:
            label = NULL;
            break;
    }

    func_020518e4(proc, label, 0);
    return;
}

EC void func_02053e80(shop::Shop * proc)
{
    func_02051c1c(proc);
    return;
}

EC void func_02053e8c(shop::Shop * proc)
{
    func_02051cd8(proc);
    return;
}

EC void func_02053e98(shop::Shop * proc)
{
    func_020518e4(proc, "BUY", 0);
    return;
}

EC void func_02053eb0(shop::Shop * unused)
{
    func_02051e0c();
    return;
}

EC void func_02053ebc(shop::Shop * proc)
{
    func_02051ec4(proc);
    return;
}

EC void func_02053ec8(shop::Shop * proc)
{
    func_020518e4(proc, "BUYPRICE", 0);
    return;
}

EC void func_02053ee0(shop::Shop * proc)
{
    func_02052bac(proc);
    return;
}

EC void func_02053eec(shop::Shop * proc)
{
    func_02051fc0(proc);
    return;
}

EC void func_02053ef8(shop::Shop * proc)
{
    func_020518e4(proc, "BUYNOMONEY", 0);
    return;
}

EC void func_02053f10(shop::Shop * proc)
{
    func_02051fec(proc);
    return;
}

EC void func_02053f1c(shop::Shop * proc)
{
    if (!IsBuyListSoldOut())
    {
        func_020518e4(proc, "BUYYES", 0);
    }
    else
    {
        func_020518e4(proc, "BUYYESLAST", 0);
    }

    return;
}

EC void func_02053fe8(shop::Shop * proc)
{
    func_020518e4(proc, "BUYNO", 0);
    return;
}

EC void func_02054000(shop::Shop * proc)
{
    func_020518e4(proc, "FULL", 0);
    return;
}

EC void func_02054018(shop::Shop * proc)
{
    gTalkFlags &= ~TALK_FLAG_ADVANCE;
    func_020518e4(proc, "GOCONVOY", 0);
    return;
}

EC void func_02054044(shop::Shop * proc)
{
    func_020523b0(proc);
    return;
}

EC void func_02054050(shop::Shop * proc)
{
    func_020518e4(proc, "BUYNOGOODS", 0);
    return;
}

EC void func_02054068(shop::Shop * proc)
{
    func_020518e4(proc, "SELL", 0);
    return;
}

EC void func_02054080(shop::Shop * proc)
{
    func_02052478(proc);
    return;
}

EC void func_0205408c(shop::Shop * proc)
{
    func_02052558(proc);
    return;
}

EC void func_02054098(shop::Shop * proc)
{
    func_020518e4(proc, "SELLPRICE", 0);
    return;
}

EC void func_020540b0(shop::Shop * proc)
{
    func_02052bac(proc);
    return;
}

EC void func_020540bc(shop::Shop * proc)
{
    func_02052640(proc);
    return;
}

EC void func_020540c8(shop::Shop * proc)
{
    func_020518e4(proc, "SELLVALUABLE", 0);
    return;
}

EC void func_020540e0(shop::Shop * proc)
{
    Unit * unit;
    BOOL isLast;

    func_0205266c(proc);

    unit = func_020518d0()->unk_38;
    isLast = FALSE;

    if (unit != NULL)
    {
        if (!((unit->items[0].id != 0 ? TRUE : FALSE) & 0xFF))
        {
            isLast = TRUE;
        }
    }
    else
    {
        if (CountConvoyItems() == 0)
        {
            isLast = TRUE;
        }
    }

    if (!isLast)
    {
        func_020518e4(proc, "SELLYES", 0);
    }
    else
    {
        func_020518e4(proc, "SELLYESLAST", 0);
    }

    return;
}

EC void func_02054158(shop::Shop * proc)
{
    func_020518e4(proc, "SELLNO", 0);
    return;
}

EC void func_02054170(shop::Shop * proc)
{
    func_02052ae8(proc);
    return;
}

EC void func_0205417c(shop::Shop * proc)
{
    func_020518e4(proc, "SELLNOGOODS", 0);
    return;
}

EC void func_02054194(shop::Shop * proc)
{
    func_02052b70(proc);
    return;
}

EC void func_020541a0(shop::Shop * proc)
{
    func_020518e4(proc, "ART_MATERIAL", 0);
    return;
}

EC void func_020541b8(shop::Shop * proc)
{
    func_02052c58(proc);
    return;
}

EC void func_020541c4(shop::Shop * proc)
{
    func_02052d38(proc);
    return;
}

EC void func_020541d0(shop::Shop * proc)
{
    func_02052ef4(proc);
    return;
}

EC void func_020541dc(shop::Shop * proc)
{
    func_020518e4(proc, "ART_PARAMETER", 0);
    return;
}

EC void func_020541f4(shop::Shop * proc)
{
    func_02052f14(proc);
    return;
}

EC void func_02054200(shop::Shop * proc)
{
    func_02053054(proc);
    return;
}

EC void func_0205420c(shop::Shop * proc)
{
    func_020518e4(proc, "ART_PRICE", 0);
    return;
}

EC void func_02054224(shop::Shop * proc)
{
    func_020534cc(proc);
    return;
}

EC void func_02054230(shop::Shop * proc)
{
    func_020535a4(proc);
    return;
}

EC void func_0205423c(shop::Shop * proc)
{
    func_02053a58(proc);
    return;
}

EC void func_02054248(shop::Shop * proc)
{
    func_020518e4(proc, "ART_NAMING", 0);
    return;
}

EC void func_02054260(shop::Shop * proc)
{
    func_020518e4(proc, "ART_COMPLETE", 0);
    return;
}

EC void func_02054278(shop::Shop * proc)
{
    func_02053aac(proc);
    return;
}

EC void func_02054284(shop::Shop * proc)
{
    func_020518e4(proc, "ARTDISABLE", 0);
    return;
}

EC void func_0205429c(shop::Shop * proc)
{
    func_020518e4(proc, "ARTNOGOODS", 0);
    return;
}

EC void func_020542b4(shop::Shop * proc)
{
    func_020518e4(proc, "ART_NOMORE", 0);
    return;
}

EC void func_020542cc(shop::Shop * proc)
{
    Item * item;
    ItemData * data;
    Button * button;
    Unit * unit;
    s32 index;

    index = func_020518d0()->unk_5b;
    unit = func_020518d0()->unk_38;

    if (unit != NULL)
    {
        item = &unit->items[index];
    }
    else if (data_0219758c[index] == -1)
    {
        item = NULL;
    }
    else
    {
        item = &gConvoy[data_0219758c[index]];
    }

    data = item != NULL ? item->GetData() : NULL;
    button = func_020518d0()->unk_4c;

    func_02069d74(proc, func_0203802c(data), button);
    return;
}

EC void func_0205435c(shop::Shop * unused)
{
    LoadShopObjGraphics();
    return;
}

EC void func_02054448(shop::Shop * proc)
{
    func_020518e4(proc, "BYE", (func_020514a4() ? FALSE : TRUE) & 0xFF);
    return;
}

EC void func_02054478(shop::Shop * proc)
{
    if (func_020514a4())
    {
        func_0204b3d4(proc);
    }

    return;
}

EC void func_02054498(shop::Shop * proc)
{
    if (func_020514a4())
    {
        func_0204b40c(proc);
    }

    return;
}

EC void func_020544b8(shop::Shop * unused)
{
    LoadRefineMoneyWindow();
    DrawRefinePrice();
    return;
}

EC void func_02054870(Unit * unit, ProcPtr parent)
{
    new (Proc_StartBlocking(ProcScr_Shop, parent)) shop::Shop(unit, SHOP_KIND_ARMORY);
}

EC s32 func_020550f8(UnkStruct_02197564 * entry)
{
    return entry->unk_00 != NULL ? entry->unk_00->unk_38 : 0xFFFF;
}

EC void func_02055110(UnkStruct_02197564 * list, s32 count, s32 (*getKey)(UnkStruct_02197564 *))
{
    func_02055128(list, 0, count - 1, getKey);
    return;
}

EC void func_02055128(UnkStruct_02197564 * list, s32 left, s32 right, s32 (*getKey)(UnkStruct_02197564 *))
{
    s32 i;
    s32 j;
    s32 pivot;

    pivot = getKey(&list[(left + right) >> 1]);
    i = left;
    j = right;

    while (TRUE)
    {
        while (getKey(&list[i]) < pivot)
        {
            i++;
        }

        while (getKey(&list[j]) > pivot)
        {
            j--;
        }

        if (i >= j)
        {
            break;
        }

        func_02055200(&list[i], &list[j]);
        i++;
        j--;
    }

    if (left < i - 1)
    {
        func_02055128(list, left, i - 1, getKey);
    }

    if (j + 1 < right)
    {
        func_02055128(list, j + 1, right, getKey);
    }

    return;
}

EC void func_02055200(UnkStruct_02197564 * a, UnkStruct_02197564 * b)
{
    UnkStruct_02197564 temp;

    temp = *a;
    *a = *b;
    *b = temp;
    return;
}

EC void func_0205633c(void)
{
    s32 i;
    UnkStruct_02197564 * entry;

    if (data_02197564 == NULL)
    {
        data_02197564 = static_cast<UnkStruct_02197564 *>(gHeap.Alloc(SHOP_ITEM_COUNT * sizeof(UnkStruct_02197564)));
    }

    for (i = 0; i < SHOP_ITEM_COUNT; i++)
    {
        entry = &data_02197564[i];
        entry->unk_00 = NULL;
        entry->unk_04 = 0;
    }

    data_02197560 = FALSE;
    return;
}

EC void func_020563a8(ItemData * item, s32 value)
{
    s32 i;
    UnkStruct_02197564 * entries = data_02197564;

    for (i = 0; i < SHOP_ITEM_COUNT; i++)
    {
        if (entries[i].IsEmpty())
        {
            break;
        }
    }

    if (i != SHOP_ITEM_COUNT)
    {
        entries[i].unk_00 = item;
        entries[i].unk_04 = value;
    }

    return;
}

EC BOOL func_020563fc(void)
{
    return data_02197560 & 0xFF;
}
