---@meta

---@class MagOptions
---@field sda integer|nil пін SDA (за замовчуванням - з налаштувань модуля ``gyro_magnet``)
---@field scl integer|nil пін SCL (за замовчуванням - з налаштувань модуля ``gyro_magnet``)
---@field address integer|nil I2C-адреса TMAG5273 (за замовчуванням ``0x35``)
---@field range string|nil ``"low"`` (за замовчуванням: ±40 мТл у варіанті A1, ±133 мТл у A2) або ``"high"`` (±80 / ±266 мТл)
---@field averaging integer|nil усереднення 0-5: 1x, 2x, 4x, 8x, 16x, 32x (за замовчуванням ``5``)

---@class MagReading
---@field x number індукція по осі X, мкТл (зі зміщенням)
---@field y number індукція по осі Y, мкТл (зі зміщенням)
---@field z number індукція по осі Z, мкТл (зі зміщенням)

---@class mag
mag = {}

---Створює магнітометр TMAG5273 модуля 006 GYRO MAGNET.
---
---@param options MagOptions|nil параметри (усі необов'язкові)
---@return MagSensor|nil sensor об'єкт магнітометра або ``nil``, якщо датчик не знайдено
---@return string|nil error текст помилки
---@usage
--- local sensor = assert(mag.new())
--- print(sensor:heading())
function mag.new(options) end

---@class MagSensor
MagSensor = {}

---Читає вимірювання по трьох осях. Під час калібрування оновлює зміщення.
---
---@return MagReading|nil reading вимірювання або ``nil``, якщо датчик не відповів
function MagSensor:read() end

---Повертає курс у градусах (0-360) у площині X/Y. Тримайте Лілку горизонтально.
---
---@return number|nil heading курс у градусах або ``nil``, якщо датчик не відповів
function MagSensor:heading() end

---Повертає температуру датчика.
---
---@return number temperature температура, °C
function MagSensor:temperature() end

---Задає зміщення (hard-iron), яке віднімається від кожного вимірювання, і зупиняє калібрування.
---
---@param x number зміщення по осі X, мкТл
---@param y number зміщення по осі Y, мкТл
---@param z number зміщення по осі Z, мкТл
function MagSensor:set_offset(x, y, z) end

---Повертає поточне зміщення.
---
---@return number x зміщення по осі X, мкТл
---@return number y зміщення по осі Y, мкТл
---@return number z зміщення по осі Z, мкТл
function MagSensor:get_offset() end

---Починає калібрування: доки воно триває, кожне ``read()`` чи ``heading()`` запам'ятовує мінімум і
---максимум кожної осі й оновлює зміщення. Обертайте Лілку в усіх напрямках кілька секунд.
function MagSensor:start_calibration() end

---Завершує калібрування та повертає отримане зміщення. Його можна зберегти й потім передати в ``set_offset()``.
---
---@return number x зміщення по осі X, мкТл
---@return number y зміщення по осі Y, мкТл
---@return number z зміщення по осі Z, мкТл
function MagSensor:stop_calibration() end

---Звільняє датчик і шину I2C. Після завершення скрипта це відбувається автоматично.
function MagSensor:close() end

return mag
