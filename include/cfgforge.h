/*
 * @file cfgforge.h
 * @brief Lightweight configuration file library.
 *
 * CfgForge is a small, dependency-free,
 * header-only configuration library for C.
 *
 * @author destrivate
 * @version 1.0.0
 * @license MIT
 *
 * @copyright Copyright (c) 2026 destrivate
*/

#pragma once

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdbool.h>

/*
 * ==========================================================
 * Version
 * ============================================================
*/

#define CFGFORGE_VERSION "2.1.0"

typedef struct {
    char* key;
    char* value;
} CfgEntry;

typedef struct {
    CfgEntry* entries;
    size_t count;
    char* file_path;
} Cfg;

static int cfg_save(Cfg* cfg);

static char* cfg_strdup(const char* s) {
    /*
    size_t length = strlen(s) + 1;
    char* copy = (char*)malloc(length);
    if (copy) memcpy(copy, s, length);
    return copy;
    */
    return strdup(s);
}

static char* cfg_trim(char* s) {
    while (*s == ' ' || *s == '\t') s++;
    char* end = s + strlen(s);
    while (end > s && (end[-1] == ' ' || end[-1] == '\t' ||
                       end[-1] == '\r' || end[-1] == '\n'))
        *--end = '\0';
    return s;
}

static Cfg* cfg_init(const char* path) {
    if (!path) {
        return NULL;
    }

    Cfg* cfg = (Cfg*)malloc(sizeof(Cfg));
    if (!cfg) {
        return NULL;
    }

    cfg->entries = NULL;
    cfg->count = 0;
    cfg->file_path = cfg_strdup(path);

    FILE* f = fopen(path, "r");

    if (!cfg->file_path) {
        if (f) fclose(f);
        free(cfg);
        return NULL;
    }

    if (!f) {
        if (errno == ENOENT) {
            if (!cfg_save(cfg)) {
                free(cfg->file_path);
                free(cfg);
                return NULL;
            }
            return cfg;
        }
        free(cfg->file_path);
        free(cfg);
        return NULL;
    }

    char line[4096];

    while (fgets(line, sizeof(line), f)) {
        char* s = cfg_trim(line);

        if (!*s || *s == '#' || *s == ';') continue;

        char* eq = strchr(s, '=');
        if (!eq) continue;

        *eq = '\0';

        char* key = cfg_trim(s);
        char* value = cfg_trim(eq + 1);

        if (!*key) continue;

        CfgEntry* tmp = (CfgEntry*)realloc(
            cfg->entries,
            (cfg->count + 1) * sizeof(CfgEntry)
        );

        if (!tmp) goto error;

        cfg->entries = tmp;

        CfgEntry* e = &cfg->entries[cfg->count];

        e->key = (char*)malloc(strlen(key) + 1);
        e->value = (char*)malloc(strlen(value) + 1);

        if (!e->key || !e->value) {
            free(e->key);
            free(e->value);
            goto error;
        }

        strcpy(e->key, key);
        strcpy(e->value, value);

        cfg->count++;
    }

    fclose(f);
    return cfg;

error:
    fclose(f);
    for (size_t i = 0; i < cfg->count; i++) {
        free(cfg->entries[i].key);
        free(cfg->entries[i].value);
    }
    free(cfg->entries);
    free(cfg->file_path);
    free(cfg);
    return NULL;
}

static int cfg_save(Cfg* cfg) {
    if (!cfg || !cfg->file_path) return 0;

    FILE* f = fopen(cfg->file_path, "w");
    if (!f) return 0;

    for (size_t i = 0; i < cfg->count; i++) {
        if (fprintf(f, "%s=%s\n",
            cfg->entries[i].key,
            cfg->entries[i].value) < 0) {
            fclose(f);
            return 0;
        }
    }

    return fclose(f) == 0;
}

static void cfg_set(Cfg* cfg, const char* key, const char* value) {
    if (!cfg || !key || !value) return;

    for (size_t i = 0; i < cfg->count; i++) {
        if (strcmp(cfg->entries[i].key, key) == 0) {
            char* new_value = cfg_strdup(value);
            if (!new_value) return;

            free(cfg->entries[i].value);
            cfg->entries[i].value = new_value;
            return;
        }
    }

    char* new_key = cfg_strdup(key);
    char* new_value = cfg_strdup(value);
    if (!new_key || !new_value) {
        free(new_key);
        free(new_value);
        return;
    }

    CfgEntry* tmp = (CfgEntry*)realloc(
        cfg->entries,
        (cfg->count + 1) * sizeof(CfgEntry)
    );
    if (!tmp) {
        free(new_key);
        free(new_value);
        return;
    }

    cfg->entries = tmp;
    cfg->entries[cfg->count].key = new_key;
    cfg->entries[cfg->count].value = new_value;

    cfg->count++;
}

static int cfg_has(Cfg* cfg, const char* key) {
    if (!cfg || !key) {
        return 0;
    }

    for (size_t i = 0; i < cfg->count; i++) {
        if (strcmp(cfg->entries[i].key, key) == 0) {
            return 1;
        }
    }

    return 0;
}

static void cfg_rename(Cfg* cfg, const char* old_key, const char* new_key) {
    if (!cfg || !old_key || !new_key) {
        return;
    }

    for (size_t i = 0; i < cfg->count; i++) {
        if (strcmp(cfg->entries[i].key, old_key) == 0) {
            if (!cfg_has(cfg, new_key)){
                cfg->entries[i].key = cfg_strdup(new_key);
                return;
            }
        }
    }
}

static bool cfg_get_bool(Cfg* cfg, const char* key) {
    if (!cfg || !key) {
        return -1;
    }

    for (size_t i = 0; i < cfg->count; i++) {
        if (strcmp(cfg->entries[i].key, key) == 0) {
            const char* val = cfg->entries[i].value;

            if (!val) return 0;
            if (strcmp(val, "true") == 0) return 1;
            if (strcmp(val, "false") == 0) return 0;

            return 0;
        }
    }

    return 0;
}

static int cfg_get_int(Cfg* cfg, const char* key) {
    if (!cfg || !key) {
        return -1;
    }

    for (size_t i = 0; i < cfg->count; i++) {
        if (strcmp(cfg->entries[i].key, key) == 0) {
            return atoi(cfg->entries[i].value);
        }
    }

    return -1;
}

static float cfg_get_float(Cfg* cfg, const char* key) {
    if (!cfg || !key) return 0.0f;

    for (size_t i = 0; i < cfg->count; i++) {
        if (strcmp(cfg->entries[i].key, key) == 0) {
            return strtof(cfg->entries[i].value, NULL);
        }
    }

    return 0.0f;
}

static double cfg_get_double(Cfg* cfg, const char* key) {
    if (!cfg || !key) return 0.0;

    for (size_t i = 0; i < cfg->count; i++) {
        if (strcmp(cfg->entries[i].key, key) == 0) {
            return strtod(cfg->entries[i].value, NULL);
        }
    }

    return 0.0;
}

static char* cfg_get(Cfg* cfg, const char* key) {
    if (!cfg || !key) return NULL;

    for (size_t i = 0; i < cfg->count; i++) {
        if (strcmp(cfg->entries[i].key, key) == 0) {
            return cfg->entries[i].value;
        }
    }

    return NULL;
}

static void cfg_del(Cfg* cfg, const char* key) {
    if (!cfg || !key) {
        return;
    }

    for (size_t i = 0; i < cfg->count; i++) {
        if (strcmp(cfg->entries[i].key, key) == 0) {
            free(cfg->entries[i].key);
            free(cfg->entries[i].value);

            if (i < cfg->count - 1) {
                memmove(&cfg->entries[i], &cfg->entries[i + 1], (cfg->count - 1 - i) * sizeof(CfgEntry));
            }
            cfg->count -= 1;
            return;
        }
    }
}


static void cfg_clear(Cfg* cfg) {
    if (!cfg) return;

    for (size_t i = 0; i < cfg->count; i++) {
        free(cfg->entries[i].key);
        free(cfg->entries[i].value);
    }
    free(cfg->entries);
    cfg->entries = NULL;
    cfg->count = 0;
}

static void cfg_free(Cfg* cfg) {
    if (!cfg) return;

    for (size_t i = 0; i < cfg->count; i++) {
        free(cfg->entries[i].key);
        free(cfg->entries[i].value);

    }

    free(cfg->entries);
    free(cfg->file_path);
    cfg->entries = NULL;
    cfg->count = 0;
    cfg->file_path = NULL;
}
