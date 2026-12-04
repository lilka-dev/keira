---@meta

---@class Cc1101Options
---@field frequency number|nil частота, МГц: 300-348, 387-464 або 779-928 (за замовчуванням ``433.92``)
---@field modulation string|nil ``"gfsk"`` (за замовчуванням), ``"2fsk"``, ``"ask"``, ``"4fsk"`` або ``"msk"``
---@field rate integer|nil швидкість, бод: 600 ... 500000 (за замовчуванням ``38400``)
---@field deviation integer|nil девіація частоти для FSK, Гц (за замовчуванням ``20000``)
---@field bandwidth integer|nil ширина смуги прийому, Гц: 58000 ... 812000 (за замовчуванням ``100000``)
---@field power integer|nil потужність, дБм: -30 ... 10 (за замовчуванням ``0``)
---@field sync_word integer|nil слово синхронізації (за замовчуванням ``0xD391``)
---@field crc boolean|nil додавати CRC до пакетів (за замовчуванням ``true``)

---@class Cc1101Packet
---@field data string вміст пакета
---@field rssi number рівень сигналу, дБм
---@field lqi integer якість зв'язку (менше - краще)
---@field crc_ok boolean ``true``, якщо CRC збігається

---@class cc1101
cc1101 = {}

---Створює радіо CC1101 модуля 004 RF на шині SPI2. Контакти беруться з секції ``rf`` налаштувань Лілки.
---
---@param options Cc1101Options|nil параметри (усі необов'язкові)
---@return Cc1101Radio|nil radio об'єкт радіо або ``nil``, якщо модуль не знайдено
---@return string|nil error текст помилки
---@usage
--- local radio = assert(cc1101.new({frequency = 433.92}))
--- radio:send("Привіт!")
--- local packet = radio:receive()
--- if packet then print(packet.data, packet.rssi) end
function cc1101.new(options) end

---@class Cc1101Radio
Cc1101Radio = {}

---Надсилає пакет і чекає завершення передавання.
---
---@param data string|integer[]|integer дані: рядок, таблиця байтів або один байт (до 61 байта)
---@param timeout_ms integer|nil скільки чекати завершення, мс (за замовчуванням ``500``)
---@return boolean ok ``true``, якщо пакет надіслано
function Cc1101Radio:send(data, timeout_ms) end

---Вмикає прийом.
function Cc1101Radio:listen() end

---Забирає прийнятий пакет, не чекаючи.
---
---@return Cc1101Packet|nil packet пакет або ``nil``, якщо його немає
function Cc1101Radio:receive() end

---Повертає рівень сигналу на каналі зараз.
---
---@return number rssi рівень, дБм
function Cc1101Radio:rssi() end

---Змінює частоту.
---
---@param mhz number частота, МГц
---@return boolean ok ``true``, якщо частота в дозволених діапазонах і її встановлено
function Cc1101Radio:set_frequency(mhz) end

---Змінює потужність передавача.
---
---@param dbm integer потужність, дБм: -30 ... 10
function Cc1101Radio:set_power(dbm) end

---Переводить радіо в режим очікування (без прийому).
function Cc1101Radio:idle() end

---Звільняє радіо, шину SPI2 і контакти. Після завершення скрипта це відбувається автоматично.
function Cc1101Radio:close() end

return cc1101
