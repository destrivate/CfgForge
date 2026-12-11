![INIForge](assets/INIForge.png)

<p align="center">INIForge — header-only библиотека на C и C++ для чтения, изменения и записи INI-файлов.</p>

<p align="center">
  <img src="https://img.shields.io/badge/C-38BDF8?style=flat&logo=c&logoColor=white" alt="C">
  <img src="https://img.shields.io/badge/C%2B%2B-38BDF8?style=flat&logo=cplusplus&logoColor=white" alt="C++">
  <img src="https://img.shields.io/badge/Header--Only-38BDF8?style=flat" alt="Header-only">
  <img src="https://img.shields.io/badge/License-MIT-38BDF8?style=flat" alt="MIT License">
</p>

![Возможности](assets/KeyFeaturesBanner.png)

- Формат: одна пара `ключ=значение` на строку..
- Строки после `#` или `;`, игнорируются.
- Внешних зависимостей нет.

![Подключение](assets/InstallationBanner.png)

Скопируйте `include/iniforge.h` в проект и подключите заголовок:

```c
#include "iniforge.h"
```

Для C++ подключение такое же.

```c
Cfg* cfg = cfg_init("test.ini");
```

![Пример использования](assets/QuickStartBanner.png)

Файл `test.ini`:

```ini
#Я коментарий
[SECTION]
name = INIForge
retries = 3
host = localhost
```

Пример на C:

```c
#include "include/iniforge.h"

int main() {
    Cfg* cfg = cfg_init("test.ini");
    if (cfg == NULL) {
        return 0;
    }

    /*
     * Для версий 3.2.0 и выше (только для компиляторов GCC и Clang):
     * Можно присвоить _iniforge_active_cfg = cfg; — память очистится автоматически
     * при штатном завершении программы (через return из main() или вызов exit()).
     */

    
    cfg_get(cfg,"SECTION","test");

    cfg_save(cfg);

    cfg_free(cfg);
}
```

![API](assets/APIReferenceBanner.png)

| Сигнатура | Назначение | Результат |
|---|---|---|
| `Cfg* cfg_init(const char* path)` | Загружает секции и пары из INI-файла. | Возвращает `Cfg*`, при ошибке `NULL`. |
| `int cfg_save(Cfg* cfg)` | Записывает секции и пары в файл, путь к которому задан при загрузке. | `1` при успехе, `0` при ошибке. Объект остаётся у вызывающего кода. |
| `void cfg_set(Cfg* cfg, const char* section, const char* key, const char* value)` | Добавляет ключ в указанную секцию или заменяет значение первого совпадения. | Нет. Ошибки выделения памяти не возвращаются. |
| `char* cfg_get(Cfg* cfg, const char* section, const char* key)` | Ищет ключ в указанной секции. | Указатель на внутреннее значение либо `NULL`. Не освобождайте указатель самостоятельно. |
| `bool cfg_get_bool(Cfg* cfg, const char* section, const char* key)` | Получает bool-значение из указанной секции. Значения в файле пишутся маленькими буквами. | `true` / `false`. |
| `int cfg_get_int(Cfg* cfg, const char* section, const char* key)` | Получает int-значение из указанной секции. `123abc` → `123`, `abc123` → `0`. | Возвращает `int`, при ошибках `-1`. |
| `float cfg_get_float(Cfg* cfg, const char* section, const char* key)` | Получает float-значение из указанной секции. `1.5abc` → `1.5`, `abc1.5` → `0`. | Возвращает `float`, при ошибках `0.0f`. |
| `double cfg_get_double(Cfg* cfg, const char* section, const char* key)` | Получает double-значение из указанной секции. `1.5abc` → `1.5`, `abc1.5` → `0`. | Возвращает `double`, при ошибках `0.0`. |
| `void cfg_del(Cfg* cfg, const char* section, const char* key)` | Удаляет ключ из указанной секции. | Нет. |
| `bool cfg_has(Cfg* cfg, const char* section, const char* key)` | Проверяет существование ключа в указанной секции. | `1` — существует, `0` — не существует. |
| `void cfg_rename(Cfg* cfg, const char* section, const char* old_key, const char* new_key)` | Переименовывает ключ в указанной секции. | Нет. |
| `CfgSection* cfg_find_section(Cfg* cfg, const char* name)` | Ищет секцию по имени. | Указатель на секцию либо `NULL`. |
| `CfgSection* cfg_create_section(Cfg* cfg, const char* name)` | Создаёт секцию. Если она уже существует, возвращает существующую. | Указатель на секцию либо `NULL` при ошибке. |
| `void cfg_del_section(Cfg* cfg, const char* name)` | Удаляет секцию | Нет. |
| `void cfg_clear(Cfg* cfg)` | Очищает все значения во всех секциях. | Нет. |
| `void cfg_free(Cfg* cfg)` | Освобождает записи, секции и путь файла. | Нет. |

![Лицензия](assets/LicenseBanner.png)

Проект распространяется на условиях лицензии [MIT](LICENSE).

![INIForge](assets/INIForgeEnd.png)
