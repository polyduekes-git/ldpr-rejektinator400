#define _GNU_SOURCE

#include <link.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static const char *base_name(const char *path)
{
    const char *slash;

    if (path == NULL) {
        return "";
    }

    slash = strrchr(path, '/');
    return slash == NULL ? path : slash + 1;
}

static int span_equals_string(const char *span, size_t span_len, const char *string)
{
    return string != NULL &&
           strlen(string) == span_len &&
           strncmp(span, string, span_len) == 0;
}

static int token_matches_name(const char *token, const char *end, const char *name)
{
    const char *token_base;
    const char *name_base;
    const char *cursor;
    size_t token_len;
    size_t token_base_len;

    if (name == NULL || token == end) {
        return 0;
    }

    token_base = token;
    for (cursor = token; cursor < end; cursor++) {
        if (*cursor == '/') {
            token_base = cursor + 1;
        }
    }

    token_len = (size_t)(end - token);
    token_base_len = (size_t)(end - token_base);
    if (span_equals_string(token, token_len, name)) {
        return 1;
    }

    name_base = base_name(name);
    return token_base_len != 0 &&
           span_equals_string(token_base, token_base_len, name_base);
}

static int ld_preload_names_object(const char *name)
{
    const char *preload = getenv("LD_PRELOAD");
    const char *token;

    if (preload == NULL || *preload == '\0') {
        return 0;
    }

    token = preload;
    while (*token != '\0') {
        const char *end;
        while (*token == ':' || *token == ' ') {
            token++;
        }
        if (*token == '\0') {
            break;
        }

        end = token;
        while (*end != '\0' && *end != ':' && *end != ' ') {
            end++;
        }

        if (token_matches_name(token, end, name)) {
            return 1;
        }

        token = end;
    }

    return 0;
}

unsigned int la_version(unsigned int version)
{
    if (version < LAV_CURRENT) {
        return 0;
    }

    return LAV_CURRENT;
}

char *la_objsearch(const char *name, uintptr_t *cookie, unsigned int flag)
{
    (void)cookie;
    (void)flag;

    if (ld_preload_names_object(name)) {
        return NULL;
    }

    return (char *)name;
}

void la_activity(uintptr_t *cookie, unsigned int flag)
{
    (void)cookie;
    (void)flag;
}

unsigned int la_objopen(struct link_map *map, Lmid_t lmid, uintptr_t *cookie)
{
    (void)map;
    (void)lmid;
    (void)cookie;

    return 0;
}

void la_preinit(uintptr_t *cookie)
{
    (void)cookie;
}

uintptr_t la_symbind64(Elf64_Sym *sym, unsigned int ndx, uintptr_t *refcook,
                       uintptr_t *defcook, unsigned int *flags,
                       const char *symname)
{
    (void)ndx;
    (void)refcook;
    (void)defcook;
    (void)flags;
    (void)symname;

    return sym->st_value;
}

unsigned int la_objclose(uintptr_t *cookie)
{
    (void)cookie;

    return 0;
}

#ifdef __x86_64__
Elf64_Addr la_x86_64_gnu_pltenter(Elf64_Sym *sym, unsigned int ndx,
                                  uintptr_t *refcook, uintptr_t *defcook,
                                  La_x86_64_regs *regs, unsigned int *flags,
                                  const char *symname,
                                  long int *framesizep)
{
    (void)ndx;
    (void)refcook;
    (void)defcook;
    (void)regs;
    (void)flags;
    (void)symname;
    (void)framesizep;

    return sym->st_value;
}

unsigned int la_x86_64_gnu_pltexit(Elf64_Sym *sym, unsigned int ndx,
                                   uintptr_t *refcook, uintptr_t *defcook,
                                   const La_x86_64_regs *inregs,
                                   La_x86_64_retval *outregs,
                                   const char *symname)
{
    (void)sym;
    (void)ndx;
    (void)refcook;
    (void)defcook;
    (void)inregs;
    (void)outregs;
    (void)symname;

    return 0;
}
#endif
