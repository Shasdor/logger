# Logger
Проект для логирования сообщений в файл. 

Уровни логирования: 
- DEBUG;
- INFO;
- ERROR.

## Сборка
```bash
mkdir build && cd build
cmake ..
make
```
Приложение будет собрано в папке build/app, а тесты в build/tests.
## Запуск
```bash
# Приложение
./test_app <log_file> <default_log_level>

# Тесты
ctest -V
```
, где
<log_file> - путь к файлу лога
<default_log_level> - уровень логирования по умолчанию 

## Тесты 
Для тестов  используется GoogleTest.
Тесты покрывают: 
- логирование сообщений в файл, при разных уровнях логирования;
- работу с разными потоками.

## Структура проекта
- app/ - приложение для тестирования логирования;
- logger/ - библиотека для логирования;
- tests/ - тесты для библиотеки.


## Пример использования
```C++
#include "logger/Logger.h"
#include "logger/LogLevel.h"

int main() {
  Logger logger("log.txt", LogLevel::INFO);
  logger.log("Hello world!", LogLevel::INFO);
  logger.setLogLevel(LogLevel::ERROR);
  logger.log("Error message", LogLevel::ERROR);
}
```