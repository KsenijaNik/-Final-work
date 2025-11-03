# Search Engine (C++)

Небольшой консольный поисковый движок. Приложение читает конфигурацию и запросы из JSON, индексирует текстовые файлы, выполняет поиск и формирует `answers.json` с релевантными документами.

## Возможности
- Чтение и валидация `config.json` (название, версия, лимит ответов, список файлов)
- Индексация документов (подсчёт частоты слов, регистронезависимо)
- Поиск по запросам с несколькими словами (пересечение документов)
- Подсчёт относительной релевантности `rank = abs / max_abs`
- Запись результатов в `answers.json`
- Модульные тесты на GTest

## Требования
- CMake 3.14+
- Компилятор C++17 (MSVC/MinGW/Clang)
- Доступ в интернет при первой сборке (скачивается заголовок nlohmann/json и архив googletest)

## Структура
```
search_engine/
  include/            # Заголовочные файлы
  src/                # Исходники
  tests/              # Тесты GTest
  resources/          # Тестовые текстовые файлы
  CMakeLists.txt
  config.json
  requests.json
  answers.json        # Результат работы приложения (перезаписывается)
  README.md
```

## Формат JSON-файлов
- config.json
```
{
  "config": {
    "name": "SkillboxSearchEngine",
    "version": "0.1",
    "max_responses": 5
  },
  "files": [
    "resources/file001.txt",
    "resources/file002.txt",
    "resources/file003.txt"
  ]
}
```
- requests.json
```
{
  "requests": [
    "milk water",
    "big ben clock"
  ]
}
```
- answers.json (пример)
```
{
  "answers": {
    "request001": {
      "result": "true",
      "relevance": [
        { "docid": 2, "rank": 1.0 },
        { "docid": 0, "rank": 0.7 }
      ]
    },
    "request002": { "result": "false" }
  }
}
```

## Сборка и запуск (Windows)
### Вариант 1: MSVC (Visual Studio)
```
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Debug
# Запуск приложения из корня проекта (чтобы пути в config.json совпали)
cd ..
./build/Debug/search_engine.exe
```

### Вариант 2: MinGW (если установлен)
```
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
cd ..
./build/search_engine.exe
```

## Тесты
```
# MSVC
ctest --test-dir build -C Debug -V
# или запустить ./build/Debug/tests.exe
```

## Лицензирование библиотек
- [nlohmann/json](https://github.com/nlohmann/json) — заголовочная библиотека (MIT)
- [GoogleTest](https://github.com/google/googletest) — для модульных тестов (BSD-3)
