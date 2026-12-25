# **<p align="center">Актуальный форк оригинального truckersmp-cli с поддержкой современных версий Proton и удобным графическим интерфейсом (YAD).</p>**

[![Latest Release](https://img.shields.io/github/v/release/spiderman82/truckersmp-cli?label=Latest%20Release)](https://github.com/spiderman82/truckersmp-cli/releases/latest)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](https://opensource.org/licenses/MIT)
[![Stars](https://img.shields.io/github/stars/spiderman82/truckersmp-cli)](https://github.com/spiderman82/truckersmp-cli/stargazers)

## 🚀 Особенности форка

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Поддержка Proton 9.0, 10.0, 11.0 (AppID 2738800, 3658110, 4628710)

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Исправлена ошибка app_update 0 — больше не нужно использовать --skip-update-proton
  
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Обновлён proton.json — добавлены соответствия для GE-Proton 8–10

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Графический интерфейс (YAD) — удобный лаунчер с сохранением настроек
    
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Автоматический бэкап libraryfolders.vdf — защита от повреждения файла Steam
    
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Прокрутка логов в реальном времени — удобное окно с выводом игры


## 📦 Установка

### &nbsp;&nbsp;Через Git (рекомендуется)

        git clone https://github.com/spiderman82/truckersmp-cli.git

### &nbsp;&nbsp;Готовый архив
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Скачай архив со страницы релизов и распакуй в любую папку.

## &nbsp;&nbsp;🎮 Использование
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Графический интерфейс (YAD)

        ./truckersmp-yad.sh
        
## &nbsp;&nbsp; Возможности GUI:

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Выбор действия: запуск игры / обновление

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Сохранение логина и настроек

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Окно логов с автопрокруткой

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Автоматическая замена дефиса на подчёркивание в логине (для совместимости с SteamCMD)

## &nbsp;&nbsp; 🔧 Поддерживаемые версии Proton

|Версия|AppID|
|:--- |:---|
| Proton 8.0 | 2348590 |
| Proton 9.0 | 2738800 |
| Proton 10.0 | 3658110 |
| Proton 11.0 | 4628710 |

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Так же, как и оригинальный скрипт, поддерживаются кастомные сборки Proton

## ⚠️ Известные особенности
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;При первом запуске может потребоваться удалить pfx.lock в папке префикса. Для обновления через GUI требуется *konsole* или *xterm*. *SteamCMD* может запросить пароль при первом обновлении — введи его в открывшемся окне терминала

## 🖥️ Нативный графический интерфейс (Qt6 GUI)
В папке `qt-gui/` доступны исходники полноценного нативного лаунчера на **C++ / Qt6 Widgets** (в дополнение к классическому скрипту на YAD).

### Возможности Qt6-версии:
✅ Встроенный ввод пароля Steam и кодов Steam Guard прямо в окне логов (не требует `konsole` или `xterm`)  
✅ Автоматическое сканирование всех установленных версий Proton и чтение их метаданных  
✅ Единый файл конфигурации (`~/.config/truckersmp-launcher/settings.conf`), совместимый с YAD-версией  
✅ Очистка ANSI-артефактов терминала в логах в реальном времени  
✅ Автоматический бэкап и восстановление `libraryfolders.vdf`  

### Сборка и запуск из исходников (Arch / CachyOS):

1. Установи зависимости для сборки:
```bash
sudo pacman -S --needed base-devel cmake ninja qt6-base
```

2. Собери и запусти приложение:
```bash
cd qt-gui
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
./build/truckersmp-qt
```
*(Также проект можно открыть и собрать напрямую в **Qt Creator** через файл `qt-gui/CMakeLists.txt`.)*

---

## 📄 Лицензия

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Оригинальный проект: [truckersmp-cli/truckersmp-cli](https://github.com/truckersmp-cli/truckersmp-cli)

# 

#### For English


# **<p align="center">A current fork of the original truckersmp-cli with support for modern Proton versions and a user-friendly graphical interface (YAD).**</p>

## 🚀 Fork Features

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Support for Proton 9.0, 10.0, 11.0 (AppIDs 2738800, 3658110, 4628710)

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Fixed the app\_update 0 error — no longer need to use --skip-update-proton

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Updated proton.json — added mappings for GE-Proton 8–10

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Graphical interface (YAD) — a user-friendly launcher with saved settings

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Automatic libraryfolders.vdf backup — protection against Steam file corruption

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Real-time log scrolling — a convenient window with game output

## 📦 Installation

### &nbsp;&nbsp;&nbsp;Via Git (recommended)

        git clone https://github.com/spiderman82/truckersmp-cli.git

### &nbsp;&nbsp;&nbsp;Ready archive

&nbsp;&nbsp;&nbsp;Download the archive from the releases page and unzip it to any folder.

## 🎮 Usage

### &nbsp;&nbsp;&nbsp;Graphical interface (YAD) 

        ./truckersmp-yad.sh

## GUI features:

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Action selection: launch game / update

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Login and settings saving

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Login window with auto-scrolling

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;✅ Automatically replace hyphens with underscores in the login (for SteamCMD compatibility)

## 🔧 Supported Proton versions

| Version | AppID |
| - | - |
| Proton 8.0 | 2348590 |
| Proton 9.0 | 2738800 |
| Proton 10.0 | 3658110 |
| Proton 10.0 | 4628710 |

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Like the original script, custom Proton builds are supported.

## ⚠️ Known Issues

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;On first launch, you may need to delete pfx.lock in the prefix folder. Updating via the GUI requires *console* or *xterm*. *SteamCMD* may ask for a password during the first update—enter it in the terminal window that opens.

## 🖥️ Native Graphical Interface (Qt6 GUI)

The `qt-gui/` directory contains the source code for a native **C++ / Qt6 Widgets** launcher (as a modern alternative to the YAD script).

### Qt6 GUI Features:
✅ Built-in input field for Steam password and Steam Guard codes directly in the log window (no external `konsole` or `xterm` required)  
✅ Automatic detection of all installed Proton versions and metadata parsing  
✅ Shared configuration file (`~/.config/truckersmp-launcher/settings.conf`) compatible with the YAD launcher  
✅ Real-time log viewer with ANSI escape-code filtering  
✅ Automatic backup and restore of `libraryfolders.vdf`  

### Build & Run from Source (Arch / CachyOS):

1. Install build dependencies:
```bash
sudo pacman -S --needed base-devel cmake ninja qt6-base
```

2. Build and launch:
```bash
cd qt-gui
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
./build/truckersmp-qt
```
*(You can also open and build `qt-gui/CMakeLists.txt` directly in **Qt Creator**.)*

## 📄 License

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Original project: [truckersmp-cli/truckersmp-cli](https://github.com/truckersmp-cli/truckersmp-cli)

