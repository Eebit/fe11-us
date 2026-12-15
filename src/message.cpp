#include "global.h"

#include "unknown_funcs.h"

#include "hashtable.hpp"

#define TEXT_VAR_COUNT 2
#define TEXT_BUFFER_SIZE 512

EC void * func_02037890(void *);

char data_02197258[TEXT_VAR_COUNT][0x40];
char data_021972d8[TEXT_BUFFER_SIZE];

EC void func_02039d4c(char * src, char * dst)
{
    char * end;
    char * var;
    s32 idx;

    end = dst + TEXT_BUFFER_SIZE - 1;

    for (;;)
    {
        if (*src == 0 || dst >= end)
        {
            break;
        }

        if (*src == 0x14)
        {
            idx = src[1] - '0';

            if (idx < 0 || idx >= TEXT_VAR_COUNT)
            {
                idx = 0;
            }

            var = data_02197258[idx];
            StrLCpy(dst, var, sizeof(data_02197258[0]));
            src += 2;
            dst += func_020b6de0(var);
        }
        else if (!func_0206e768(src))
        {
            *dst++ = *src++;
        }
        else
        {
            dst[0] = *src++;
            dst[1] = *src++;
            dst += 2;
        }
    }

    *dst = 0;

    return;
}

EC char * GetText(char * key)
{
    char * text;

    text = static_cast<char *>(HashTable::Get1(key));

    if (text == NULL)
    {
        return key;
    }

    if (*text != 0x14)
    {
        return text;
    }

    func_02039d4c(text + 1, data_021972d8);

    return data_021972d8;
}

EC char * func_02039e4c(char * name)
{
    char * lang;

    lang = "en_";
    func_020b6c98(data_021972d8, lang);
    func_020b6e08(data_021972d8, name);
    return data_021972d8;
}

EC BOOL func_02039e7c(char * name)
{
    func_02012180("/m");
    if (func_02012138(func_02039e4c(name)))
    {
        return TRUE;
    }

    return FALSE;
}

EC void func_02039eac(char * name)
{
    char * path;

    if (HashTable::Get1(name) != NULL)
    {
        return;
    }

    func_02012180("/m");
    path = func_02039e4c(name);

    if (!func_02012138(path))
    {
        return;
    }

    HashTable::Put(name, func_02037890(func_02012164(path)));

    return;
}

EC void func_02039f00(char * name, s32 unused)
{
    void * data;

    data = HashTable::Get1(name);

    if (data == NULL)
    {
        return;
    }

    func_020379c0(data);
    HashTable::Remove(name);

    return;
}

EC u8 func_02039f24(char * name)
{
    return HashTable::Get1(name) != NULL ? TRUE : FALSE;
}

EC void func_02039f40(s32 idx, s32 number)
{
    char buf[0x10];

    if (idx < 0 || idx >= TEXT_VAR_COUNT)
    {
        idx = 0;
    }

    func_020a2c38(buf, sizeof(buf), "%d", number);
    func_02039f88(idx, buf);

    return;
}

EC void func_02039f88(s32 idx, char * str)
{
    if (idx < 0 || idx >= TEXT_VAR_COUNT)
    {
        idx = 0;
    }

    StrLCpy(data_02197258[idx], str, sizeof(data_02197258[idx]));

    return;
}

EC char * func_02039fb8(s32 idx)
{
    if (idx < 0 || idx >= TEXT_VAR_COUNT)
    {
        idx = 0;
    }

    return data_02197258[idx];
}
