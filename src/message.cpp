#include "global.h"

#include "unknown_funcs.h"

#include "hashtable.hpp"

#define TEXT_VAR_COUNT 2
#define TEXT_BUFFER_SIZE 512

EC void * func_02037890(void *);

char gTextVars[TEXT_VAR_COUNT][64];
char gTextBuffer[TEXT_BUFFER_SIZE];

EC void ExpandTextVars(char * src, char * dst)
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

            var = gTextVars[idx];
            StrLCpy(dst, var, sizeof(gTextVars[0]));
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

    ExpandTextVars(text + 1, gTextBuffer);

    return gTextBuffer;
}

EC char * GetMessageFileName(char * name)
{
    char * lang;

    lang = "en_";
    func_020b6c98(gTextBuffer, lang);
    func_020b6e08(gTextBuffer, name);
    return gTextBuffer;
}

EC BOOL MessageFileExists(char * name)
{
    func_02012180("/m");
    if (func_02012138(GetMessageFileName(name)))
    {
        return TRUE;
    }

    return FALSE;
}

EC void LoadMessageFile(char * name)
{
    char * path;

    if (HashTable::Get1(name) != NULL)
    {
        return;
    }

    func_02012180("/m");
    path = GetMessageFileName(name);

    if (!func_02012138(path))
    {
        return;
    }

    HashTable::Put(name, func_02037890(func_02012164(path)));

    return;
}

EC void UnloadMessageFile(char * name, s32 unused)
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

EC u8 IsMessageFileLoaded(char * name)
{
    return HashTable::Get1(name) != NULL ? TRUE : FALSE;
}

EC void SetTextVarNumber(s32 idx, s32 number)
{
    char buf[16];

    if (idx < 0 || idx >= TEXT_VAR_COUNT)
    {
        idx = 0;
    }

    func_020a2c38(buf, sizeof(buf), "%d", number);
    SetTextVar(idx, buf);

    return;
}

EC void SetTextVar(s32 idx, char * str)
{
    if (idx < 0 || idx >= TEXT_VAR_COUNT)
    {
        idx = 0;
    }

    StrLCpy(gTextVars[idx], str, sizeof(gTextVars[idx]));

    return;
}

EC char * GetTextVar(s32 idx)
{
    if (idx < 0 || idx >= TEXT_VAR_COUNT)
    {
        idx = 0;
    }

    return gTextVars[idx];
}
