#pragma once
///////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Keira OS Header file
//
///////////////////////////////////////////////////////////////////////////////////////////////////////
// GUIDELINE: Keira all strings used in messages, or somehow written to serial, should be defined here

// clang-format off

// Multi purpose strings  /////////////////////////////////////////////////////////////////////////////
#define K_S_CURRENT_LANGUAGE_SHORT      "en"
#define K_S_CURRENT_LANGUAGE_FULL       "English"

#define K_S_ARE_YOU_SURE                "Are you sure?"
#define K_S_ERROR                       "Error"
#define K_S_ATTENTION                   "Attention"
#define K_S_SUCCESS                     "Success"
#define K_S_PLEASE_STANDBY              "Please standby..."
#define K_S_LILKA_V2_OR_HIGHER_REQUIRED "This program requires Lilka V2 or above"
#define K_S_FEATURE_IN_DEVELOPMENT      "This feature is in development"
#define K_S_CANT_OPEN_DIR_FMT           "Can't open dir %s"
#define K_S_CANT_OPEN_FILE_FMT          "Can't open file %s"
#define K_S_CANT_CREATE_DIR_FMT         "Can't create dir %s"
#define K_S_CANT_REMOVE_FILE_FMT        "Can't remove file %s"
#define K_S_DIR_EMPTY_FMT               "Directory %s empty"

#define K_S_MENU_BACK                   "<< Back"

#define K_S_PASSWORD                    "Password"
#define K_S_USER                        "User"

#define K_S_SETTINGS                    "Settings"
#define K_S_ON                          "ON"
#define K_S_OFF                         "OFF"
#define K_S_STATUS                      "Status"

#define K_S_SERVICES                    "Services"
#define K_S_FTP                         "FTP"
#define K_S_WEB                         "Web"
#define K_S_TELNET                      "Telnet"
#define K_S_MDNS                        "mDNS"
#define K_S_LAUNCHER_MDNS               K_S_MDNS
#define K_S_LAUNCHER_MDNS_HOSTNAME      "Hostname"
#define K_S_LAUNCHER_MDNS_ENTER_HOSTNAME "Enter hostname:"
#define K_S_LAUNCHER_AUTORUN            "Autorun"
#define K_S_CHANGE_ON_NEXT_BOOT         "Changes would apply on next boot"
#define K_S_OS_NAME                     "Keira OS"
#define K_S_OS_DESCRIPTION              "by Андерсон & friends"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// service.cpp  ///////////////////////////////////////////////////////////////////////////////////////
#define K_S_SERVICE_STARTUP_FMT "Starting service %s"
#define K_S_SERVICE_DIE_FMT     "Service %s died"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/imageviewer.cpp ///////////////////////////////////////////////////////////////////////////////
#define K_S_IMAGEVIEWER_NAME      "Image Viewer"
#define K_S_IMAGEVIEWER_CANT_OPEN "Can't open image"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/launcher.cpp //////////////////////////////////////////////////////////////////////////////////
#define K_S_LAUNCHER_MAIN_MENU         "Main menu"
#define K_S_LAUNCHER_HOME_HINT         "Press A for menu"
#define K_S_LAUNCHER_APPS              "Applications"
#define K_S_LAUNCHER_DEMOS             "Demo"
#define K_S_LAUNCHER_LINES             "Lines"
#define K_S_LAUNCHER_DISK              "Disk"
#define K_S_LAUNCHER_TRANSFORM         "Transform"
#define K_S_LAUNCHER_BALL              "Ball"
#define K_S_LAUNCHER_CUBE              "Cube"
#define K_S_LAUNCHER_EPILEPSY          "Epilepsy"
#define K_S_LAUNCHER_PET_PET           "PetPet"
#define K_S_LAUNCHER_TESTS             "Tests"
#define K_S_LAUNCHER_KEYBOARD          "Keyboard"
#define K_S_LAUNCHER_SPI_TEST          "Test SPI"
#define K_S_LAUNCHER_I2C_SCANNER       "I2C-scan"
#define K_S_LAUNCHER_GPIO_MANAGER      "GPIO-manager"
#define K_S_LAUNCHER_COMBO             "Combo" // wtf?
#define K_S_LAUNCHER_CALLBACK_TEST     "CallbackTest"
#define K_S_LAUNCHER_LILCATALOG        "LilCatalogue"
#define K_S_LAUNCHER_LILTRACKER        "LilTracker"
#define K_S_LAUNCHER_LETRIS            "Letris"
#define K_S_LAUNCHER_TAMAGOTCHI        "Tamagotchi"
#define K_S_LAUNCHER_WEATHER           "Weather"
#define K_S_LAUNCHER_PASTEBIN          "Pastebin"
#define K_S_LAUNCHER_FMANAGER          "File Manager"
#define K_S_LAUNCHER_DEV_MENU          "Development"
#define K_S_LAUNCHER_LIVE_LUA          "Live Lua" // Lua live?
#define K_S_LAUNCHER_LUA_REPL          "Lua REPL"
#define K_S_LAUNCHER_WIFI              "WiFi"
#define K_S_LAUNCHER_WIFI_ADAPTER      "WiFi"
#define K_S_LAUNCHER_WIFI_NETWORKS     "WiFi Networks"
#define K_S_LAUNCHER_WIFI_TX_POWER     "WiFi Power"
#define K_S_LAUNCHER_SD                "SD"
#define K_S_LAUNCHER_SD_FORMAT         "Format SD"
#define K_S_LAUNCHER_SD_SPEED          "SD card frequency"
#define K_S_LAUNCHER_DISPLAY           "Display"
#define K_S_LAUNCHER_DISPLAY_SPEED     "Display frequency"
#define K_S_LAUNCHER_DISPLAY_SPI_MODE  "Display SPI mode"
#define K_S_LAUNCHER_SOUND             "Sound"
#define K_S_LAUNCHER_SERVICES          K_S_SERVICES
#define K_S_LAUNCHER_WEB               K_S_WEB
#define K_S_LAUNCHER_TELNET            K_S_TELNET
#define K_S_LAUNCHER_FTP               K_S_FTP
#define K_S_LAUNCHER_FTP_USER          K_S_USER
#define K_S_LAUNCHER_FTP_PASSWORD      K_S_PASSWORD
#define K_S_LAUNCHER_FTP_IP            "IP"
#define K_S_LAUNCHER_STATUSBAR         "Statusbar"
#define K_S_LAUNCHER_CLOCK             "Clock"
#define K_S_LAUNCHER_CLOCK_0           "None"
#define K_S_LAUNCHER_CLOCK_1           "HH:MM:SS"
#define K_S_LAUNCHER_CLOCK_2           "HH:MM"
#define K_S_LAUNCHER_CLOCK_3           "*HH:MM"
#define K_S_LAUNCHER_MEM               "Memory"
#define K_S_LAUNCHER_MEM_0             "None"
#define K_S_LAUNCHER_MEM_1             "Icon"
#define K_S_LAUNCHER_MEM_2             "Text"
#define K_S_LAUNCHER_NETWORK           K_S_LAUNCHER_WIFI
#define K_S_LAUNCHER_NETWORK_0         "None"
#define K_S_LAUNCHER_NETWORK_1         "Icon"
#define K_S_LAUNCHER_BATTERY           "Battery"
#define K_S_LAUNCHER_BATTERY_0         "None"
#define K_S_LAUNCHER_BATTERY_1         "Icon + Text"
#define K_S_LAUNCHER_BATTERY_2         "Icon"
#define K_S_LAUNCHER_BATTERY_3         "Text"
#define K_S_LAUNCHER_BATTERY_4         "Volts"
#define K_S_LAUNCHER_BATTERY_INFO      "Battery info"
#define K_S_LAUNCHER_BATTERY_INFO_FMT  "Status: %s\nLevel: %s\nVoltage: %s"
#define K_S_LAUNCHER_BATTERY_STATUS_NOT_PRESENT "Not present"
#define K_S_LAUNCHER_BATTERY_STATUS_DISCHARGING "Discharging"
#define K_S_LAUNCHER_BATTERY_STATUS_CHARGING    "Charging"
#define K_S_LAUNCHER_BATTERY_STATUS_FULL        "Full"
#define K_S_LAUNCHER_BATTERY_R_TOP     "Top resistor (kOhm)"
#define K_S_LAUNCHER_BATTERY_R_BOTTOM  "Bottom res. (kOhm)"
#define K_S_LAUNCHER_BATTERY_ENTER_R_TOP    "Top resistor (kOhm):"
#define K_S_LAUNCHER_BATTERY_ENTER_R_BOTTOM "Bottom resistor (kOhm):"
#define K_S_LAUNCHER_BATTERY_INVALID_RESISTOR "Invalid value (must be > 0)"
#define K_S_LAUNCHER_BATTERY_CONFIRM_RESISTOR_FMT "Set resistor to %u kOhm?"
#define K_S_LAUNCHER_BATTERY_MIN_VOLTAGE "Min voltage (V)"
#define K_S_LAUNCHER_BATTERY_MAX_VOLTAGE "Max voltage (V)"
#define K_S_LAUNCHER_BATTERY_ENTER_MIN_VOLTAGE "Min voltage (V):"
#define K_S_LAUNCHER_BATTERY_ENTER_MAX_VOLTAGE "Max voltage (V):"
#define K_S_LAUNCHER_BATTERY_INVALID_VOLTAGE "Invalid voltage"
#define K_S_LAUNCHER_BATTERY_CONFIRM_VOLTAGE_FMT "Set voltage to %.2f V?"

#define K_S_LAUNCHER_MULTIBOOT         "MultiBoot"
#define K_S_LAUNCHER_MULTIBOOT_OTA    "Load OTA firmware"

#define K_S_LAUNCHER_ABOUT_SYSTEM      "About system"
#define K_S_LAUNCHER_ABOUT             "About"
#define K_S_LAUNCHER_FIRMWARE_VERSION  "Firmware version"
#define K_S_LAUNCHER_EASTER_EGG        "Surprise!"
#define K_S_LAUNCHER_ABOUT_FMT         "Keira: %s\nSDK: %s\nESP-IDF: %s\n\n"
#define K_S_LAUNCHER_VERSION_FMT       "Keira: %s\nSDK: %s\nESP-IDF: %s"
#define K_S_LAUNCHER_DEVICE_INFO       "About device"
#define K_S_LAUNCHER_DEVICE_INFO_FMT   "Device: %s\nChip: %s\nRevision: %d\nFrequency: %d Mhz\nCores: %d\nIP: %s"
#define K_S_PARTITION_TABLE            "Partition table"
#define K_S_LAUNCHER_FACTORY_RESET     "Factory reset"
#define K_S_LAUNCHER_REBOOT            "Reboot"

#define K_S_LAUNCHER_FACTORY_RESET_DISCLAIMER_ALERT "ATTENTION: This will erase all settings!\n\nProceed?\n\nSTART - continue\nA - exit"

#define K_S_LAUNCHER_FACTORY_RESET_SUCCESS_ALERT    "Factory reset complete!\n\nSystem will reboot."

#define K_S_LAUNCHER_SELECT_TX_POWER   "Set power"

#define K_S_LAUNCHER_ENABLE_WIFI_FIRST "Enable WiFi first"

#define K_S_LAUNCHER_PARTITION_FMT "Address: 0x%s\nSize: 0x%s"

#define K_S_LAUNCHER_FORMAT        "Formating"

#define K_S_LAUNCHER_FORMAT_DISCLAIMER_ALERT    "ATTENTION: It would remove all data on SD card!\n\nProceed?\n\nSTART - continue\nA - exit"

#define K_S_LAUNCHER_PLEASE_STANDBY K_S_PLEASE_STANDBY

#define K_S_LAUNCHER_FORMAT_ERROR_ALERT "Can't format SD card.\n\nSystem would reboot."

#define K_S_LAUNCHER_FORMAT_SUCCESS_ALLERT  "SD card format success!\n\nSystem would reboot."
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/wifi_config.cpp ///////////////////////////////////////////////////////////////////////////////
#define K_S_WIFI_CONFIG_SCANING_NETWORKS    "Scanning WiFi networks..."
#define K_S_WIFI_CONFIG_SCAN_ERROR_CODE_FMT "Can't scan networks, error code: %d"
#define K_S_WIFI_CONFIG_NETWORKS            "Networks"

#define K_S_WIFI_CONFIG_ABOUT_NETWORK_FMT   "Channel: %d\nSignal strength: %ddb\nMAC: %s\nSecurity: %s"

#define K_S_WIFI_CONFIG_CONNECTING_TO_OPEN_INSECURE_NETWORK_FMT    "You are connecting to insecure network %s\n\nA - continue\nB - select another network"

#define K_S_WIFI_CONFIG_ENTER_PASSWORD              "Enter password:"
#define K_S_WIFI_CONFIG_CONNECTING                  "Connecting..."
#define K_S_WIFI_CONFIG_CONNECTED_TO_NETWORK_FMT    "Connected to %s"
#define K_S_WIFI_CONFIG_CANT_CONNECT_TO_NETWORK_FMT "Can't connect to %s"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/demos/scan_i2c.cpp ////////////////////////////////////////////////////////////////////////////
#define K_S_I2C_INIT_ABOUT            "I2C init: SDA=%d, SCL=%d"
#define K_S_I2C_SCANNER_SCAN_START    "Starting I2C scan..."
#define K_S_I2C_SCANNER_SCAN_DONE     "I2C scan done."
#define K_S_I2C_SCANNER_DEVICES_FOUND "Found %d devices."
#define K_S_I2C_SCANNER_SDA           "SDA"
#define K_S_I2C_SCANNER_SCL           "SCL"
#define K_S_I2C_SCANNER_FREQUENCY     "Frequency"
#define K_S_I2C_SCANNER_SCAN          "Scan"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/demos/transform.cpp ///////////////////////////////////////////////////////////////////////////
#define K_S_TRANSFORM_CANT_LOAD_FACE     "Can't load face.bmp from SD card." // FACEPALM.BMP
#define K_S_TRANFORM_DRAWING_FACE_AT_FMT "Drawing face at %d, %d"

///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/fmanager.cpp/.h ///////////////////////////////////////////////////////////////////////////////
#define K_S_FMANAGER_COPYING                       "Copying..."
#define K_S_FMANAGER_MD5_CALC                      "Computing МD5"
#define K_S_FMANAGER_LOADING                       "Loading"
#define K_S_FMANAGER_ENTER_NEW_FOLDER_NAME         "Enter new folder name"
#define K_S_FMANAGER_ENTER_NEW_NAME                "Enter new name"
#define K_S_FMANAGER_OPTIONS                       "Options"
#define K_S_FMANAGER_OPEN                          "Open"
#define K_S_FMANAGER_OPEN_WITH                     "Open with"
#define K_S_FMANAGER_CREATE_FOLDER                 "Make directory"
#define K_S_FMANAGER_RENAME                        "Rename"
#define K_S_FMANAGER_DELETE                        "Delete"
#define K_S_FMANAGER_INFO_ABOUT_FILE               "Information"
#define K_S_FMANAGER_SELECT_APP                    "Select app"
#define K_S_FMANAGER_FILE_MANAGER                  "File Manager"
#define K_S_FMANAGER_NES_EMULATOR                  "NES Emulator"
#define K_S_FMANAGER_FIRMWARE_LOADER               "Flash loader"
#define K_S_FMANAGER_LUA                           "Lua"
#define K_S_FMANAGER_LILTRACKER                    K_S_LAUNCHER_LILTRACKER
#define K_S_FMANAGER_MAD_PLAYER                    "MadPlayer"
#define K_S_FMANAGER_IMAGE_VIEWER                  K_S_IMAGEVIEWER_NAME
#define K_S_FMANAGER_ACTIONS_ON_SELECTED           "Actions on selected"
#define K_S_FMANAGER_COPY_SELECTED                 "Copy selected"
#define K_S_FMANAGER_MOVE_SELECTED                 "Move selected"
#define K_S_FMANAGER_DELETE_SELECTED               "Delete selected"
#define K_S_FMANAGER_CLEAR_SELECTION               "Clear selection"
#define K_S_FMANAGER_CALC_INTERRUPTED              "Not computed"
#define K_S_FMANAGER_ARE_YOU_SURE_ALERT            K_S_ARE_YOU_SURE

#define K_S_FMANAGER_THIS_OP_WOULD_DELETE_FILE_FMT          "This operation would delete file\n %s\nProceed: START\nExit: B"
#define K_S_FMANAGER_THIS_OP_WOULD_DELETE_COUNT_FILES_FMT   "This operation would delete %d file(s)\nProceed: START\nExit: B"
#define K_S_FMANAGER_SELECTED_ENTRIES_EXIT_FMT              "Selected %d files\nConfirm exit: START\nReturn: B"
#define K_S_FMANAGER_ABOUT_DIR_FMT                          "Type: directory\nPath: %s"

#define K_S_FMANAGER_ABOUT_FILE_FMT                 "Type: file\nSize: %s\nMD5: %s\n"
// TODO: MOVE MULTIBOOT TO SEPARATE APP
#define K_S_FMANAGER_MULTIBOOT_ABOUT_FMT            "%s\n\nSize: %s"

#define K_S_FMANAGER_MULTIBOOT_STARTING             "Starting..."
#define K_S_FMANAGER_MULTIBOOT_ERROR_FMT            "Stage: %d\nCode: %d"
#define K_S_FMANAGER_SORTING                        "Sorting..."
#define K_S_FMANAGER_ALMOST_DONE                    "Almost ready..."
#define K_S_FMANAGER_THIS_OP_WOULD_DELETE_FILE      "This operation would delete file\n"
#define K_S_FMANAGER_NOT_ENOUGH_MEMORY_TO_FINISH_OP "Not enough memory to finish operation"
#define K_S_FMANAGER_SELECTED_FILES_FMT             "Selected %d file(s)"
#define K_S_FMANAGER_CANT_DO_OP                     "Can't finish operation"
#define K_S_FMANAGER_FILE_ADDED_TO_BUFFER_EXCHANGE  "File added to buffer exchange"
///////////////////////////////////////////////////////////////////////////////////////////////////////
// apps/liltracker/liltracker.cpp ////////////////////////////////////////////
#define K_S_LILTRACKER_SAVE_TRACK             "Save track"
#define K_S_LILTRACKER_OPEN_TRACK             "Open track"
#define K_S_LILTRACKER_CREATE_NEW_TRACK       "++ Create new"
#define K_S_LILTRACKER_ENTER_FILENAME         "Enter filename"
#define K_S_LILTRACKER_FILENAME_CANT_BE_EMPTY "Filename can't be empty"
#define K_S_LILTRACKER_CLEAR_TRACK_DATA       "Clear all track data?\n[START]Yes\n[B]No"
#define K_S_LILTRACKER_OPEN                   "Open"
#define K_S_LILTRACKER_SAVE                   "Save"
#define K_S_LILTRACKER_RESET                  "Reset"

///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lilcatalog/lilcatalog.cpp /////////////////////////////////////////////////////////////////////
#define K_S_LILCATALOG_APP                           "LilCatalogue"

#define K_S_LILCATALOG_APPS                          "Apps"
#define K_S_LILCATALOG_MODS                          "Mods"
#define K_S_LILCATALOG_WALLPAPERS                    "Wallpapers"
#define K_S_LILCATALOG_STOP                          "Exit"
#define K_S_LILCATALOG_BACK                          "Back"
#define K_S_LILCATALOG_EMPTY                         ""

#define K_S_LILCATALOG_START                         "Run"
#define K_S_LILCATALOG_INSTALL                       "Install"
#define K_S_LILCATALOG_REMOVE                        "Delete"
#define K_S_LILCATALOG_UPDATE                        "Update"
#define K_S_LILCATALOG_UPDATES                       "Updates"
#define K_S_LILCATALOG_CHECKING_UPDATES              "Checking for updates..."
#define K_S_LILCATALOG_NO_UPDATES                    "Everything is up to date"
#define K_S_LILCATALOG_UPDATE_ALL_FMT                "Update all (%d)"
#define K_S_LILCATALOG_SET_WALLPAPER                 "Set as wallpaper"
#define K_S_LILCATALOG_WALLPAPER_SET                 "Wallpaper set"
#define K_S_LILCATALOG_SOURCE                        "Source"
#define K_S_LILCATALOG_ENTRY_DESCRIPTION             "Description"
#define K_S_LILCATALOG_LOADING                       "Downloading"
#define K_S_LILCATALOG_LOADING_CATALOG               "Loading catalog..."
#define K_S_LILCATALOG_STARTING                      "Starting..."
#define K_S_LILCATALOG_ENTRY_DESCRIPTION_NAME        "Name: "
#define K_S_LILCATALOG_ENTRY_DESCRIPTION_AUTHOR      "Author: "
#define K_S_LILCATALOG_ENTRY_DESCRIPTION_DESCRIPTION "Description: "
#define K_S_LILCATALOG_ENTRY_DESCRIPTION_FILE        "File: "

#define K_S_LILCATALOG_NEXT_PAGE                     ">> Next page"
#define K_S_LILCATALOG_PREV_PAGE                     "<< Previous page"
#define K_S_LILCATALOG_SIZE                          "Size:"
#define K_S_LILCATALOG_FILE_LOADING                  "Downloading file..."
#define K_S_LILCATALOG_FILE_LOADING_COMPLETE         "File downloaded and saved"

#define K_S_LILCATALOG_ARCHIVE_NOTICE                "Archives need to be extracted manually"
#define K_S_LILCATALOG_UNSUPPORTED_TYPE              "Unsupported file type"
#define K_S_LILCATALOG_CLEAR_CACHE                   "Clear cache"
#define K_S_LILCATALOG_CACHE_CLEARED                 "Cache cleared"
#define K_S_LILCATALOG_INSTALLED                     "Installed"
#define K_S_LILCATALOG_NO_INSTALLED                  "No installed apps"
#define K_S_LILCATALOG_NO_BINARY                     "This app has no downloadable files"
#define K_S_LILCATALOG_VIEW_SOURCE                   "View source"

#define K_S_LILCATALOG_ERROR_CREATE_FOLDER           "Error creating folder"
#define K_S_LILCATALOG_ERROR_LOAD_CATALOG            "Error loading catalog"
#define K_S_LILCATALOG_ERROR_FILE_OPEN               "Error opening file"
#define K_S_LILCATALOG_ERROR_CONNECTION              "Connection error:\n"
#define K_S_LILCATALOG_ERROR_DIRETORY_CREATE         "Error creating directory"
#define K_S_LILCATALOG_ERROR_STAGE1                  "Stage: 1\nCode: "
#define K_S_LILCATALOG_ERROR_STAGE2                  "Stage: 2\nCode: "
#define K_S_LILCATALOG_ERROR_STAGE3                  "Stage: 3\nCode: "
#define K_S_LILCATALOG_SD_NOTFOUND                   "SD card not found. Cannot continue"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/demos/letris.cpp //////////////////////////////////////////////////////////////////////////////
#define K_S_LETRIS_GAME_OVER      "Game over"
#define K_S_LETRIS_GAME_OVER_LONG "Game over!\nYou tried. :)"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/settings/sound.cpp /////////////////////////////////////////////////////////////////////
#define K_S_SETTINGS_SOUND                "Sound"
#define K_S_SETTINGS_SOUND_VOLUME         "Volume:"
#define K_S_SETTINGS_SOUND_STARTRUP       "Startup on Boot:"
#define K_S_SETTINGS_SOUND_BUZZER_STARTUP "Buzzer on Boot:"
#define K_S_SETTINGS_SOUND_SAVE           "<< Save"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// services/screenshot.cpp ////////////////////////////////////////////////////////////////////////////
#define K_S_SCREENSHOT_SAVED      "Screenshot saved"
#define K_S_SCREENSHOT_SAVE_ERROR "Screenshot save error"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// services/network.cpp ///////////////////////////////////////////////////////////////////////////////
#define K_S_NET_OFFLINE "WiFi connection lost"
#define K_S_NET_ONLINE  "WiFi connected"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/demos/combo.cpp ///////////////////////////////////////////////////////////////////////////////
#define K_S_COMBO_FOR_EXIT_HOLD            "To exit hold"
#define K_S_COMBO_HOLD_SELECT_FOR_TIME_FMT "[SELECT] for %d s"
#define K_S_COMBO_PRESS_START              "Press [START]"
#define K_S_COMBO_TO_CONTINUE              "to continue"
#define K_S_COMBO_PRESS                    "Press"
#define K_S_COMBO_HOLD_ANY                 "Hold any"
#define K_S_COMBO_BUTTON_FOR_ONE_SEC       "button for 1 s"
#define K_S_COMBO_PRESS_TOGETHER           "Press together"
#define K_S_COMBO_TIMEOUT_FMT              "Timeout %d ms"
#define K_S_COMBO_END                      "End!"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/weather/weather.cpp ///////////////////////////////////////////////////////////////////////////
#define K_S_WEATHER_CLEAR_SKY                     "Clear sky" // 0

#define K_S_WEATHER_MOSTLY_CLEAR                  "Mostly clear" // 1
#define K_S_WEATHER_PARTLY_CLOUDY                 "Partly Cloudy" // 2
#define K_S_WEATHER_OVERCAST                      "Overcast" //3

#define K_S_WEATHER_FOG                           "Fog" //45
#define K_S_WEATHER_FREEZING_FOG                  "Freezing fog" //48

#define K_S_WEATHER_LIGHT_DRIZZLE                 "Light drizzle" //51
#define K_S_WEATHER_DRIZZLE                       "Drizzle" //53
#define K_S_WEATHER_HEAVY_DRIZZLE                 "Heavy drizzle" //55

#define K_S_WEATHER_LIGHT_FREEZING_DRIZZLE        "Light freezing drizzle" //56
#define K_S_WEATHER_HEAVY_FREEZING_DRIZZLE        "Heavy freezing drizzle" //57

#define K_S_WEATHER_LIGHT_RAIN                    "Light rain" //61
#define K_S_WEATHER_RAIN                          "Rain" //63
#define K_S_WEATHER_HEAVY_RAIN                    "Heavy rain" // 65

#define K_S_WEATHER_LIGHT_FREEZING_RAIN           "Light freezing rain" // 66
#define K_S_WEATHER_HEAVY_FREEZING_RAIN           "Heavy freezing rain" //67

#define K_S_WEATHER_LIGHT_SNOW                    "Light snow" // 71
#define K_S_WEATHER_SNOW                          "Snow" // 73
#define K_S_WEATHER_HEAVY_SNOW                    "Heavy snow" // 75

#define K_S_WEATHER_SNOW_GRAINS                   "Snow grains" // 77

#define K_S_WEATHER_LIGHT_SHOWERS                 "Light showers" // 80
#define K_S_WEATHER_SHOWERS                       "Showers" // 81
#define K_S_WEATHER_HEAVY_SHOWERS                 "Heavy showers" // 82

#define K_S_WEATHER_RAIN_AND_SNOW                 "Rain and snow" // 85
#define K_S_WEATHER_HEAVY_RAIN_AND_SNOW           "Heavy rain and snow" // 86

#define K_S_WEATHER_THUNDERSTORM                  "Thunderstorm" // 95
#define K_S_WEATHER_THUNDERSTORM_WITH_HAIL        "Thunderstorm with hail" // 96
#define K_S_WEATHER_SEVERE_THUNDERSTORM_WITH_HAIL "Severe thunderstorm with hail" // 99

#define K_S_WEATHER_LOADING_DATA                  "Loading data..."
#define K_S_WEATHER_DATA_PATTERN_ERROR            "Data pattern error"
#define K_S_WEATHER_DATA_LOAD_ERROR_FMT           "Load data error:\nStatus code: %d"

#define K_S_WEATHER_LOCATION_NOT_SET              "Location isn't set"
#define K_S_WEATHER_SELECT_TO_SETUP               "[SELECT] - setup"
#define K_S_WEATHER_A_TO_EXIT                     "[A] - exit" // LOL WHY
#define K_S_WEATHER_TEMP_FMT                      "%.1f °C"
#define K_S_WEATHER_WIND_SPEED_FMT                "%.1f km/h"

#define K_S_WEATHER_LATITUDE                      "Latitude"
#define K_S_WEATHER_LATITUDE_S                    "latitude"
#define K_S_WEATHER_LONGITUDE                     "Longitude"
#define K_S_WEATHER_LONGITUDE_S                   "longitude"

#define K_S_WEATHER_INPUT                         "Input"

#define K_S_WEATHER_SAVE                          "Save"
#define K_S_WEATHER_CANCEL                        "Cancel"

///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/usbdrive/usbdrive.cpp /////////////////////////////////////////////////////////////////////////
#define K_S_USB_DRIVE_TITLE                       "USB Drive"
#define K_S_USB_DRIVE_EXPERIMENTAL_TITLE          "Warning"
#define K_S_USB_DRIVE_EXPERIMENTAL_WARNING        "Experimental feature.\nSerial will be disabled.\n\n[START] - OK  [A] - Cancel"
#define K_S_USB_DRIVE_INITIALIZING                "Initializing USB..."
#define K_S_USB_DRIVE_INIT_ERROR                  "USB initialization error"
#define K_S_USB_DRIVE_NO_SD                       "SD card not available"
#define K_S_USB_DRIVE_CONNECT_USB                 "Connect USB cable to PC"
#define K_S_USB_DRIVE_CONNECTED                   "Connected to PC"
#define K_S_USB_DRIVE_EJECTED                     "Safely ejected"
#define K_S_USB_DRIVE_PC_INSTRUCTION              "SD card is available on PC"
#define K_S_USB_DRIVE_SAFE_EJECT                  "Safely eject before exit"
#define K_S_USB_DRIVE_PRESS_A_TO_EXIT             "[A] - exit"
#define K_S_USB_DRIVE_DISCONNECTING               "Disconnecting..."
#define K_S_USB_DRIVE_REBOOT_REQUIRED             "Device will reboot..."
#define K_S_USB_DRIVE_NOT_EJECTED                 "Not safely ejected!"
#define K_S_USB_DRIVE_EJECT_WARNING               "Data may be corrupted"
#define K_S_USB_DRIVE_PRESS_START_CONTINUE        "[START] - continue"
#define K_S_USB_DRIVE_PRESS_B_CANCEL              "[B] - cancel"
#define K_S_LAUNCHER_USB_DRIVE                    "USB Drive"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/pastebin/pastebinApp.cpp //////////////////////////////////////////////////////////////////////
#define K_S_PASTEBIN_CODE                         "Code"
#define K_S_PASTEBIN_NAME                         "Name"
#define K_S_PASTEBIN_DOWNLOAD                     "Download"
#define K_S_PASTEBIN_ENTER_CODE                   "Enter code"
#define K_S_PASTEBIN_ENTER_NAME                   "Enter name"
#define K_S_PASTEBIN_ERROR_CREATE_DIR             "Error while creating directory occured"
#define K_S_PASTEBIN_ERROR_OPEN_FILE              "Error while opening file occured"
#define K_S_PASTEBIN_FILE_DOWNLOADED_FMT          "File downloaded to\n%s"
#define K_S_PASTEBIN_REQUEST_FAIL_FMT             "HTTP Error\n%s"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/luarunner.cpp /////////////////////////////////////////////////////////////////////////////
#define K_S_LUA_ERROR                             "Error: "
#define K_S_LUA_AWAIT_CODE_FROM_UART              "Awaiting code\nfrom UART...\n\nPress [A]\nto exit."
#define K_S_LUA_DOWNLOAD                          "Downloading..."
#define K_S_LUA_REPL_AWAIT_CODE_FROM_UART              "REPL:\nAwaiting code\nfrom UART...\n\nPress [A]\nto exit."
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_resources.cpp ////////////////////////////////////////////////////////////////////
#define K_S_LUA_RESOURCES_LOAD_IMAGE_ERROR_FMT    "Failed to load image %s"
#define K_S_LUA_RESOURCES_INVALID_IMAGE           "Invalid image"
#define K_S_LUA_RESOURCES_UNSUPPORTED_AUDIO_FMT   "Unsupported audio format: %s"
#define K_S_LUA_RESOURCES_OPEN_AUDIO_ERROR_FMT    "Failed to open audio file %s"
#define K_S_LUA_RESOURCES_EMPTY_AUDIO_FMT         "Audio file is empty: %s"
#define K_S_LUA_RESOURCES_NO_MEMORY_AUDIO_FMT     "Not enough memory for audio file %s (%d bytes)"
#define K_S_LUA_RESOURCES_READ_AUDIO_ERROR_FMT    "Failed to read audio file %s"
#define K_S_LUA_RESOURCES_READ_FILE_ERROR_FMT     "Failed to read file %s"
#define K_S_LUA_RESOURCES_WRITE_FILE_ERROR_FMT    "Failed to write file %s"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/tests/keyboard/keyboard.cpp //////////////////////////////////////////////////////////////////
#define K_S_KEYBOARD_ENTER_TEXT                    "Enter text: "
#define K_S_KEYBOARD_YOU_ENTERED                   "You entered:"
//////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_state.cpp //////////////////////////////////////////////////////////////////////
#define K_S_LUA_STATE_CANT_OVERWRITE_FMT           "Cannot overwrite state.%s"
#define K_S_LUA_STATE_SAVE_FROM_FILE_ONLY          "State save is only available when running from a file"
#define K_S_LUA_STATE_TABLE_UNDEFINED              "State table is not defined"
#define K_S_LUA_STATE_SAVE_ERROR_FMT               "Failed to save state to file %s"
#define K_S_LUA_STATE_RESET_FROM_FILE_ONLY         "State reset is only available when running from a file"
#define K_S_LUA_STATE_CLEAR_FROM_FILE_ONLY         "State clear is only available when running from a file"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_geometry.cpp ///////////////////////////////////////////////////////////////////
#define K_S_LUA_GEOMETRY_ARGS_8_FMT                "Expected 8 arguments, got %d"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_sdcard.cpp /////////////////////////////////////////////////////////////////////
#define K_S_LUA_SDCARD_NOT_FOUND                   "SD card not found"
#define K_S_LUA_SDCARD_SIZE_READ_ERROR             "Size read error"
#define K_S_LUA_SDCARD_SEEK_ERROR                  "Seek error"
#define K_S_LUA_SDCARD_READ_ERROR                  "Read error"
#define K_S_LUA_SDCARD_WRITE_ERROR                 "Write error"
#define K_S_LUA_SDCARD_READ_FILE_ERROR             "File read error"
#define K_S_LUA_SDCARD_REMOVE_ERROR_FMT            "Error removing file: %d"
#define K_S_LUA_SDCARD_RENAME_ERROR_FMT            "Error renaming file: %d"
#define K_S_LUA_SDCARD_DIR_EMPTY_OR_ERROR          "Directory is empty or read error occurred"
#define K_S_LUA_SDCARD_DIR_READ_ERROR              "Failed to read directory"
#define K_S_LUA_SDCARD_ARGS_1_FMT                  "Expected 1 argument, got %d"
#define K_S_LUA_SDCARD_ARGS_2_FMT                  "Expected 2 arguments, got %d"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_fs.cpp /////////////////////////////////////////////////////////////////////
#define K_S_LUA_FS_NOT_FOUND                   "SD card not found"
#define K_S_LUA_FS_SIZE_READ_ERROR             "Size read error"
#define K_S_LUA_FS_SEEK_ERROR                  "Seek error"
#define K_S_LUA_FS_READ_ERROR                  "Read error"
#define K_S_LUA_FS_WRITE_ERROR                 "Write error"
#define K_S_LUA_FS_READ_FILE_ERROR             "File read error"
#define K_S_LUA_FS_NOT_OPEN_ERROR              "File is not open or already closed"
#define K_S_LUA_FS_NEGATIVE_ARG                "must not be negative"
#define K_S_LUA_FS_REMOVE_ERROR_FMT            "Can't remove %s: %s"
#define K_S_LUA_FS_RENAME_ERROR_FMT            "Can't rename %s to %s: %s"
#define K_S_LUA_FS_DIR_READ_ERROR_FMT          "Can't read directory %s: %s"
#define K_S_LUA_FS_MKDIR_ERROR_FMT             "Can't create directory %s: %s"
#define K_S_LUA_FS_ARGS_1_FMT                  "Expected 1 argument, got %d"
#define K_S_LUA_FS_ARGS_2_FMT                  "Expected 2 arguments, got %d"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_audio.cpp //////////////////////////////////////////////////////////////////////
#define K_S_LUA_AUDIO_INVALID_RESOURCE             "Invalid audio resource"
#define K_S_LUA_AUDIO_UNSUPPORTED_FORMAT_FMT       "Unsupported audio format: %s"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_wifi.cpp ///////////////////////////////////////////////////////////////////////
#define K_S_LUA_WIFI_ARGS_1_FMT                    "Expected 1 argument, got %d"
#define K_S_LUA_WIFI_ARGS_2_FMT                    "Expected 2 arguments, got %d"
#define K_S_LUA_WIFI_ARGS_5_FMT                    "Expected 5 arguments, got %d"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_buzzer.cpp /////////////////////////////////////////////////////////////////////
#define K_S_LUA_BUZZER_ARGS_1_OR_2_FMT             "Expected 1 or 2 arguments, got %d"
#define K_S_LUA_BUZZER_ARGS_2_FMT                  "Expected 2 arguments, got %d"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_http.cpp ///////////////////////////////////////////////////////////////////////
#define K_S_LUA_HTTP_ARGS_1_FMT                    "Expected 1 argument, got %d"
#define K_S_LUA_HTTP_ARG_MUST_BE_TABLE             "Argument must be a table"
#define K_S_LUA_HTTP_CANT_OPEN_FILE_FMT            "Failed to open %s"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_math.cpp ///////////////////////////////////////////////////////////////////////
#define K_S_LUA_MATH_ARGS_0_1_2_FMT                "Expected 0, 1 or 2 arguments, got %d"
#define K_S_LUA_MATH_ARGS_1_FMT                    "Expected 1 argument, got %d"
#define K_S_LUA_MATH_ARGS_1_OR_2_FMT               "Expected 1 or 2 arguments, got %d"
#define K_S_LUA_MATH_ARGS_2_FMT                    "Expected 2 arguments, got %d"
#define K_S_LUA_MATH_ARGS_3_FMT                    "Expected 3 arguments, got %d"
#define K_S_LUA_MATH_ARGS_4_FMT                    "Expected 4 arguments, got %d"
#define K_S_LUA_MATH_ARGS_5_FMT                    "Expected 5 arguments, got %d"
#define K_S_LUA_MATH_ARG_MUST_BE_TABLE             "Argument must be a table"
#define K_S_LUA_MATH_TABLE_CANT_BE_EMPTY           "Table cannot be empty"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_display.cpp ////////////////////////////////////////////////////////////////////
#define K_S_LUA_DISPLAY_UNKNOWN_FONT_FMT           "Unknown font - %s"
#define K_S_LUA_DISPLAY_INVALID_IMAGE              "Invalid image"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/lua/lualilka_crypto.cpp /////////////////////////////////////////////////////////////////////
#define K_S_LUA_CRYPTO_ARGS_1_FMT                  "Expected 1 argument, got %d"
#define K_S_LUA_CRYPTO_ARGS_2_FMT                  "Expected 2 arguments, got %d"
#define K_S_LUA_CRYPTO_KEY_SIZE_FMT                "Key must be 16, 24 or 32 bytes, got %d"
#define K_S_LUA_CRYPTO_ALLOC_ERROR                 "Memory allocation failed"
#define K_S_LUA_CRYPTO_AES_INIT_ERROR_FMT          "AES initialization error: %d"
#define K_S_LUA_CRYPTO_AES_ENCRYPT_ERROR_FMT       "AES encryption error: %d"
#define K_S_LUA_CRYPTO_AES_DECRYPT_ERROR_FMT       "AES decryption error: %d"
#define K_S_LUA_CRYPTO_INVALID_DATA_FORMAT         "Invalid encrypted data format"
#define K_S_LUA_CRYPTO_INVALID_HEX_STRING          "Invalid hex string"
#define K_S_LUA_CRYPTO_INVALID_DATA_SIZE           "Invalid encrypted data size"
#define K_S_LUA_CRYPTO_INVALID_KEY_OR_DATA         "Invalid key or corrupted data"
///////////////////////////////////////////////////////////////////////////////////////////////////////

// apps/partmanager/partmanager.cpp ///////////////////////////////////////////////////////////////////
#define K_S_PART_MGR_OPTIONS                       "Options"
#define K_S_PART_MGR_BACKUPS                       "Backups"
#define K_S_PART_MGR_OPT_BACKUP                    "Backup"
#define K_S_PART_MGR_OPT_RESTORE                   "Restore"
#define K_S_PART_MGR_OPT_DESELECT                  "Deselect"
#define K_S_PART_MGR_OPT_DESELECT_ALL              "Deselect all"
#define K_S_PART_MGR_OPT_SELECT                    "Select"
#define K_S_PART_MGR_OPT_SELECT_ALL                "Select all"
#define K_S_PART_MGR_ENTER_BACKUP_NAME             "Enter backup name:"
#define K_S_PART_MGR_BACKUP_CAVEATS                "This command would flash these partitions:\n" 
#define K_S_PART_MGR_PART_RUNNING_FMT              "Partition %s is running. Skiping..."

#define K_S_PART_MGR_INTERRUPT_CONFIRM             "Do you want to interrupt that operation?"
#define K_S_PART_MGR_SELECTED_ENTRIES_FMT          "Selected %d entries" 
// Keira update //////////////////////////////////////////////////////////////////////////////////////
#define K_S_LAUNCHER_KEIRA_UPDATE           "Update Keira"
#define K_S_KEIRA_UPDATE                    "Keira update"
#define K_S_KEIRA_UPDATE_CHECKING           "Checking for updates..."
#define K_S_KEIRA_UPDATE_FETCH_FAILED       "Failed to fetch update info"
#define K_S_KEIRA_UPDATE_PARSE_FAILED       "Invalid update info"
#define K_S_KEIRA_UPDATE_NO_VERSIONS        "No firmware available"
#define K_S_KEIRA_UPDATE_CURRENT            "current"
#define K_S_KEIRA_UPDATE_LATEST             "latest"
#define K_S_KEIRA_UPDATE_PRERELEASE         "pre"
#define K_S_KEIRA_UPDATE_CONFIRM_FMT        "Install v%s?\n\nCurrent: v%s\nLanguage: %s\nSize: %s\nDate: %s\n\nSTART - continue\nB - exit"
#define K_S_KEIRA_UPDATE_DOWNLOADING_FMT    "Installing v%s...\n\nB - cancel"
#define K_S_KEIRA_UPDATE_ERROR_FMT          "Update failed\n\n%s"
#define K_S_KEIRA_UPDATE_SUCCESS            "Update installed!\n\nSystem will reboot."
// Web access (pairing browsers with the web API)
#define K_S_WEB_PAIR_TOAST                  "A browser asks for access"
#define K_S_WEB_ACCESS                      "Web access"
#define K_S_WEB_ACCESS_OFF                  "Web is off\n\nA - turn on\nB - back"
#define K_S_WEB_ACCESS_NO_NETWORK           "No WiFi"
#define K_S_WEB_ACCESS_WAITING              "Open in a browser:"
#define K_S_WEB_ACCESS_IDLE                 "Waiting for a browser"
#define K_S_WEB_ACCESS_CLIENTS_FMT          "Paired browsers: %d"
#define K_S_WEB_ACCESS_LOCKED_SHORT         "Paused: too many tries"
#define K_S_WEB_ACCESS_ENTER_COMBO          "Press the combo from the browser:"
#define K_S_WEB_ACCESS_HINT_IDLE            "START - browsers    B - back"
#define K_S_WEB_ACCESS_HINT_DENY            "SELECT - deny"
#define K_S_WEB_ACCESS_PAIRED_FMT           "Paired: %s"
#define K_S_WEB_ACCESS_WRONG                "Wrong combo"
#define K_S_WEB_ACCESS_LOCKED               "Too many tries, wait a minute"
#define K_S_WEB_ACCESS_FULL                 "Too many browsers, remove one"
#define K_S_WEB_ACCESS_DENIED               "Requests denied"
#define K_S_WEB_ACCESS_CLIENTS              "Paired browsers"
#define K_S_WEB_ACCESS_NO_CLIENTS           "No browsers\npaired yet"
#define K_S_WEB_ACCESS_BROWSERS             "Browsers"
#define K_S_WEB_ACCESS_FORGET_ALL           "Forget all"
#define K_S_WEB_ACCESS_FORGET_FMT           "Forget\n%s?\n\nSTART - yes\nB - no"
#define K_S_WEB_ACCESS_FORGET_ALL_CONFIRM   "Forget all\nbrowsers?\n\nSTART - yes\nB - no"
#define K_S_WEB_DEV_MODE                    "Developer mode"
///////////////////////////////////////////////////////////////////////////////////////////////////////
// clang-format on
