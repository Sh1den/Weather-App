# What's the Weather (Qt 6 Weather App)

Десктопное приложение на **C++17** и **Qt 6** (`Qt6::Widgets`, `Qt6::Network`) для просмотра текущей погоды в городах России через API OpenWeatherMap.

## Возможности

- Автоматическая загрузка списка регионов и городов России.
- Выбор региона и города из выпадающих списков или ввод вручную с валидацией.
- Получение и отображение текущей погоды: температура (°C), влажность (%), давление (гПа), скорость ветра (м/с) и иконка погодных условий.
- Обработка сетевых ошибок и возврат к выбору города.

## Требования

- CMake 3.16+
- Компилятор с поддержкой C++17
- Qt 6 (`Widgets`, `Network`)
- API-ключ [OpenWeatherMap](https://openweathermap.org/api)

## Настройка API-ключа

Перед запуском задайте переменную окружения `OPENWEATHER_API_KEY` (в настройках запуска Qt Creator или в терминале):

```powershell
$env:OPENWEATHER_API_KEY="ваш_api_ключ"
```

## Сборка

### Через Qt Creator
1. Откройте `CMakeLists.txt` в Qt Creator.
2. В разделе **Projects → Run → Environment** добавьте `OPENWEATHER_API_KEY`.
3. Нажмите **Build & Run**.

### Через командную строку
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```
