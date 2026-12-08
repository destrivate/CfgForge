![CfgForge](assets/CfgForge.png)

<p align="center">CfgForge — библиотека в одном заголовочном файле для чтения и записи конфигураций «ключ=значение». Работает из C и C++.</p>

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

Скопируйте `include/cfgforge.h` в проект и подключите заголовок:

```c
#include "cfgforge.h"
```

Для C++ подключение такое же.

Передайте в `cfg_load` новый объект, обнулённый при объявлении:

```c
Cfg cfg;
```

![Пример использования](assets/QuickStartBanner.png)

Файл `settings.cf`:

```ini
# Имя приложения
name = CfgForge
retries = 3
; Адрес сервера
host = localhost
```

Пример на C:

```c
#include "cfgforge.h"
#include <stdio.h>

int main() {
    Cfg* cfg = cfg_init("test.txt");
    if (cfg == NULL) {
        return 0;
    }

    cfg_set(cfg, "test", "123");

    cfg_save(cfg);

    cfg_free(cfg);
}
```

![API](assets/APIReferenceBanner.png)

| Сигнатура | Назначение | Результат |
|---|---|---|
| `int cfg_init(const char* path)` | Загружает пары из файла. | Возвращает Cfg* ,при ошибке NULL |
| `int cfg_save(Cfg* cfg)` | Записывает пары в файл, путь к которому задан при загрузке. | `1` при успехе, `0` при ошибке. Объект остаётся у вызывающего кода. |
| `void cfg_set(Cfg* cfg, const char* key, const char* value)` | Добавляет ключ или заменяет значение первого совпадения. | Нет. Ошибки выделения памяти не возвращаются. |
| `char* cfg_get(Cfg* cfg, const char* key)` | Ищет ключ. | Указатель на внутреннее значение либо `NULL`. Не освобождайте указатель самостоятельно. |
| `bool cfg_get_bool(Cfg* cfg, const char* key)` | Получает bool значение. (Значения пиши маленьким регистром в файле) | true/false |
| `int cfg_get_int(Cfg* cfg, const char* key)` | Получает int значение. (Хавает с буквами ,но: 123abc-123, abc123-0) | Возвращает int ,при ошибках -1. |
| `float cfg_get_float(Cfg* cfg, const char* key)` | Получает float значение. (Хавает с буквами ,но: 1.5abc-1.0, abc1.5-0) | Возвращает float ,при ошибках 0.0f. |
| `double cfg_get_double(Cfg* cfg, const char* key)` | Получает double значение. (Хавает с буквами ,но: 1.5abc-1.0, abc1.5-0) | Возвращает double ,при ошибках 0.0. |
| `void cfg_del(Cfg* cfg, const char* key)` | Удаляет совпавшую пару. | Нет. |
| `bool cfg_has(Cfg* cfg, const char* key)` | Проверяет существование ключа. | `1` существует, `0` не существует. |
| `void cfg_rename(Cfg* cfg, const char* old_key, const char* new_key)` | Переименовывает ключ. | Нет. |
| `void cfg_clear(Cfg* cfg)`| Очищает конфиг от всех значений. | Нет. |
| `void cfg_free(Cfg* cfg)` | Освобождает записи и путь файла. | Нет. |

`CfgEntry` содержит поля `key` и `value`. `Cfg` хранит массив записей, их количество и путь файла. Перед повторным использованием объекта после `cfg_free` вызовите `cfg_load` заново.

![Лицензия](assets/LicenseBanner.png)

Проект распространяется на условиях лицензии [MIT](LICENSE).

![CfgForge](assets/CfgForgeEnd.png)
