---@meta

---@class LoraOptions
---@field chip string|nil ``"sx1262"`` (за замовчуванням, 868/915 МГц) або ``"sx1268"`` (433 МГц)
---@field frequency integer|nil частота, Гц (за замовчуванням ``868100000``)
---@field sf integer|nil коефіцієнт розширення спектра 5-12 (за замовчуванням ``7``)
---@field bandwidth integer|nil ширина смуги, Гц: 7800 ... 500000 (за замовчуванням ``125000``)
---@field cr integer|nil швидкість кодування 5-8, тобто 4/5 ... 4/8 (за замовчуванням ``5``)
---@field power integer|nil потужність, дБм: -9 ... 22 (за замовчуванням ``0``)
---@field sync_word integer|nil слово синхронізації: ``0x12`` - приватна мережа (за замовчуванням), ``0x34`` - LoRaWAN
---@field preamble integer|nil довжина преамбули (за замовчуванням ``8``)
---@field crc boolean|nil додавати CRC до пакетів (за замовчуванням ``true``)
---@field invert_iq boolean|nil інвертувати IQ (за замовчуванням ``false``)

---@class LoraPacket
---@field data string вміст пакета
---@field rssi number рівень сигналу, дБм
---@field snr number відношення сигнал/шум, дБ
---@field crc_ok boolean ``true``, якщо CRC збігається

---@class lora
lora = {}

---Створює радіо модуля 003 LORA (SX1262 або SX1268) на шині SPI2.
---
---@param options LoraOptions|nil параметри (усі необов'язкові)
---@return LoraRadio|nil radio об'єкт радіо або ``nil``, якщо модуль не знайдено
---@return string|nil error текст помилки
---@usage
--- local radio = assert(lora.new({frequency = 868100000, sf = 7}))
--- radio:send("Привіт!")
--- local packet = radio:receive()
--- if packet then print(packet.data, packet.rssi, packet.snr) end
function lora.new(options) end

---@class LoraRadio
LoraRadio = {}

---Надсилає пакет і чекає завершення передавання. Якщо радіо було в режимі прийому, воно до нього повертається.
---
---@param data string|integer[]|integer дані: рядок, таблиця байтів або один байт (до 255 байтів)
---@param timeout_ms integer|nil скільки чекати завершення, мс (за замовчуванням ``3000``)
---@return boolean ok ``true``, якщо пакет надіслано
---@return integer|string result час в ефірі, мс, або назва помилки
function LoraRadio:send(data, timeout_ms) end

---Вмикає безперервний прийом. ``receive()`` вмикає його й сам при першому виклику.
function LoraRadio:listen() end

---Забирає прийнятий пакет, не чекаючи.
---
---@return LoraPacket|nil packet пакет або ``nil``, якщо його немає
function LoraRadio:receive() end

---Повертає рівень сигналу на каналі зараз (у режимі прийому).
---
---@return number rssi рівень, дБм
function LoraRadio:rssi() end

---Змінює частоту.
---
---@param hz integer частота, Гц
---@return boolean ok ``true``, якщо частоту встановлено
function LoraRadio:set_frequency(hz) end

---Змінює потужність передавача.
---
---@param dbm integer потужність, дБм: -9 ... 22
---@return boolean ok ``true``, якщо потужність встановлено
function LoraRadio:set_power(dbm) end

---Розраховує, скільки триватиме передавання пакета з поточними параметрами.
---
---@param length integer довжина пакета, байтів
---@return integer ms час в ефірі, мс
function LoraRadio:time_on_air(length) end

---Переводить радіо в режим очікування (без прийому).
function LoraRadio:standby() end

---Переводить радіо в сон з найменшим споживанням.
function LoraRadio:sleep() end

---Звільняє радіо, шину SPI2 і контакти. Після завершення скрипта це відбувається автоматично.
function LoraRadio:close() end

return lora
