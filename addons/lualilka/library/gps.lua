---@meta

---@class GpsOptions
---@field baud integer|nil швидкість UART (за замовчуванням - з налаштувань модуля ``gps``, типово ``9600``)
---@field rx integer|nil пін, на який приходять дані модуля (TX модуля); за замовчуванням - з налаштувань модуля ``gps``
---@field tx integer|false|nil пін для команд модулю (RX модуля); ``false`` - лише прийом

---@class GpsFix
---@field valid boolean ``true``, якщо модуль визначив координати
---@field latitude number широта, градуси
---@field longitude number довгота, градуси
---@field altitude number висота над рівнем моря, м
---@field speed number швидкість, км/год
---@field course number курс руху, градуси
---@field satellites integer кількість супутників у розрахунку
---@field quality integer якість фіксації з NMEA GGA (``0`` - немає, ``1`` - GPS, ``2`` - DGPS ...)
---@field fix_type integer тип фіксації з NMEA GSA (``1`` - немає, ``2`` - 2D, ``3`` - 3D)
---@field hdop number горизонтальний фактор точності
---@field vdop number вертикальний фактор точності
---@field pdop number просторовий фактор точності
---@field year integer рік (UTC)
---@field month integer місяць (UTC)
---@field day integer день (UTC)
---@field hour integer година (UTC)
---@field minute integer хвилина (UTC)
---@field second integer секунда (UTC)
---@field millis integer мілісекунди (UTC)
---@field updates integer лічильник оновлень фіксації

---@class GpsSatellite
---@field system string система: ``"gps"``, ``"glonass"``, ``"galileo"``, ``"beidou"`` або ``"other"``
---@field prn integer номер супутника
---@field elevation integer кут над горизонтом, градуси
---@field azimuth integer азимут, градуси
---@field snr integer рівень сигналу, дБ

---@class gps
gps = {}

---Створює приймач модуля 005 GPS (u-blox NEO-M8N) на UART.
---
---@param options GpsOptions|nil параметри (усі необов'язкові)
---@return GpsReceiver|nil receiver об'єкт приймача або ``nil`` у разі помилки
---@return string|nil error текст помилки
---@usage
--- local receiver = assert(gps.new())
--- function lilka.update()
---     receiver:update()
---     local fix = receiver:fix()
---     if fix.valid then print(fix.latitude, fix.longitude) end
--- end
function gps.new(options) end

---@class GpsReceiver
GpsReceiver = {}

---Читає дані, що прийшли від модуля, і розбирає речення NMEA. Викликайте часто, наприклад у ``lilka.update``.
---
---@return integer count кількість нових речень NMEA
function GpsReceiver:update() end

---Повертає останню відому фіксацію.
---
---@return GpsFix fix фіксація (поле ``valid`` показує, чи визначено координати)
function GpsReceiver:fix() end

---Повертає супутники, які бачить модуль.
---
---@return GpsSatellite[] satellites список супутників
function GpsReceiver:satellites() end

---Повертає останнє отримане речення NMEA без ``$`` і кінця рядка.
---
---@return string sentence речення NMEA
function GpsReceiver:last_sentence() end

---Надсилає модулю довільні дані (наприклад, команду NMEA).
---
---@param data string дані
---@return boolean ok ``true``, якщо дані надіслано
function GpsReceiver:write(data) end

---Надсилає модулю команду UBX (протокол u-blox).
---
---@param class integer клас повідомлення
---@param id integer ідентифікатор повідомлення
---@param payload string|nil вміст повідомлення (до 65535 байтів)
---@return boolean ok ``true``, якщо команду надіслано
function GpsReceiver:send_ubx(class, id, payload) end

---Звільняє UART і контакти. Після завершення скрипта це відбувається автоматично.
function GpsReceiver:close() end

return gps
