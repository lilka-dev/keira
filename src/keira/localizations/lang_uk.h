#pragma once
///////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Keira OS Header file
//
///////////////////////////////////////////////////////////////////////////////////////////////////////
// GUIDELINE: Keira all strings used in messages, or somehow written to serial, should be defined here

// clang-format off

// Multi purpose strings  /////////////////////////////////////////////////////////////////////////////
#define K_S_CURRENT_LANGUAGE_SHORT      "uk"
#define K_S_CURRENT_LANGUAGE_FULL       "Українська"

#define K_S_ARE_YOU_SURE                "Ви впевнені?"
#define K_S_ERROR                       "Помилка"
#define K_S_ATTENTION                   "Увага"
#define K_S_SUCCESS                     "Успіх"
#define K_S_PLEASE_STANDBY              "Будь ласка, зачекайте..."
#define K_S_LILKA_V2_OR_HIGHER_REQUIRED "Ця програма потребує Лілку версії 2 або вище."
#define K_S_FEATURE_IN_DEVELOPMENT      "Ця функція перебуває в розробці"
#define K_S_CANT_OPEN_DIR_FMT           "Не вдалося відкрити директорію %s"
#define K_S_CANT_OPEN_FILE_FMT          "Не вдалося відкрити файл %s"
#define K_S_CANT_CREATE_DIR_FMT         "Не вдалося створити директорію %s"
#define K_S_CANT_REMOVE_FILE_FMT        "Не вдалося видалити файл %s"
#define K_S_DIR_EMPTY_FMT               "Директорія %s порожня"
#define K_S_MENU_BACK                   "<< Назад"

#define K_S_PASSWORD                    "Пароль"
#define K_S_USER                        "Користувач"

#define K_S_SETTINGS                    "Налаштування"
#define K_S_ON                          "ON"
#define K_S_OFF                         "OFF"
#define K_S_STATUS                      "Статус"

#define K_S_SERVICES                    "Сервіси"
#define K_S_FTP                         "FTP"
#define K_S_WEB                         "Web"
#define K_S_TELNET                      "Telnet"
#define K_S_MDNS                        "mDNS"
#define K_S_LAUNCHER_MDNS               K_S_MDNS
#define K_S_LAUNCHER_MDNS_HOSTNAME      "Ім'я хоста"
#define K_S_LAUNCHER_MDNS_ENTER_HOSTNAME "Введіть ім'я хоста:"
#define K_S_LAUNCHER_AUTORUN            "Автозапуск"
#define K_S_CHANGE_ON_NEXT_BOOT         "Зміни вступлять в силу при наступному завантаженні"
#define K_S_OS_NAME                     "Keira OS"
#define K_S_OS_DESCRIPTION              "by Андерсон & friends"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// service.cpp  ///////////////////////////////////////////////////////////////////////////////////////
#define K_S_SERVICE_STARTUP_FMT "Starting service %s"
#define K_S_SERVICE_DIE_FMT     "Service %s died"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/imageviewer.cpp ///////////////////////////////////////////////////////////////////////////////
#define K_S_IMAGEVIEWER_NAME      "Переглядач зображень"
#define K_S_IMAGEVIEWER_CANT_OPEN "Не вдалося відкрити зображення"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/launcher.cpp //////////////////////////////////////////////////////////////////////////////////
#define K_S_LAUNCHER_MAIN_MENU         "Головне меню"
#define K_S_LAUNCHER_HOME_HINT         "Натисніть A для меню"
#define K_S_LAUNCHER_APPS              "Додатки"
#define K_S_LAUNCHER_DEMOS             "Демо"
#define K_S_LAUNCHER_LINES             "Лінії"
#define K_S_LAUNCHER_DISK              "Диск"
#define K_S_LAUNCHER_TRANSFORM         "Перетворення"
#define K_S_LAUNCHER_BALL              "М'ячик"
#define K_S_LAUNCHER_CUBE              "Куб"
#define K_S_LAUNCHER_EPILEPSY          "Епілепсія"
#define K_S_LAUNCHER_PET_PET           "PetPet"
#define K_S_LAUNCHER_TESTS             "Тести"
#define K_S_LAUNCHER_KEYBOARD          "Клавіатура"
#define K_S_LAUNCHER_SPI_TEST          "Тест SPI"
#define K_S_LAUNCHER_I2C_SCANNER       "I2C-сканер"
#define K_S_LAUNCHER_GPIO_MANAGER      "GPIO-менеджер"
#define K_S_LAUNCHER_COMBO             "Combo" // wtf?
#define K_S_LAUNCHER_CALLBACK_TEST     "CallbackTest"
#define K_S_LAUNCHER_LILCATALOG        "ЛілКаталог"
#define K_S_LAUNCHER_LILTRACKER        "ЛілТрекер"
#define K_S_LAUNCHER_LETRIS            "Летріс"
#define K_S_LAUNCHER_TAMAGOTCHI        "Тамагочі"
#define K_S_LAUNCHER_WEATHER           "Погода"
#define K_S_LAUNCHER_PASTEBIN          "Pastebin"
#define K_S_LAUNCHER_FMANAGER          "Файловий менеджер"
#define K_S_LAUNCHER_DEV_MENU          "Розробка"
#define K_S_LAUNCHER_LIVE_LUA          "Live Lua" // Lua live?
#define K_S_LAUNCHER_LUA_REPL          "Lua REPL"
#define K_S_LAUNCHER_WIFI              "WiFi"
#define K_S_LAUNCHER_WIFI_ADAPTER      "WiFi-адаптер"
#define K_S_LAUNCHER_WIFI_NETWORKS     "Мережі WiFi"
#define K_S_LAUNCHER_WIFI_TX_POWER     "Потужність WiFi"
#define K_S_LAUNCHER_SD                "SD"
#define K_S_LAUNCHER_SD_FORMAT         "Форматування SD-карти"
#define K_S_LAUNCHER_SD_SPEED          "Частота SD картки"
#define K_S_LAUNCHER_DISPLAY           "Дисплей"
#define K_S_LAUNCHER_DISPLAY_SPEED     "Частота дисплея"
#define K_S_LAUNCHER_DISPLAY_SPI_MODE  "Режим SPI дисплея"
#define K_S_LAUNCHER_SOUND             "Звук"
#define K_S_LAUNCHER_SERVICES          K_S_SERVICES
#define K_S_LAUNCHER_WEB               K_S_WEB
#define K_S_LAUNCHER_TELNET            K_S_TELNET
#define K_S_LAUNCHER_FTP               K_S_FTP
#define K_S_LAUNCHER_FTP_USER          K_S_USER
#define K_S_LAUNCHER_FTP_PASSWORD      K_S_PASSWORD
#define K_S_LAUNCHER_FTP_IP            "IP"
#define K_S_LAUNCHER_STATUSBAR         "Статусбар"
#define K_S_LAUNCHER_CLOCK             "Годинник"
#define K_S_LAUNCHER_CLOCK_0           "Нема"
#define K_S_LAUNCHER_CLOCK_1           "HH:MM:SS"
#define K_S_LAUNCHER_CLOCK_2           "HH:MM"
#define K_S_LAUNCHER_CLOCK_3           "*HH:MM"
#define K_S_LAUNCHER_MEM               "Пам'ять"
#define K_S_LAUNCHER_MEM_0             "Нема"
#define K_S_LAUNCHER_MEM_1             "Іконка"
#define K_S_LAUNCHER_MEM_2             "Текст"
#define K_S_LAUNCHER_NETWORK           K_S_LAUNCHER_WIFI
#define K_S_LAUNCHER_NETWORK_0         "Нема"
#define K_S_LAUNCHER_NETWORK_1         "Іконка"
#define K_S_LAUNCHER_BATTERY           "Батарея"
#define K_S_LAUNCHER_BATTERY_0         "Нема"
#define K_S_LAUNCHER_BATTERY_1         "Іконка + текст"
#define K_S_LAUNCHER_BATTERY_2         "Іконка"
#define K_S_LAUNCHER_BATTERY_3         "Текст"
#define K_S_LAUNCHER_BATTERY_4         "Вольти"
#define K_S_LAUNCHER_BATTERY_INFO      "Стан батареї"
#define K_S_LAUNCHER_BATTERY_INFO_FMT  "Стан: %s\nРівень: %s\nНапруга: %s"
#define K_S_LAUNCHER_BATTERY_STATUS_NOT_PRESENT "Відсутня"
#define K_S_LAUNCHER_BATTERY_STATUS_DISCHARGING "Розряджається"
#define K_S_LAUNCHER_BATTERY_STATUS_CHARGING    "Заряджається"
#define K_S_LAUNCHER_BATTERY_STATUS_FULL        "Заряджена"
#define K_S_LAUNCHER_BATTERY_R_TOP     "Верхній рез. (кОм)"
#define K_S_LAUNCHER_BATTERY_R_BOTTOM  "Нижній рез. (кОм)"
#define K_S_LAUNCHER_BATTERY_ENTER_R_TOP    "Верхній резистор (кОм):"
#define K_S_LAUNCHER_BATTERY_ENTER_R_BOTTOM "Нижній резистор (кОм):"
#define K_S_LAUNCHER_BATTERY_INVALID_RESISTOR "Некоректне значення (> 0)"
#define K_S_LAUNCHER_BATTERY_CONFIRM_RESISTOR_FMT "Встановити %u кОм?"
#define K_S_LAUNCHER_BATTERY_MIN_VOLTAGE "Мін. напруга (В)"
#define K_S_LAUNCHER_BATTERY_MAX_VOLTAGE "Макс. напруга (В)"
#define K_S_LAUNCHER_BATTERY_ENTER_MIN_VOLTAGE "Мін. напруга (В):"
#define K_S_LAUNCHER_BATTERY_ENTER_MAX_VOLTAGE "Макс. напруга (В):"
#define K_S_LAUNCHER_BATTERY_INVALID_VOLTAGE "Некоректна напруга"
#define K_S_LAUNCHER_BATTERY_CONFIRM_VOLTAGE_FMT "Встановити %.2f В?"

#define K_S_LAUNCHER_MULTIBOOT         "MultiBoot"
#define K_S_LAUNCHER_MULTIBOOT_OTA    "Завантажити OTA прошивку"

#define K_S_LAUNCHER_ABOUT_SYSTEM      "Про систему"
#define K_S_LAUNCHER_ABOUT             "Про пристрій"
#define K_S_LAUNCHER_FIRMWARE_VERSION  "Версія прошивки"
#define K_S_LAUNCHER_EASTER_EGG        "Сюрприз!"
#define K_S_LAUNCHER_ABOUT_FMT         "Keira: %s\nSDK: %s\nESP-IDF: %s\n\n"         
#define K_S_LAUNCHER_VERSION_FMT       "Keira: %s\nSDK: %s\nESP-IDF: %s"
#define K_S_LAUNCHER_DEVICE_INFO       "Інфо про пристрій"
#define K_S_LAUNCHER_DEVICE_INFO_FMT   "Пристрій: %s\nЧіп: %s\nРевізія: %d\nЧастота: %d МГц\nЯдер: %d\nIP: %s"
#define K_S_PARTITION_TABLE            "Таблиця розділів"
#define K_S_LAUNCHER_FACTORY_RESET     "Скинути налаштування"
#define K_S_LAUNCHER_REBOOT            "Перезавантаження"

#define K_S_LAUNCHER_FACTORY_RESET_DISCLAIMER_ALERT "УВАГА: Це видалить всі налаштування!\n\nПродовжити?\n\nSTART - продовжити\nA - скасувати"
#define K_S_LAUNCHER_FACTORY_RESET_SUCCESS_ALERT    "Скидання налаштувань завершено!\n\nСистему буде перезавантажено."
#define K_S_LAUNCHER_SELECT_TX_POWER   "Оберіть потужність"
#define K_S_LAUNCHER_ENABLE_WIFI_FIRST "Спочатку увімкніть WiFi-адаптер"
#define K_S_LAUNCHER_PARTITION_FMT "Адреса: 0x%s\nРозмір: 0x%s"
#define K_S_LAUNCHER_FORMAT        "Форматування"
#define K_S_LAUNCHER_FORMAT_DISCLAIMER_ALERT    "УВАГА: Це очистить ВСІ дані з SD-карти!\n\nПродовжити?\n\nSTART - продовжити\nA - скасувати"

#define K_S_LAUNCHER_PLEASE_STANDBY K_S_PLEASE_STANDBY

#define K_S_LAUNCHER_FORMAT_ERROR_ALERT    "Не вдалося форматувати SD-карту.\n\nСистему буде перезавантажено."

#define K_S_LAUNCHER_FORMAT_SUCCESS_ALLERT "Форматування SD-карти завершено!\n\nСистему буде перезавантажено."
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/wifi_config.cpp ///////////////////////////////////////////////////////////////////////////////
#define K_S_WIFI_CONFIG_SCANING_NETWORKS    "Скануємо мережі WiFi..."
#define K_S_WIFI_CONFIG_SCAN_ERROR_CODE_FMT "Не вдалося сканувати мережі, код помилки: %d"
#define K_S_WIFI_CONFIG_NETWORKS            "Мережі"

#define K_S_WIFI_CONFIG_ABOUT_NETWORK_FMT   "Канал: %d\nСила сигналу: %ddb\nMAC: %s\nЗахист: %s"

#define K_S_WIFI_CONFIG_CONNECTING_TO_OPEN_INSECURE_NETWORK_FMT "Ви під'єднуєтеся до незахищеної мережі %s\n\nA - продовжити\nB - обрати іншу мережу"

#define K_S_WIFI_CONFIG_ENTER_PASSWORD              "Введіть пароль:"
#define K_S_WIFI_CONFIG_CONNECTING                  "Під'єднуємось..."
#define K_S_WIFI_CONFIG_CONNECTED_TO_NETWORK_FMT    "Під'єднано до мережі %s"
#define K_S_WIFI_CONFIG_CANT_CONNECT_TO_NETWORK_FMT "Не вдалося під'єднатись до мережі %s"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/demos/scan_i2c.cpp ////////////////////////////////////////////////////////////////////////////
#define K_S_I2C_INIT_ABOUT            "I2C init: SDA=%d, SCL=%d"
#define K_S_I2C_SCANNER_SCAN_START    "Starting I2C scan..."
#define K_S_I2C_SCANNER_SCAN_DONE     "I2C scan done."
#define K_S_I2C_SCANNER_DEVICES_FOUND "Found %d devices."
#define K_S_I2C_SCANNER_SDA           "SDA"
#define K_S_I2C_SCANNER_SCL           "SCL"
#define K_S_I2C_SCANNER_FREQUENCY     "Частота"
#define K_S_I2C_SCANNER_SCAN          "Сканувати"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/demos/transform.cpp ///////////////////////////////////////////////////////////////////////////
#define K_S_TRANSFORM_CANT_LOAD_FACE     "Не вдалось завантажити face.bmp з SD-карти." // FACEPALM.BMP
#define K_S_TRANFORM_DRAWING_FACE_AT_FMT "Drawing face at %d, %d"

///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/fmanager.cpp/.h ///////////////////////////////////////////////////////////////////////////////
#define K_S_FMANAGER_COPYING                              "Копіювання..."
#define K_S_FMANAGER_MD5_CALC                             "Обчислення МD5"
#define K_S_FMANAGER_LOADING                              "Завантаження"
#define K_S_FMANAGER_ENTER_NEW_FOLDER_NAME                "Введіть назву нової папки"
#define K_S_FMANAGER_ENTER_NEW_NAME                       "Введіть нову назву"
#define K_S_FMANAGER_OPTIONS                              "Опції"
#define K_S_FMANAGER_OPEN                                 "Відкрити"
#define K_S_FMANAGER_OPEN_WITH                            "Відкрити з"
#define K_S_FMANAGER_CREATE_FOLDER                        "Створити папку"
#define K_S_FMANAGER_RENAME                               "Перейменувати"
#define K_S_FMANAGER_DELETE                               "Видалити"
#define K_S_FMANAGER_INFO_ABOUT_FILE                      "Інформація"
#define K_S_FMANAGER_SELECT_APP                           "Оберіть додаток"
#define K_S_FMANAGER_FILE_MANAGER                         "Файловий менеджер"
#define K_S_FMANAGER_NES_EMULATOR                         "Емулятор NES"
#define K_S_FMANAGER_FIRMWARE_LOADER                      "Завантажувач прошивок"
#define K_S_FMANAGER_LUA                                  "Lua"
#define K_S_FMANAGER_LILTRACKER                           K_S_LAUNCHER_LILTRACKER
#define K_S_FMANAGER_MAD_PLAYER                           "MadPlayer"
#define K_S_FMANAGER_IMAGE_VIEWER                         K_S_IMAGEVIEWER_NAME
#define K_S_FMANAGER_ACTIONS_ON_SELECTED                  "Дії над вибраним"
#define K_S_FMANAGER_COPY_SELECTED                        "Копіювати вибране"
#define K_S_FMANAGER_MOVE_SELECTED                        "Перемістити вибране"
#define K_S_FMANAGER_DELETE_SELECTED                      "Видалити вибране"
#define K_S_FMANAGER_CLEAR_SELECTION                      "Очистити вибране"
#define K_S_FMANAGER_CALC_INTERRUPTED                     "Не обчислено"
#define K_S_FMANAGER_ARE_YOU_SURE_ALERT                   K_S_ARE_YOU_SURE
#define K_S_FMANAGER_THIS_OP_WOULD_DELETE_FILE_FMT        "Ця операція видалить файл %s\nПродовжити: START\nВихід: B"
#define K_S_FMANAGER_THIS_OP_WOULD_DELETE_COUNT_FILES_FMT "Ця операція видалить %d файлів\nПродовжити: START\nВихід: B"
#define K_S_FMANAGER_SELECTED_ENTRIES_EXIT_FMT            "Вибрано %d файлів\nПідтвердити вихід: START\nПовернутися: B"
#define K_S_FMANAGER_ABOUT_DIR_FMT                        "Тип: директорія\nШлях: %s"

#define K_S_FMANAGER_ABOUT_FILE_FMT                       "Тип: файл\nРозмір: %s\nMD5: %s\n"
// TODO: MOVE MULTIBOOT TO SEPARATE APP
#define K_S_FMANAGER_MULTIBOOT_ABOUT_FMT            "%s\n\nРозмір: %s"

#define K_S_FMANAGER_MULTIBOOT_STARTING             "Починаємо..."
#define K_S_FMANAGER_MULTIBOOT_ERROR_FMT            "Етап: %d\nКод: %d"
#define K_S_FMANAGER_SORTING                        "Сортування..."
#define K_S_FMANAGER_ALMOST_DONE                    "Майже готово..."
#define K_S_FMANAGER_THIS_OP_WOULD_DELETE_FILE      "Ця операція видалить файл\n"
#define K_S_FMANAGER_NOT_ENOUGH_MEMORY_TO_FINISH_OP "Недостатньо пам'яті аби завершити операіцю"
#define K_S_FMANAGER_SELECTED_FILES_FMT             "Вибрано %d файл(ів)"
#define K_S_FMANAGER_CANT_DO_OP                     "Не можу виконати операцію"
#define K_S_FMANAGER_FILE_ADDED_TO_BUFFER_EXCHANGE  "Файл додано в буфер обміну"
///////////////////////////////////////////////////////////////////////////////////////////////////////
// apps/liltracker/liltracker.cpp ////////////////////////////////////////////
#define K_S_LILTRACKER_SAVE_TRACK             "Зберегти трек"
#define K_S_LILTRACKER_OPEN_TRACK             "Відкрити трек"
#define K_S_LILTRACKER_CREATE_NEW_TRACK       "++ Створити новий"
#define K_S_LILTRACKER_ENTER_FILENAME         "Введіть назву файлу"
#define K_S_LILTRACKER_FILENAME_CANT_BE_EMPTY "Назва файлу не може бути порожньою"
#define K_S_LILTRACKER_CLEAR_TRACK_DATA       "Очистити всі дані\nкомпозиції?\n[START]Так\n[B]Ні"
#define K_S_LILTRACKER_OPEN                   "Відкрити"
#define K_S_LILTRACKER_SAVE                   "Зберегти"
#define K_S_LILTRACKER_RESET                  "Скинути"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lilcatalog/lilcatalog.cpp /////////////////////////////////////////////////////////////////////
#define K_S_LILCATALOG_APP                           "ЛілКаталог"

#define K_S_LILCATALOG_APPS                          "Додатки"
#define K_S_LILCATALOG_MODS                          "Моди"
#define K_S_LILCATALOG_WALLPAPERS                    "Шпалери"
#define K_S_LILCATALOG_STOP                          "Вихід"
#define K_S_LILCATALOG_BACK                          "Назад"
#define K_S_LILCATALOG_EMPTY                         ""

#define K_S_LILCATALOG_START                         "Запустити"
#define K_S_LILCATALOG_INSTALL                       "Встановити"
#define K_S_LILCATALOG_REMOVE                        "Видалити"
#define K_S_LILCATALOG_UPDATE                        "Оновити"
#define K_S_LILCATALOG_UPDATES                       "Оновлення"
#define K_S_LILCATALOG_CHECKING_UPDATES              "Перевірка оновлень..."
#define K_S_LILCATALOG_NO_UPDATES                    "Усе оновлено"
#define K_S_LILCATALOG_UPDATE_ALL_FMT                "Оновити все (%d)"
#define K_S_LILCATALOG_SET_WALLPAPER                 "Встановити як шпалери"
#define K_S_LILCATALOG_WALLPAPER_SET                 "Шпалери встановлено"
#define K_S_LILCATALOG_SOURCE                        "Джерело"
#define K_S_LILCATALOG_ENTRY_DESCRIPTION             "Опис"
#define K_S_LILCATALOG_LOADING                       "Завантаження"
#define K_S_LILCATALOG_LOADING_CATALOG               "Завантаження каталогу..."
#define K_S_LILCATALOG_STARTING                      "Починаємо..."
#define K_S_LILCATALOG_ENTRY_DESCRIPTION_NAME        "Назва: "
#define K_S_LILCATALOG_ENTRY_DESCRIPTION_AUTHOR      "Автор: "
#define K_S_LILCATALOG_ENTRY_DESCRIPTION_DESCRIPTION "Опис: "
#define K_S_LILCATALOG_ENTRY_DESCRIPTION_FILE        "Файл: "

#define K_S_LILCATALOG_NEXT_PAGE                     ">> Наступна сторінка"
#define K_S_LILCATALOG_PREV_PAGE                     "<< Попередня сторінка"
#define K_S_LILCATALOG_SIZE                          "Розмір:"
#define K_S_LILCATALOG_FILE_LOADING                  "Завантаження файлу..."
#define K_S_LILCATALOG_FILE_LOADING_COMPLETE         "Файл завантажено та збережено"

#define K_S_LILCATALOG_ARCHIVE_NOTICE                "Архіви потрібно розпакувати вручну"
#define K_S_LILCATALOG_UNSUPPORTED_TYPE              "Непідтримуваний тип файлу"
#define K_S_LILCATALOG_CLEAR_CACHE                   "Очистити кеш"
#define K_S_LILCATALOG_CACHE_CLEARED                 "Кеш очищено"
#define K_S_LILCATALOG_INSTALLED                     "Встановлені"
#define K_S_LILCATALOG_NO_INSTALLED                  "Немає встановлених"
#define K_S_LILCATALOG_NO_BINARY                     "Цей додаток не має файлів для завантаження"
#define K_S_LILCATALOG_VIEW_SOURCE                   "Переглянути джерело"

#define K_S_LILCATALOG_ERROR_CREATE_FOLDER           "Помилка створення каталогу"
#define K_S_LILCATALOG_ERROR_LOAD_CATALOG            "Помилка завантаження каталогу"
#define K_S_LILCATALOG_ERROR_FILE_OPEN               "Помилка відкриття файлу"
#define K_S_LILCATALOG_ERROR_CONNECTION              "Помилка підключення:\n"
#define K_S_LILCATALOG_ERROR_DIRETORY_CREATE         "Помилка створення директорії"
#define K_S_LILCATALOG_ERROR_STAGE1                  "Етап: 1\nКод: "
#define K_S_LILCATALOG_ERROR_STAGE2                  "Етап: 2\nКод: "
#define K_S_LILCATALOG_ERROR_STAGE3                  "Етап: 3\nКод: "
#define K_S_LILCATALOG_SD_NOTFOUND                   "SD карта не знайдена. Неможливо продовжити"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/demos/letris.cpp //////////////////////////////////////////////////////////////////////////////
#define K_S_LETRIS_GAME_OVER      "Game over"
#define K_S_LETRIS_GAME_OVER_LONG "Гру завершено!\nТи намагався. :)"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/settings/sound.cpp ////////////////////////////////////////////////////////////////////////////
#define K_S_SETTINGS_SOUND                "Звук"
#define K_S_SETTINGS_SOUND_VOLUME         "Гучність:"
#define K_S_SETTINGS_SOUND_STARTRUP       "Звук вітання:"
#define K_S_SETTINGS_SOUND_BUZZER_STARTUP "Вітання бузером:"
#define K_S_SETTINGS_SOUND_SAVE           "<< Зберегти"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// services/screenshot.cpp ////////////////////////////////////////////////////////////////////////////
#define K_S_SCREENSHOT_SAVED      "Скріншот збережено"
#define K_S_SCREENSHOT_SAVE_ERROR "Помилка збереження скріншоту"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// services/network.cpp ///////////////////////////////////////////////////////////////////////////////
#define K_S_NET_OFFLINE "WiFi втрачено"
#define K_S_NET_ONLINE  "Приєднано до WiFi"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/demos/combo.cpp ///////////////////////////////////////////////////////////////////////////////
#define K_S_COMBO_FOR_EXIT_HOLD            "Для виходу затисніть"
#define K_S_COMBO_HOLD_SELECT_FOR_TIME_FMT "[SELECT] на %d сек"
#define K_S_COMBO_PRESS_START              "Натисніть [START]"
#define K_S_COMBO_TO_CONTINUE              "для продовження"
#define K_S_COMBO_PRESS                    "Натисніть"
#define K_S_COMBO_HOLD_ANY                 "Затисніть будь-яку"
#define K_S_COMBO_BUTTON_FOR_ONE_SEC       "кнопку на 1 сек"
#define K_S_COMBO_PRESS_TOGETHER           "Натисніть разом"
#define K_S_COMBO_TIMEOUT_FMT              "Таймаут %d мс"
#define K_S_COMBO_END                      "Кінець!"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/weather/weather.cpp ///////////////////////////////////////////////////////////////////////////
#define K_S_WEATHER_CLEAR_SKY                     "Чисте небо" // 0

#define K_S_WEATHER_MOSTLY_CLEAR                  "Переважно ясно" // 1
#define K_S_WEATHER_PARTLY_CLOUDY                 "Частково хмарно" // 2
#define K_S_WEATHER_OVERCAST                      "Хмарно" //3

#define K_S_WEATHER_FOG                           "Туман" //45
#define K_S_WEATHER_FREEZING_FOG                  "Паморозь" //48

#define K_S_WEATHER_LIGHT_DRIZZLE                 "Легка мжичка" //51
#define K_S_WEATHER_DRIZZLE                       "Мжичка" //53
#define K_S_WEATHER_HEAVY_DRIZZLE                 "Сильна мжичка" //55

#define K_S_WEATHER_LIGHT_FREEZING_DRIZZLE        "Легка мжичка" //56
#define K_S_WEATHER_HEAVY_FREEZING_DRIZZLE        "Сильна мжичка" //57

#define K_S_WEATHER_LIGHT_RAIN                    "Легкий дощ" //61
#define K_S_WEATHER_RAIN                          "Дощ" //63
#define K_S_WEATHER_HEAVY_RAIN                    "Сильний дощ" // 65

#define K_S_WEATHER_LIGHT_FREEZING_RAIN           "Дощ" // 66
#define K_S_WEATHER_HEAVY_FREEZING_RAIN           "Сильний дощ" //67

#define K_S_WEATHER_LIGHT_SNOW                    "Легкий сніг" // 71
#define K_S_WEATHER_SNOW                          "Сніг" // 73
#define K_S_WEATHER_HEAVY_SNOW                    "Сильний сніг" // 75

#define K_S_WEATHER_SNOW_GRAINS                   "Сніжинки" // 77

#define K_S_WEATHER_LIGHT_SHOWERS                 "Легка злива" // 80
#define K_S_WEATHER_SHOWERS                       "Злива" // 81
#define K_S_WEATHER_HEAVY_SHOWERS                 "Сильна злива" // 82

#define K_S_WEATHER_RAIN_AND_SNOW                 "Дощ зі снігом" // 85
#define K_S_WEATHER_HEAVY_RAIN_AND_SNOW           "Сильний дощ зі снігом" // 86

#define K_S_WEATHER_THUNDERSTORM                  "Легка гроза" // 95
#define K_S_WEATHER_THUNDERSTORM_WITH_HAIL        "Гроза" // 96
#define K_S_WEATHER_SEVERE_THUNDERSTORM_WITH_HAIL "Сильна гроза" // 99

#define K_S_WEATHER_LOADING_DATA                  "Отримання даних..."
#define K_S_WEATHER_DATA_PATTERN_ERROR            "Помилка десеріалізації"
#define K_S_WEATHER_DATA_LOAD_ERROR_FMT           "Помилка отримання даних:\nКод відповіді: %d"

#define K_S_WEATHER_LOCATION_NOT_SET              "Локацію не налаштовано"
#define K_S_WEATHER_SELECT_TO_SETUP               "[SELECT] - налаштування"
#define K_S_WEATHER_A_TO_EXIT                     "[A] - вихід" // LOL WHY
#define K_S_WEATHER_TEMP_FMT                      "%.1f °C"
#define K_S_WEATHER_WIND_SPEED_FMT                "%.1f км/год"

#define K_S_WEATHER_LATITUDE                      "Широта"
#define K_S_WEATHER_LATITUDE_S                    "широту"
#define K_S_WEATHER_LONGITUDE                     "Довгота"
#define K_S_WEATHER_LONGITUDE_S                   "довготу"

#define K_S_WEATHER_INPUT                         "Введіть"

#define K_S_WEATHER_SAVE                          "Зберегти"
#define K_S_WEATHER_CANCEL                        "Скасувати"

///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/usbdrive/usbdrive.cpp /////////////////////////////////////////////////////////////////////////
#define K_S_USB_DRIVE_TITLE                       "USB-накопичувач"
#define K_S_USB_DRIVE_EXPERIMENTAL_TITLE          "Увага"
#define K_S_USB_DRIVE_EXPERIMENTAL_WARNING        "Експериментальна функція.\n" \
                                                  "Serial буде вимкнено.\n\n" \
                                                  "[START] - OK  [A] - Скасувати"
#define K_S_USB_DRIVE_INITIALIZING                "Ініціалізація USB..."
#define K_S_USB_DRIVE_INIT_ERROR                  "Помилка ініціалізації USB"
#define K_S_USB_DRIVE_NO_SD                       "SD-карта недоступна"
#define K_S_USB_DRIVE_CONNECT_USB                 "Підключіть USB-кабель до ПК"
#define K_S_USB_DRIVE_CONNECTED                   "Підключено до ПК"
#define K_S_USB_DRIVE_EJECTED                     "Безпечно вилучено"
#define K_S_USB_DRIVE_PC_INSTRUCTION              "SD доступна на ПК"
#define K_S_USB_DRIVE_SAFE_EJECT                  "Вийміть диск перед виходом"
#define K_S_USB_DRIVE_PRESS_A_TO_EXIT             "[A] - вихід"
#define K_S_USB_DRIVE_DISCONNECTING               "Від'єднання..."
#define K_S_USB_DRIVE_REBOOT_REQUIRED             "Пристрій перезавантажиться..."
#define K_S_USB_DRIVE_NOT_EJECTED                 "Не вилучено безпечно!"
#define K_S_USB_DRIVE_EJECT_WARNING               "Дані можуть бути пошкоджені"
#define K_S_USB_DRIVE_PRESS_START_CONTINUE        "[START] - продовжити"
#define K_S_USB_DRIVE_PRESS_B_CANCEL              "[B] - скасувати"
#define K_S_LAUNCHER_USB_DRIVE                    "USB-накопичувач"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/pastebin/pastebinApp.cpp //////////////////////////////////////////////////////////////////////
#define K_S_PASTEBIN_CODE                         "Код"
#define K_S_PASTEBIN_NAME                         "Назва"
#define K_S_PASTEBIN_DOWNLOAD                     "Завантажити"
#define K_S_PASTEBIN_ENTER_CODE                   "Введіть код"
#define K_S_PASTEBIN_ENTER_NAME                   "Введіть назву"
#define K_S_PASTEBIN_ERROR_CREATE_DIR             "Помилка створення директорії"
#define K_S_PASTEBIN_ERROR_OPEN_FILE              "Помилка відкриття файлу"
#define K_S_PASTEBIN_FILE_DOWNLOADED_FMT          "Файл завантажено в \n%s"
#define K_S_PASTEBIN_REQUEST_FAIL_FMT             "Помилка HTTP\n%s"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/luarunner.cpp /////////////////////////////////////////////////////////////////////////////
#define K_S_LUA_ERROR                             "Помилка: "
#define K_S_LUA_AWAIT_CODE_FROM_UART              "Очікування коду\nз  UART...\n\nНатисність [A]\nдля виходу."
#define K_S_LUA_DOWNLOAD                          "Завантаження..."
#define K_S_LUA_REPL_AWAIT_CODE_FROM_UART         "REPL:\nОчікування коду\nз  UART...\n\nНатисність [A]\nдля виходу."
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_resources.cpp ////////////////////////////////////////////////////////////////////
#define K_S_LUA_RESOURCES_LOAD_IMAGE_ERROR_FMT    "Не вдалося завантажити зображення %s"
#define K_S_LUA_RESOURCES_INVALID_IMAGE           "Невірне зображення"
#define K_S_LUA_RESOURCES_UNSUPPORTED_AUDIO_FMT   "Непідтримуваний формат аудіо: %s"
#define K_S_LUA_RESOURCES_OPEN_AUDIO_ERROR_FMT    "Не вдалося відкрити аудіо-файл %s"
#define K_S_LUA_RESOURCES_EMPTY_AUDIO_FMT         "Аудіо-файл порожній: %s"
#define K_S_LUA_RESOURCES_NO_MEMORY_AUDIO_FMT     "Недостатньо пам'яті для аудіо-файлу %s (%d байт)"
#define K_S_LUA_RESOURCES_READ_AUDIO_ERROR_FMT    "Не вдалося прочитати аудіо-файл %s"
#define K_S_LUA_RESOURCES_READ_FILE_ERROR_FMT     "Не вдалося прочитати файл %s"
#define K_S_LUA_RESOURCES_WRITE_FILE_ERROR_FMT    "Не вдалося записати файл %s"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/tests/keyboard/keyboard.cpp //////////////////////////////////////////////////////////////////
#define K_S_KEYBOARD_ENTER_TEXT                    "Введіть текст: "
#define K_S_KEYBOARD_YOU_ENTERED                   "Ви ввели:"
//////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_state.cpp //////////////////////////////////////////////////////////////////////
#define K_S_LUA_STATE_CANT_OVERWRITE_FMT           "Неможливо перезаписати state.%s"
#define K_S_LUA_STATE_SAVE_FROM_FILE_ONLY          "Збереження стану доступне лише при запуску з файлу"
#define K_S_LUA_STATE_TABLE_UNDEFINED              "Таблиця state не визначена"
#define K_S_LUA_STATE_SAVE_ERROR_FMT               "Не вдалося зберегти стан у файл %s"
#define K_S_LUA_STATE_RESET_FROM_FILE_ONLY         "Скидання стану доступне лише при запуску з файлу"
#define K_S_LUA_STATE_CLEAR_FROM_FILE_ONLY         "Очищення стану доступне лише при запуску з файлу"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_geometry.cpp ///////////////////////////////////////////////////////////////////
#define K_S_LUA_GEOMETRY_ARGS_8_FMT                "Очікується 8 аргументів, отримано %d"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_sdcard.cpp /////////////////////////////////////////////////////////////////////
#define K_S_LUA_SDCARD_NOT_FOUND                   "SD-картку не знайдено"
#define K_S_LUA_SDCARD_SIZE_READ_ERROR             "Помилка читання розміру"
#define K_S_LUA_SDCARD_SEEK_ERROR                  "Помилка пошуку"
#define K_S_LUA_SDCARD_READ_ERROR                  "Помилка читання"
#define K_S_LUA_SDCARD_WRITE_ERROR                 "Помилка запису"
#define K_S_LUA_SDCARD_READ_FILE_ERROR             "Помилка читання з файлу"
#define K_S_LUA_SDCARD_REMOVE_ERROR_FMT            "Помилка видалення файлу: %d"
#define K_S_LUA_SDCARD_RENAME_ERROR_FMT            "Помилка перейменування файлу: %d"
#define K_S_LUA_SDCARD_DIR_EMPTY_OR_ERROR          "Директорія порожня, або сталася помилка читання директорії"
#define K_S_LUA_SDCARD_DIR_READ_ERROR              "Не вдалося прочитати директорію"
#define K_S_LUA_SDCARD_ARGS_1_FMT                  "Очікується 1 аргумент, отримано %d"
#define K_S_LUA_SDCARD_ARGS_2_FMT                  "Очікується 2 аргументи, отримано %d"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_fs.cpp /////////////////////////////////////////////////////////////////////
#define K_S_LUA_FS_SIZE_READ_ERROR             "Помилка читання розміру"
#define K_S_LUA_FS_SEEK_ERROR                  "Помилка пошуку"
#define K_S_LUA_FS_READ_ERROR                  "Помилка читання"
#define K_S_LUA_FS_WRITE_ERROR                 "Помилка запису"
#define K_S_LUA_FS_READ_FILE_ERROR             "Помилка читання з файлу"
#define K_S_LUA_FS_NOT_OPEN_ERROR              "Файл не відкрито або вже закрито"
#define K_S_LUA_FS_NEGATIVE_ARG                "значення не може бути від'ємним"
#define K_S_LUA_FS_REMOVE_ERROR_FMT            "Не вдалося видалити %s: %s"
#define K_S_LUA_FS_RENAME_ERROR_FMT            "Не вдалося перейменувати %s на %s: %s"
#define K_S_LUA_FS_DIR_READ_ERROR_FMT          "Не вдалося прочитати директорію %s: %s"
#define K_S_LUA_FS_MKDIR_ERROR_FMT             "Не вдалося створити директорію %s: %s"
#define K_S_LUA_FS_ARGS_1_FMT                  "Очікується 1 аргумент, отримано %d"
#define K_S_LUA_FS_ARGS_2_FMT                  "Очікується 2 аргументи, отримано %d"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_audio.cpp //////////////////////////////////////////////////////////////////////
#define K_S_LUA_AUDIO_INVALID_RESOURCE             "Невірний аудіо-ресурс"
#define K_S_LUA_AUDIO_UNSUPPORTED_FORMAT_FMT       "Непідтримуваний формат аудіо: %s"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_wifi.cpp ///////////////////////////////////////////////////////////////////////
#define K_S_LUA_WIFI_ARGS_1_FMT                    "Очікується 1 аргумент, отримано %d"
#define K_S_LUA_WIFI_ARGS_2_FMT                    "Очікується 2 аргументи, отримано %d"
#define K_S_LUA_WIFI_ARGS_5_FMT                    "Очікується 5 аргументів, отримано %d"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_buzzer.cpp /////////////////////////////////////////////////////////////////////
#define K_S_LUA_BUZZER_ARGS_1_OR_2_FMT             "Очікується 1 або 2 аргументи, отримано %d"
#define K_S_LUA_BUZZER_ARGS_2_FMT                  "Очікується 2 аргументи, отримано %d"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_http.cpp ///////////////////////////////////////////////////////////////////////
#define K_S_LUA_HTTP_ARGS_1_FMT                    "Очікується 1 аргумент, отримано %d"
#define K_S_LUA_HTTP_ARG_MUST_BE_TABLE             "Аргумент має бути таблицею"
#define K_S_LUA_HTTP_CANT_OPEN_FILE_FMT            "Не вдалося відкрити %s"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_math.cpp ///////////////////////////////////////////////////////////////////////
#define K_S_LUA_MATH_ARGS_0_1_2_FMT                "Очікується 0, 1 або 2 аргументи, отримано %d"
#define K_S_LUA_MATH_ARGS_1_FMT                    "Очікується 1 аргумент, отримано %d"
#define K_S_LUA_MATH_ARGS_1_OR_2_FMT               "Очікується 1 або 2 аргументи, отримано %d"
#define K_S_LUA_MATH_ARGS_2_FMT                    "Очікується 2 аргументи, отримано %d"
#define K_S_LUA_MATH_ARGS_3_FMT                    "Очікується 3 аргументи, отримано %d"
#define K_S_LUA_MATH_ARGS_4_FMT                    "Очікується 4 аргументи, отримано %d"
#define K_S_LUA_MATH_ARGS_5_FMT                    "Очікується 5 аргументів, отримано %d"
#define K_S_LUA_MATH_ARG_MUST_BE_TABLE             "Аргумент має бути таблицею"
#define K_S_LUA_MATH_TABLE_CANT_BE_EMPTY           "Таблиця не може бути пустою"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_display.cpp ////////////////////////////////////////////////////////////////////
#define K_S_LUA_DISPLAY_UNKNOWN_FONT_FMT           "Невідомий шрифт - %s"
#define K_S_LUA_DISPLAY_INVALID_IMAGE              "Некоректне зображення"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_crypto.cpp /////////////////////////////////////////////////////////////////////
#define K_S_LUA_CRYPTO_ARGS_1_FMT                  "Очікується 1 аргумент, отримано %d"
#define K_S_LUA_CRYPTO_ARGS_2_FMT                  "Очікується 2 аргументи, отримано %d"
#define K_S_LUA_CRYPTO_KEY_SIZE_FMT                "Ключ має бути 16, 24 або 32 байти, отримано %d"
#define K_S_LUA_CRYPTO_ALLOC_ERROR                 "Не вдалося виділити пам'ять"
#define K_S_LUA_CRYPTO_AES_INIT_ERROR_FMT          "Помилка ініціалізації AES: %d"
#define K_S_LUA_CRYPTO_AES_ENCRYPT_ERROR_FMT       "Помилка шифрування AES: %d"
#define K_S_LUA_CRYPTO_AES_DECRYPT_ERROR_FMT       "Помилка дешифрування AES: %d"
#define K_S_LUA_CRYPTO_INVALID_DATA_FORMAT         "Невірний формат зашифрованих даних"
#define K_S_LUA_CRYPTO_INVALID_HEX_STRING          "Невірний hex-рядок"
#define K_S_LUA_CRYPTO_INVALID_DATA_SIZE           "Невірний розмір зашифрованих даних"
#define K_S_LUA_CRYPTO_INVALID_KEY_OR_DATA         "Невірний ключ або пошкоджені дані"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/partmanager/partmanager.cpp ///////////////////////////////////////////////////////////////////
#define K_S_PART_MGR_OPTIONS                       "Опції"
#define K_S_PART_MGR_BACKUPS                       "Резервні копії"
#define K_S_PART_MGR_OPT_BACKUP                    "Резервна копія"
#define K_S_PART_MGR_OPT_RESTORE                   "Відновити"
#define K_S_PART_MGR_OPT_DESELECT                  "Зняти вибір"
#define K_S_PART_MGR_OPT_DESELECT_ALL              "Зняти обране"
#define K_S_PART_MGR_OPT_SELECT                    "Обрати"
#define K_S_PART_MGR_OPT_SELECT_ALL                "Обрати все"
#define K_S_PART_MGR_ENTER_BACKUP_NAME             "Введіть назву резервної копії:"
#define K_S_PART_MGR_BACKUP_CAVEATS                "Ця команда зробить резервні копії обраних розділів:\n" 
#define K_S_PART_MGR_PART_RUNNING_FMT              "Розділ %s використовується. Пропуск..."

#define K_S_PART_MGR_INTERRUPT_CONFIRM             "Чи бажаєте ви перервати операцію?"
#define K_S_PART_MGR_SELECTED_ENTRIES_FMT          "Обрано %d розділ(ів)" 
// Keira update //////////////////////////////////////////////////////////////////////////////////////
#define K_S_LAUNCHER_KEIRA_UPDATE           "Оновити Keira"
#define K_S_KEIRA_UPDATE                    "Оновлення Keira"
#define K_S_KEIRA_UPDATE_CHECKING           "Перевірка оновлень..."
#define K_S_KEIRA_UPDATE_FETCH_FAILED       "Не вдалося отримати інформацію про оновлення"
#define K_S_KEIRA_UPDATE_PARSE_FAILED       "Некоректна інформація про оновлення"
#define K_S_KEIRA_UPDATE_NO_VERSIONS        "Немає доступних прошивок"
#define K_S_KEIRA_UPDATE_CURRENT            "поточна"
#define K_S_KEIRA_UPDATE_LATEST             "остання"
#define K_S_KEIRA_UPDATE_PRERELEASE         "пре"
#define K_S_KEIRA_UPDATE_CONFIRM_FMT        "Встановити v%s?\n\nПоточна: v%s\nМова: %s\nРозмір: %s\nДата: %s\n\nSTART - продовжити\nB - скасувати"
#define K_S_KEIRA_UPDATE_DOWNLOADING_FMT    "Встановлення v%s...\n\nB - скасувати"
#define K_S_KEIRA_UPDATE_ERROR_FMT          "Помилка оновлення\n\n%s"
#define K_S_KEIRA_UPDATE_SUCCESS            "Оновлення встановлено!\n\nСистему буде перезавантажено."
// Web access (pairing browsers with the web API)
#define K_S_WEB_PAIR_TOAST                  "Браузер просить доступ"
#define K_S_WEB_ACCESS                      "Веб-доступ"
#define K_S_WEB_ACCESS_OFF                  "Веб вимкнено\n\nA - увімкнути\nB - назад"
#define K_S_WEB_ACCESS_NO_NETWORK           "Немає WiFi"
#define K_S_WEB_ACCESS_WAITING              "Відкрийте в браузері:"
#define K_S_WEB_ACCESS_IDLE                 "Чекаю на запит з браузера"
#define K_S_WEB_ACCESS_CLIENTS_FMT          "Підключено браузерів: %d"
#define K_S_WEB_ACCESS_LOCKED_SHORT         "Пауза: забагато спроб"
#define K_S_WEB_ACCESS_ENTER_COMBO          "Натисніть комбінацію з браузера:"
#define K_S_WEB_ACCESS_HINT_IDLE            "START - браузери    B - назад"
#define K_S_WEB_ACCESS_HINT_DENY            "SELECT - відхилити"
#define K_S_WEB_ACCESS_PAIRED_FMT           "Підключено: %s"
#define K_S_WEB_ACCESS_WRONG                "Невірна комбінація"
#define K_S_WEB_ACCESS_LOCKED               "Забагато спроб, зачекайте хвилину"
#define K_S_WEB_ACCESS_FULL                 "Забагато браузерів, видаліть один"
#define K_S_WEB_ACCESS_DENIED               "Запити відхилено"
#define K_S_WEB_ACCESS_CLIENTS              "Підключені браузери"
#define K_S_WEB_ACCESS_NO_CLIENTS           "Ще жоден браузер\nне підключено"
#define K_S_WEB_ACCESS_BROWSERS             "Браузери"
#define K_S_WEB_ACCESS_FORGET_ALL           "Забути всі"
#define K_S_WEB_ACCESS_FORGET_FMT           "Забути\n%s?\n\nSTART - так\nB - ні"
#define K_S_WEB_ACCESS_FORGET_ALL_CONFIRM   "Забути всі\nбраузери?\n\nSTART - так\nB - ні"
#define K_S_WEB_DEV_MODE                    "Режим розробника"
///////////////////////////////////////////////////////////////////////////////////////////////////////
// clang-format on
