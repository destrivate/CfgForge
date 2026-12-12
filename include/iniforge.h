/**
 * @file iniforge.h
 * @brief A header-only C library for reading, editing, and saving INI configuration files.
 *
 * A lightweight library for working with INI configuration files,
 *
 * @author destrivate
 * @version 3.2.0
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
 * ==========================================================
*/

#define CFGFORGE_VERSION "3.2.0"

typedef struct {
    char* key;
    char* value;
} CfgEntry;

typedef struct {
    char* section;
    CfgEntry* entries;
    size_t count;
} CfgSection;

typedef struct {
    CfgSection* sections;
    size_t count;
    char* file_path;
} Cfg;

/* Initialization and file operations */
static Cfg* cfg_init(const char* path);
static int cfg_save(Cfg* cfg);

/* Memory and string utilities */
static char* cfg_strdup(const char* str);
static char* cfg_trim(char* str);

/* Section operations */
static CfgSection* cfg_find_section(Cfg* cfg, const char* name);
static CfgSection* cfg_create_section(Cfg* cfg, const char* name);
static void cfg_del_section(Cfg* cfg, const char* name);

/* Configuration operations */
static void cfg_set(Cfg* cfg, const char* section, const char* key, const char* value);
static char* cfg_get(Cfg* cfg, const char* section, const char* key);
static bool cfg_get_bool(Cfg* cfg, const char* section, const char* key);
static int cfg_get_int(Cfg* cfg, const char* section, const char* key);
static float cfg_get_float(Cfg* cfg, const char* section, const char* key);
static double cfg_get_double(Cfg* cfg, const char* section, const char* key);
static CfgSection* cfg_get_section(Cfg* cfg, const char* section);
static void cfg_del(Cfg* cfg, const char* section, const char* key);
static int cfg_has(Cfg* cfg, const char* section, const char* key);
static void cfg_rename(Cfg* cfg, const char* section, const char* old_key, const char* new_key);

/* Cleanup */
static void cfg_clear(Cfg* cfg);
static void cfg_free(Cfg* cfg);

static char* cfg_strdup(const char* s) {
    if (!s) return NULL;

    size_t length = strlen(s) + 1;
    char* copy = (char*)malloc(length);

    if (copy) memcpy(copy, s, length);

    return copy;
}

static char* cfg_trim(char* s) {
    while (*s == ' ' || *s == '\t') s++;

    char* end = s + strlen(s);

    while (end > s && (
        end[-1] == ' ' ||
        end[-1] == '\t' ||
        end[-1] == '\r' ||
        end[-1] == '\n'
    )) {
        *--end = '\0';
    }

    return s;
}

static CfgSection* cfg_find_section(
    Cfg* cfg,
    const char* name
) {
    if (!cfg || !name) return NULL;

    for (size_t i = 0; i < cfg->count; i++) {
        if (strcmp(cfg->sections[i].section, name) == 0) {
            return &cfg->sections[i];
        }
    }

    return NULL;
}

static CfgSection* cfg_create_section(
    Cfg* cfg,
    const char* name
) {
    if (!cfg || !name || !*name) return NULL;

    CfgSection* existing = cfg_find_section(cfg, name);
    if (existing) return existing;

    CfgSection* tmp = (CfgSection*)realloc(
        cfg->sections,
        (cfg->count + 1) * sizeof(CfgSection)
    );

    if (!tmp) return NULL;

    cfg->sections = tmp;

    CfgSection* sec = &cfg->sections[cfg->count];

    sec->section = cfg_strdup(name);

    if (!sec->section) return NULL;

    sec->entries = NULL;
    sec->count = 0;

    cfg->count++;

    return sec;
}

static void cfg_del_section(
    Cfg* cfg,
    const char* name
) {
    if (!cfg || !name || !*name) return;

    CfgSection* existing = cfg_find_section(cfg, name);
    if (!existing) return;

    size_t idx = (size_t)(existing - cfg->sections);

    for (size_t i = 0; i < existing->count; i++) {
        free(existing->entries[i].key);
        free(existing->entries[i].value);
    }

    free(existing->entries);
    free(existing->section);

    for (size_t i = idx; i < cfg->count - 1; i++) {
        cfg->sections[i] = cfg->sections[i + 1];
    }

    cfg->count--;
}

static Cfg* cfg_init(const char* path) {
    if (!path) return NULL;

    Cfg* cfg = (Cfg*)malloc(sizeof(Cfg));
    if (!cfg) return NULL;

    cfg->sections = NULL;
    cfg->count = 0;
    cfg->file_path = cfg_strdup(path);

    if (!cfg->file_path) {
        free(cfg);
        return NULL;
    }

    FILE* f = fopen(path, "r");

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

    CfgSection* current = NULL;

    char line[4096];

    while (fgets(line, sizeof(line), f)) {
        char* s = cfg_trim(line);

        if (!*s || *s == '#' || *s == ';') continue;

        if (*s == '[') {
            char* end = strchr(s, ']');

            if (!end) continue;

            *end = '\0';

            char* name = cfg_trim(s + 1);

            if (!*name) {
                current = NULL;
                continue;
            }

            current = cfg_create_section(cfg, name);

            if (!current) goto error;

            continue;
        }

        char* eq = strchr(s, '=');

        if (!eq || !current) continue;

        *eq = '\0';

        char* key = cfg_trim(s);
        char* value = cfg_trim(eq + 1);

        if (!*key) continue;

        char* new_key = cfg_strdup(key);
        char* new_value = cfg_strdup(value);

        if (!new_key || !new_value) {
            free(new_key);
            free(new_value);
            goto error;
        }

        CfgEntry* tmp = (CfgEntry*)realloc(
            current->entries,
            (current->count + 1) * sizeof(CfgEntry)
        );

        if (!tmp) {
            free(new_key);
            free(new_value);
            goto error;
        }

        current->entries = tmp;

        current->entries[current->count].key = new_key;
        current->entries[current->count].value = new_value;

        current->count++;
    }

    fclose(f);

    return cfg;

error:
    fclose(f);

    for (size_t i = 0; i < cfg->count; i++) {
        for (size_t j = 0; j < cfg->sections[i].count; j++) {
            free(cfg->sections[i].entries[j].key);
            free(cfg->sections[i].entries[j].value);
        }

        free(cfg->sections[i].entries);
        free(cfg->sections[i].section);
    }

    free(cfg->sections);
    free(cfg->file_path);
    free(cfg);

    return NULL;
}

static int cfg_save(Cfg* cfg) {
    if (!cfg || !cfg->file_path) return 0;

    FILE* f = fopen(cfg->file_path, "w");

    if (!f) return 0;

    for (size_t i = 0; i < cfg->count; i++) {
        CfgSection* sec = &cfg->sections[i];

        if (fprintf(f, i == 0 ? "[%s]\n" : "\n[%s]\n", sec->section) < 0) {
            fclose(f);
            return 0;
        }

        for (size_t j = 0; j < sec->count; j++) {
            CfgEntry* entry = &sec->entries[j];

            if (fprintf(
                f,
                "%s=%s\n",
                entry->key,
                entry->value
            ) < 0) {
                fclose(f);
                return 0;
            }
        }
    }

    return fclose(f) == 0;
}

static void cfg_set(
    Cfg* cfg,
    const char* section,
    const char* key,
    const char* value
) {
    if (!cfg || !section || !key || !value) return;

    CfgSection* sec = cfg_create_section(cfg, section);

    if (!sec) return;

    for (size_t i = 0; i < sec->count; i++) {
        if (strcmp(sec->entries[i].key, key) == 0) {
            char* new_value = cfg_strdup(value);

            if (!new_value) return;

            free(sec->entries[i].value);
            sec->entries[i].value = new_value;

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
        sec->entries,
        (sec->count + 1) * sizeof(CfgEntry)
    );

    if (!tmp) {
        free(new_key);
        free(new_value);
        return;
    }

    sec->entries = tmp;

    sec->entries[sec->count].key = new_key;
    sec->entries[sec->count].value = new_value;

    sec->count++;
}

static int cfg_has(
    Cfg* cfg,
    const char* section,
    const char* key
) {
    if (!cfg || !section || !key) return 0;

    CfgSection* sec = cfg_find_section(cfg, section);

    if (!sec) return 0;

    for (size_t i = 0; i < sec->count; i++) {
        if (strcmp(sec->entries[i].key, key) == 0) {
            return 1;
        }
    }

    return 0;
}

static void cfg_rename(
    Cfg* cfg,
    const char* section,
    const char* old_key,
    const char* new_key
) {
    if (!cfg || !section || !old_key || !new_key) return;

    CfgSection* sec = cfg_find_section(cfg, section);

    if (!sec) return;

    if (cfg_has(cfg, section, new_key)) return;

    for (size_t i = 0; i < sec->count; i++) {
        if (strcmp(sec->entries[i].key, old_key) == 0) {
            char* renamed = cfg_strdup(new_key);

            if (!renamed) return;

            free(sec->entries[i].key);
            sec->entries[i].key = renamed;

            return;
        }
    }
}

static bool cfg_get_bool(
    Cfg* cfg,
    const char* section,
    const char* key
) {
    if (!cfg || !section || !key) return false;

    CfgSection* sec = cfg_find_section(cfg, section);

    if (!sec) return false;

    for (size_t i = 0; i < sec->count; i++) {
        if (strcmp(sec->entries[i].key, key) == 0) {
            const char* value = sec->entries[i].value;

            if (strcmp(value, "true") == 0) return true;
            if (strcmp(value, "false") == 0) return false;

            return false;
        }
    }

    return false;
}

static int cfg_get_int(
    Cfg* cfg,
    const char* section,
    const char* key
) {
    if (!cfg || !section || !key) return -1;

    CfgSection* sec = cfg_find_section(cfg, section);

    if (!sec) return -1;

    for (size_t i = 0; i < sec->count; i++) {
        if (strcmp(sec->entries[i].key, key) == 0) {
            return atoi(sec->entries[i].value);
        }
    }

    return -1;
}

static float cfg_get_float(
    Cfg* cfg,
    const char* section,
    const char* key
) {
    if (!cfg || !section || !key) return 0.0f;

    CfgSection* sec = cfg_find_section(cfg, section);

    if (!sec) return 0.0f;

    for (size_t i = 0; i < sec->count; i++) {
        if (strcmp(sec->entries[i].key, key) == 0) {
            return strtof(sec->entries[i].value, NULL);
        }
    }

    return 0.0f;
}

static double cfg_get_double(
    Cfg* cfg,
    const char* section,
    const char* key
) {
    if (!cfg || !section || !key) return 0.0;

    CfgSection* sec = cfg_find_section(cfg, section);

    if (!sec) return 0.0;

    for (size_t i = 0; i < sec->count; i++) {
        if (strcmp(sec->entries[i].key, key) == 0) {
            return strtod(sec->entries[i].value, NULL);
        }
    }

    return 0.0;
}

static char* cfg_get(
    Cfg* cfg,
    const char* section,
    const char* key
) {
    if (!cfg || !section || !key) return NULL;

    CfgSection* sec = cfg_find_section(cfg, section);

    if (!sec) return NULL;

    for (size_t i = 0; i < sec->count; i++) {
        if (strcmp(sec->entries[i].key, key) == 0) {
            return sec->entries[i].value;
        }
    }

    return NULL;
}

static CfgSection* cfg_get_section(Cfg* cfg,
    const char* section
) {
    if (!cfg || !section) return NULL;

    CfgSection* sec = cfg_find_section(cfg, section);

    if (!sec) return NULL;

    return sec;
}

static void cfg_del(
    Cfg* cfg,
    const char* section,
    const char* key
) {
    if (!cfg || !section || !key) return;

    CfgSection* sec = cfg_find_section(cfg, section);

    if (!sec) return;

    for (size_t i = 0; i < sec->count; i++) {
        if (strcmp(sec->entries[i].key, key) == 0) {
            free(sec->entries[i].key);
            free(sec->entries[i].value);

            if (i < sec->count - 1) {
                memmove(
                    &sec->entries[i],
                    &sec->entries[i + 1],
                    (sec->count - i - 1) * sizeof(CfgEntry)
                );
            }

            sec->count--;

            return;
        }
    }
}

static void cfg_clear(Cfg* cfg) {
    if (!cfg) return;

    for (size_t i = 0; i < cfg->count; i++) {
        CfgSection* sec = &cfg->sections[i];

        for (size_t j = 0; j < sec->count; j++) {
            free(sec->entries[j].key);
            free(sec->entries[j].value);
        }

        free(sec->entries);

        sec->entries = NULL;
        sec->count = 0;
    }
}

static void cfg_free(Cfg* cfg) {
    if (!cfg) return;

    for (size_t i = 0; i < cfg->count; i++) {
        for (size_t j = 0; j < cfg->sections[i].count; j++) {
            free(cfg->sections[i].entries[j].key);
            free(cfg->sections[i].entries[j].value);
        }

        free(cfg->sections[i].entries);
        free(cfg->sections[i].section);
    }

    free(cfg->sections);
    free(cfg->file_path);
    free(cfg);
}

#if defined(__GNUC__) || defined(__clang__)

static Cfg* _iniforge_active_cfg = NULL;

__attribute__((destructor))
static void _iniforge_auto_cleanup(void) {
    if (_iniforge_active_cfg) {
        Cfg* tmp = _iniforge_active_cfg;
        _iniforge_active_cfg = NULL;
        cfg_free(tmp);
    }
}

#endif
