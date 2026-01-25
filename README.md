# Magic Cheats Oxide - Android NDK Cheat Menu

**Game Modification Menu for Unity/Il2Cpp Android Games**

[![Platform](https://img.shields.io/badge/Platform-Android-green.svg)](https://www.android.com/)
[![Architecture](https://img.shields.io/badge/Architecture-ARMv7-blue.svg)](https://developer.android.com/ndk)
[![SDK](https://img.shields.io/badge/SDK-29-orange.svg)](https://developer.android.com/about/versions/10)
[![Language](https://img.shields.io/badge/Language-Java%2FC%2B%2B-red.svg)](https://github.com/)

## 📋 Описание

Magic Cheats Oxide - это полнофункциональное чит-меню для модификации Unity-игр на Android, использующих Il2Cpp runtime. Проект сочетает в себе Java-слой для пользовательского интерфейса и мощный нативный C++ слой для модификации игровой логики в реальном времени.

### Технологический стек

**Java Layer:**
- Android SDK 29 (Android 10)
- Custom UI framework "Weave.menu"
- JNI Bridge для взаимодействия с нативным кодом

**Native Layer:**
- C++17
- NDK (Android Native Development Kit)
- ByNameModding (Il2Cpp helpers)
- Cydia Substrate / Dobby (Hooking frameworks)
- KittyMemory (Memory manipulation)

## ✨ Основные возможности

### 🎨 ESP (Extra Sensory Perception)
- Box ESP - рамки вокруг игроков
- Line ESP - линии до игроков  
- Distance ESP - отображение дистанции
- Name ESP - отображение имён
- Weapon ESP - отображение оружия
- Health ESP - отображение здоровья
- Chams - цветовое выделение через стены

### 🏃 Модификации персонажа
- Speed Hack - изменение скорости передвижения
- Jump Hack - изменение высоты прыжка
- Gravity Modifications - настройка гравитации
- Teleport - телепортация к позициям
- Position Nudging - ручное смещение позиции
- Scale Modifications - изменение размера модели

### 🎯 Боевые модификации
- Aimbot / Auto-aim - автоматическое наведение
- Magic Bullet - пули попадают без учёта физики
- Aim-Kill - убийство одним выстрелом
- Infinite Ammo - бесконечные патроны
- Unbreakable Tools - нерушимые инструменты
- Adjustable Hit Ratios - настраиваемая точность

### 🛡️ Защита
- Anti-Death - защита от смерти
- Anti-Kick - защита от кика с сервера

### 🔧 Дополнительные утилиты
- Player List Management - управление списком игроков
- Water/Air Movement Tweaks - модификации движения
- Network Modifications - сетевые модификации
- Crash/Flood Tools - инструменты для тестирования

## 📁 Структура проекта

```
Magic Cheats Oxide/
├── app/
│   ├── src/main/
│   │   ├── java/Weave/          # Java UI layer
│   │   │   ├── ActivityMain.java
│   │   │   ├── Main.java        # JNI Bridge
│   │   │   ├── Utils.java
│   │   │   └── menu/            # UI Components
│   │   ├── jni/                 # Native C++ code
│   │   │   ├── main.cpp         # Entry point (1439 lines)
│   │   │   ├── ByNameModding/   # Il2Cpp helpers
│   │   │   ├── Canvas/          # ESP & rendering
│   │   │   ├── KittyMemory/     # Memory manipulation
│   │   │   ├── Substrate/       # Hooking framework
│   │   │   ├── Includes/        # Headers & libraries
│   │   │   └── Android.mk       # NDK build config
│   │   ├── jniLibs/
│   │   │   └── armeabi-v7a/
│   │   │       └── libmagic.so  # Prebuilt library (578 KB)
│   │   ├── assets/              # Fonts & icons
│   │   └── res/                 # Android resources
│   ├── build.gradle
│   └── proguard-rules.pro
├── build.gradle
└── settings.gradle
```

## 🔧 Сборка проекта

### Требования
- Android Studio 4.0+
- Android SDK 29
- Android NDK r21+
- JDK 8+
- Gradle 7.0+

### Инструкции по сборке

1. **Клонирование репозитория**
```bash
git clone <repository-url>
cd "Magic Cheats Oxide"
```

2. **Открытие в Android Studio**
- File → Open → выберите папку проекта
- Дождитесь синхронизации Gradle

3. **Настройка NDK**
- File → Project Structure → SDK Location
- Укажите путь к Android NDK

4. **Сборка APK**
```bash
# Debug build
./gradlew assembleDebug

# Release build (требуется настройка подписи)
./gradlew assembleRelease
```

Результат: `app/build/outputs/apk/`

## 📦 Конфигурация

### Build Configuration
```gradle
applicationId: com.magicdlc
minSdkVersion: 19  (Android 4.4+)
targetSdkVersion: 29 (Android 10)
compileSdkVersion: 29
abiFilters: armeabi-v7a (ARM 32-bit only)
```

### NDK Configuration
```makefile
Module: libmagic.so
C++ Standard: C++17
Optimization: -O3 -fvisibility=hidden
Libraries: log, android, GLESv2, EGL, z
```

## 🚀 Использование

1. Установите APK на Android устройство
2. Запустите приложение
3. Предоставьте необходимые разрешения (storage)
4. Откройте целевую игру
5. Используйте плавающее меню для активации читов

**Важно:** Приложение требует права root для некоторых функций.

## ⚙️ Технические детали

### Архитектура

**Java Layer** отвечает за:
- Отрисовку UI (floating menu)
- Обработку пользовательского ввода
- ESP rendering на Canvas
- Управление разрешениями
- JNI callbacks в нативный код

**Native Layer** отвечает за:
- Поиск и хуки игровых функций
- Модификацию памяти процесса
- Вызов Il2Cpp методов
- ESP calculations
- Background мониторинг игрового состояния

### Компоненты

| Компонент | Размер | Описание |
|-----------|--------|----------|
| Java Code | ~3,400 строк | UI framework и JNI bridge |
| C++ Code | ~15,000 строк | Game hooks и логика |
| libmagic.so | 578 KB | Предкомпилированная библиотека |
| Assets | 388 KB | Шрифты и иконки |

## 📊 Статистика кода

- **Всего файлов:** 526
- **Java классов:** 24
- **C++ файлов:** 48 (12 .cpp, 36 .h)
- **Строк кода (Java):** ~3,400
- **Строк кода (C++):** ~15,200
- **Размер репозитория:** ~1.8 MB (после оптимизации)

## ⚠️ Предупреждение

**ВАЖНО:** Данный проект создан исключительно в образовательных целях. 

- ⚠️ Использование читов в онлайн-играх может привести к бану аккаунта
- ⚠️ Модификация игр может нарушать их условия использования
- ⚠️ Некоторые функции могут быть незаконными в вашей юрисдикции
- ⚠️ Автор не несёт ответственности за неправомерное использование

**Используйте на свой страх и риск!**

## 📄 Лицензия

Этот проект распространяется "как есть" без каких-либо гарантий.

## 📞 Контакты

Telegram: [t.me/MagicCheats](https://t.me/MagicCheats)

## 🔗 Полезные ссылки

- [Android NDK Documentation](https://developer.android.com/ndk)
- [Il2Cpp Documentation](https://docs.unity3d.com/Manual/IL2CPP.html)
- [Cydia Substrate](http://www.cydiasubstrate.com/)
- [KittyMemory](https://github.com/MJx0/KittyMemory)

---

**Создано с ❤️ для Android modding сообщества**
