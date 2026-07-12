#!/bin/bash
# Определяем язык интерфейса
if [[ "$LANG" == ru* ]]; then
    UI_LANG="ru"
else
    UI_LANG="en"
fi

# Тексты на русском и английском
if [[ "$UI_LANG" == "ru" ]]; then
    TITLE="TruckersMP Launcher"
    TEXT="Управление мультиплеером Euro Truck Simulator 2"
    FIELD_LOGIN="Steam Login:"
    FIELD_ACTION="Действие:CB"
    ACTION_START="Запустить игру"
    ACTION_UPDATE="Обновить игру"
    FIELD_SKIP="Skip Proton update:CHK"
    FIELD_RUNTIME="Disable Steam Runtime:CHK"
    FIELD_DISCORD="Without Discord IPC Bridge:CHK"
    FIELD_PROTON="Путь к Proton:"
    FIELD_USE_WINE="Использовать Wine вместо Proton:CHK"
    BTN_RUN="Выполнить"
    BTN_CANCEL="Закрыть"
    BTN_BROWSE="Обзор"
    ERROR_NO_LOGIN="Steam Login не указан!"
    ERROR_XTERM="Для обновления нужен xterm.\nУстановите: sudo pacman -S xterm"
    TITLE_LOGS="Логи TruckersMP"
    PROTON_ERROR="Выбранный Proton не найден или повреждён."
    WINE_ERROR="Wine не найден. Установите Wine."
else
    TITLE="TruckersMP Launcher"
    TEXT="Euro Truck Simulator 2 Multiplayer Manager"
    FIELD_LOGIN="Steam Login:"
    FIELD_ACTION="Action:CB"
    ACTION_START="Start game"
    ACTION_UPDATE="Update game"
    FIELD_SKIP="Skip Proton update:CHK"
    FIELD_RUNTIME="Disable Steam Runtime:CHK"
    FIELD_DISCORD="Without Discord IPC Bridge:CHK"
    FIELD_PROTON="Proton path:"
    FIELD_USE_WINE="Use Wine instead of Proton:CHK"
    BTN_RUN="Run"
    BTN_CANCEL="Exit"
    BTN_BROWSE="Browse"
    ERROR_NO_LOGIN="Steam Login is required!"
    ERROR_XTERM="xterm is required for update.\nInstall: sudo pacman -S xterm"
    TITLE_LOGS="TruckersMP Logs"
    PROTON_ERROR="Selected Proton not found or corrupted."
    WINE_ERROR="Wine not found. Please install Wine."
fi

# Определяем директорию, где находится САМ СКРИПТ
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# Путь к YAD GUI (в папке bin)
YAD_GUI="$SCRIPT_DIR/truckersmp_cli/bin/yad_gui_pp"

# Путь к truckersmp-cli
TRUCKERSMP_CLI="$SCRIPT_DIR/truckersmp-cli"

# Конфиг для сохранения настроек
CONFIG_DIR="$HOME/.config/truckersmp-launcher"
CONFIG_FILE="$CONFIG_DIR/settings.conf"
mkdir -p "$CONFIG_DIR"

# Функция для бэкапа libraryfolders.vdf
backup_libraryfolders() {
    LOCAL_STEAM_DIR="$HOME/.local/share/Steam"
    STEAM_LIBRARY_FILE="$LOCAL_STEAM_DIR/steamapps/libraryfolders.vdf"
    BACKUP_FILE="$LOCAL_STEAM_DIR/steamapps/libraryfolders.vdf.backup"
    
    if [[ -f "$STEAM_LIBRARY_FILE" ]]; then
        cp "$STEAM_LIBRARY_FILE" "$BACKUP_FILE"
        echo "Бэкап libraryfolders.vdf создан"
    else
        echo "Предупреждение: libraryfolders.vdf не найден"
    fi
}

# Функция для восстановления бэкапа libraryfolders.vdf
restore_libraryfolders() {
    LOCAL_STEAM_DIR="$HOME/.local/share/Steam"
    STEAM_LIBRARY_FILE="$LOCAL_STEAM_DIR/steamapps/libraryfolders.vdf"
    BACKUP_FILE="$LOCAL_STEAM_DIR/steamapps/libraryfolders.vdf.backup"
    
    if [[ -f "$BACKUP_FILE" ]]; then
        cp "$BACKUP_FILE" "$STEAM_LIBRARY_FILE"
        echo "Бэкап libraryfolders.vdf восстановлен"
    else
        echo "Предупреждение: бэкап libraryfolders.vdf не найден"
    fi
}

# Функция для поиска последней версии Proton
find_latest_proton() {
    local proton_paths=(
        "/usr/share/steam/compatibilitytools.d"
        "$HOME/.steam/steam/compatibilitytools.d"
        "$HOME/.steam/root/compatibilitytools.d"
        "$HOME/.local/share/Steam/compatibilitytools.d"
        "$HOME/.steam/steam/steamapps/common"
        "$HOME/.local/share/Steam/steamapps/common"
    )
    
    local latest_path=""
    local latest_version="0"
    
    for path in "${proton_paths[@]}"; do
        if [[ -d "$path" ]]; then
            for dir in "$path"/*; do
                if [[ -d "$dir" ]] && [[ -f "$dir/proton" ]]; then
                    local version_num=0
                    if [[ -f "$dir/version" ]]; then
                        local ver=$(cat "$dir/version" | head -n1 | grep -oP '\d+\.\d+' | head -1)
                        if [[ -n "$ver" ]]; then
                            version_num=$(echo "$ver" | sed 's/\.//')
                        fi
                    fi
                    if [[ $version_num -eq 0 ]]; then
                        local name=$(basename "$dir")
                        if [[ "$name" =~ [0-9]+\.[0-9]+ ]]; then
                            version_num=$(echo "$name" | grep -oP '\d+\.\d+' | head -1 | sed 's/\.//')
                        fi
                    fi
                    if [[ $version_num -gt $latest_version ]]; then
                        latest_version=$version_num
                        latest_path="$dir"
                    fi
                fi
            done
        fi
    done
    
    echo "$latest_path"
}

# Функция для получения имени версии Proton
get_proton_version() {
    local path="$1"
    if [[ -d "$path" ]] && [[ -f "$path/proton" ]]; then
        local name=$(basename "$path")
        if [[ -f "$path/version" ]]; then
            local ver=$(cat "$path/version" | head -n1)
            echo "$name $ver"
        else
            echo "$name"
        fi
    else
        echo "Не найдено"
    fi
}

# Загружаем сохранённые настройки
SAVED_LOGIN=""
SAVED_SKIP_PROTON="TRUE"
SAVED_DISABLE_RUNTIME="TRUE"
SAVED_WITHOUT_DISCORD="TRUE"
SAVED_PROTON_PATH=""
SAVED_USE_WINE="FALSE"
if [[ -f "$CONFIG_FILE" ]]; then
    source "$CONFIG_FILE"
fi

# Если путь к Proton не задан или неверный, ищем последнюю версию
if [[ -z "$SAVED_PROTON_PATH" ]] || [[ ! -d "$SAVED_PROTON_PATH" ]] || [[ ! -f "$SAVED_PROTON_PATH/proton" ]]; then
    SAVED_PROTON_PATH=$(find_latest_proton)
fi

# Получаем имя версии
PROTON_VERSION_NAME=$(get_proton_version "$SAVED_PROTON_PATH")

# Проверяем, существует ли YAD_GUI
if [[ ! -f "$YAD_GUI" ]]; then
    zenity --title="Ошибка" --text="Не найден YAD GUI: $YAD_GUI" --error 2>/dev/null || \
    echo "Ошибка: не найден $YAD_GUI"
    exit 1
fi

# Проверяем, существует ли TRUCKERSMP_CLI
if [[ ! -f "$TRUCKERSMP_CLI" ]]; then
    zenity --title="Ошибка" --text="Не найден truckersmp-cli: $TRUCKERSMP_CLI" --error 2>/dev/null || \
    echo "Ошибка: не найден $TRUCKERSMP_CLI"
    exit 1
fi

# Создаём бэкап libraryfolders.vdf перед любыми действиями
backup_libraryfolders

# Главное окно с формой
result=$("$YAD_GUI" --form \
    --title="$TITLE" \
    --text="$TEXT" \
    --image="$SCRIPT_DIR/truckersmp_cli/themes/default/logo.png" \
    --image-size=48 \
    --field="$FIELD_LOGIN" "$SAVED_LOGIN" \
    --field="$FIELD_ACTION" "$ACTION_START!$ACTION_UPDATE" \
    --field="$FIELD_SKIP" "$SAVED_SKIP_PROTON" \
    --field="$FIELD_RUNTIME" "$SAVED_DISABLE_RUNTIME" \
    --field="$FIELD_DISCORD" "$SAVED_WITHOUT_DISCORD" \
    --field="$FIELD_PROTON" "$SAVED_PROTON_PATH" \
    --field="Версия:" "$PROTON_VERSION_NAME" \
    --field="$FIELD_USE_WINE" "$SAVED_USE_WINE" \
    --button="$BTN_BROWSE:2" \
    --button="$BTN_RUN:0" \
    --button="$BTN_CANCEL:1" \
    --width="700")

RESULT_CODE=$?

# Обработка кнопки "Обзор"
if [[ $RESULT_CODE -eq 2 ]]; then
    SELECTED_DIR=$(zenity --file-selection --directory --title="Выберите папку с Proton" 2>/dev/null)
    if [[ -n "$SELECTED_DIR" ]] && [[ -d "$SELECTED_DIR" ]] && [[ -f "$SELECTED_DIR/proton" ]]; then
        SAVED_PROTON_PATH="$SELECTED_DIR"
        if [[ -f "$CONFIG_FILE" ]]; then
            sed -i "s|^SAVED_PROTON_PATH=.*|SAVED_PROTON_PATH='$SELECTED_DIR'|" "$CONFIG_FILE"
        else
            echo "SAVED_PROTON_PATH='$SELECTED_DIR'" >> "$CONFIG_FILE"
        fi
        exec "$0" "$@"
    fi
    exit 0
fi

if [[ $RESULT_CODE -ne 0 ]]; then
    exit 0
fi

IFS='|' read -r LOGIN ACTION SKIP_PROTON DISABLE_RUNTIME WITHOUT_DISCORD PROTON_PATH USE_WINE <<< "$result"

LOGIN="${LOGIN//-/_}"

echo "SAVED_LOGIN='$LOGIN'" > "$CONFIG_FILE"
echo "SAVED_SKIP_PROTON='$SKIP_PROTON'" >> "$CONFIG_FILE"
echo "SAVED_DISABLE_RUNTIME='$DISABLE_RUNTIME'" >> "$CONFIG_FILE"
echo "SAVED_WITHOUT_DISCORD='$WITHOUT_DISCORD'" >> "$CONFIG_FILE"
echo "SAVED_PROTON_PATH='$PROTON_PATH'" >> "$CONFIG_FILE"
echo "SAVED_USE_WINE='$USE_WINE'" >> "$CONFIG_FILE"

if [[ -z "$LOGIN" ]]; then
    "$YAD_GUI" --title="$TITLE" --text="$ERROR_NO_LOGIN" --button="OK:0" --error
    exit 1
fi

# Функция для проверки Proton или Wine
check_runtime() {
    if [[ "$USE_WINE" == "TRUE" ]]; then
        if ! command -v wine &>/dev/null; then
            "$YAD_GUI" --title="$TITLE" --text="$WINE_ERROR" --button="OK:0" --error
            exit 1
        fi
        echo "wine"
    else
        if [[ ! -d "$PROTON_PATH" ]] || [[ ! -f "$PROTON_PATH/proton" ]]; then
            "$YAD_GUI" --title="$TITLE" --text="$PROTON_ERROR" --button="OK:0" --error
            exit 1
        fi
        echo "proton"
    fi
}

case "$ACTION" in
    "$ACTION_UPDATE")
        CMD="update"
        ;;
    "$ACTION_START")
        CMD="start"
        RUNTIME=$(check_runtime)
        if [[ "$RUNTIME" == "proton" ]]; then
            export PROTONPATH="$PROTON_PATH"
        fi
        ;;
    *)
        CMD="start"
        ;;
esac

EXTRA_OPTS=""
if [[ "$SKIP_PROTON" == "TRUE" ]]; then
    EXTRA_OPTS="$EXTRA_OPTS --skip-update-proton"
fi
if [[ "$DISABLE_RUNTIME" == "TRUE" ]]; then
    EXTRA_OPTS="$EXTRA_OPTS --disable-steamruntime"
fi
if [[ "$WITHOUT_DISCORD" == "TRUE" ]]; then
    EXTRA_OPTS="$EXTRA_OPTS --without-wine-discord-ipc-bridge"
fi
if [[ "$USE_WINE" == "TRUE" ]]; then
    EXTRA_OPTS="$EXTRA_OPTS --wine"
fi

export STEAM_LIBRARY_PATHS="${XDG_DATA_HOME:-$HOME/.local/share}/truckersmp-cli/steamcmd_config"
mkdir -p "$STEAM_LIBRARY_PATHS"

CMD_BASE="$TRUCKERSMP_CLI $CMD ets2mp -n \"$LOGIN\" -vv $EXTRA_OPTS"

if [[ "$CMD" == "update" ]] && ! command -v xterm &>/dev/null; then
    "$YAD_GUI" --title="$TITLE" --text="$ERROR_XTERM" --button="OK:0" --error
    exit 1
fi

if [[ "$CMD" == "update" ]]; then
    konsole -e bash -c "$CMD_BASE; echo Нажми Enter для выхода...; read"
    # Восстанавливаем бэкап ПОСЛЕ обновления
    restore_libraryfolders
else
    LOGFILE="/tmp/truckersmp-launcher.log"
    > "$LOGFILE"
    (
        export HOME="$HOME"
        export STEAMROOT="$HOME/.steam"
        export STEAMDATA="$HOME/.steam"
        $CMD_BASE
    ) > "$LOGFILE" 2>&1 &
    CMD_PID=$!
    tail -f "$LOGFILE" | "$YAD_GUI" --text-info --title="$TITLE_LOGS" \
        --width="800" --height="500" \
        --scroll \
        --tail \
        --button="$BTN_CANCEL:1" &
    YAD_PID=$!
    wait $CMD_PID
    # Восстанавливаем бэкап ПОСЛЕ завершения игры
    restore_libraryfolders
    kill $YAD_PID 2>/dev/null
    pkill -P $YAD_PID 2>/dev/null
    killall tail 2>/dev/null
    sleep 1
    rm -f "$LOGFILE"
fi
