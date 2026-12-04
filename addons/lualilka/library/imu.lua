---@meta

---@class ImuOptions
---@field sda integer|nil пін SDA (за замовчуванням - з налаштувань модуля ``gyro_magnet``)
---@field scl integer|nil пін SCL (за замовчуванням - з налаштувань модуля ``gyro_magnet``)
---@field address integer|nil I2C-адреса BMI260; ``0`` або ``nil`` - знайти автоматично (``0x68`` або ``0x69``)
---@field config boolean|string|nil конфігурація датчика: ``true`` (за замовчуванням) - вбудована, ``false`` - не завантажувати, рядок - шлях до файлу (відносний шлях - від теки скрипта)
---@field accel_range integer|nil діапазон акселерометра, g: 2, 4, 8 або 16 (за замовчуванням ``8``)
---@field gyro_range integer|nil діапазон гіроскопа, °/с: 125, 250, 500, 1000 або 2000 (за замовчуванням ``2000``)
---@field accel_odr integer|nil частота акселерометра, Гц: 12 (12.5), 25, 50, 100, 200, 400, 800 або 1600 (за замовчуванням ``100``)
---@field gyro_odr integer|nil частота гіроскопа, Гц: 25 ... 3200 (за замовчуванням ``200``)

---@class ImuReading
---@field ax number прискорення по осі X, g
---@field ay number прискорення по осі Y, g
---@field az number прискорення по осі Z, g
---@field gx number кутова швидкість навколо осі X, °/с
---@field gy number кутова швидкість навколо осі Y, °/с
---@field gz number кутова швидкість навколо осі Z, °/с

---@class imu
imu = {}

---Створює акселерометр і гіроскоп BMI260 модуля 006 GYRO MAGNET.
---
---@param options ImuOptions|nil параметри (усі необов'язкові)
---@return ImuSensor|nil sensor об'єкт датчика або ``nil``, якщо датчик не знайдено
---@return string|nil error текст помилки
---@usage
--- local sensor = assert(imu.new())
--- local d = sensor:read()
--- if d then print(d.ax, d.ay, d.az) end
function imu.new(options) end

---@class ImuSensor
ImuSensor = {}

---Читає прискорення та кутову швидкість.
---
---@return ImuReading|nil reading вимірювання або ``nil``, якщо датчик не відповів
function ImuSensor:read() end

---Повертає температуру датчика.
---
---@return number temperature температура, °C
function ImuSensor:temperature() end

---Перевіряє, чи датчик прийняв завантажену конфігурацію (без неї частина функцій BMI260 недоступна).
---
---@return boolean initialized ``true``, якщо конфігурацію завантажено й прийнято
function ImuSensor:initialized() end

---Звільняє датчик і шину I2C. Після завершення скрипта це відбувається автоматично.
function ImuSensor:close() end

return imu
