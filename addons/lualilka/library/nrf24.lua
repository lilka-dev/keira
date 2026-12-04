---@meta

---@class Nrf24Options
---@field channel integer|nil канал 0-125, частота = 2400 + канал МГц (за замовчуванням ``76``)
---@field rate integer|nil швидкість, біт/с: 250000, 1000000 (за замовчуванням) або 2000000
---@field power integer|nil потужність 0-3: ``0`` - -18 дБм ... ``3`` - 0 дБм (за замовчуванням ``3``)
---@field payload integer|nil розмір пакета 1-32 байти; ``0`` - динамічна довжина (за замовчуванням ``32``)
---@field auto_ack boolean|nil автоматичні підтвердження й повтори (за замовчуванням ``true``)
---@field retries integer|nil кількість повторів 0-15 (за замовчуванням ``15``)
---@field retry_delay integer|nil пауза між повторами, мкс: 250-4000 з кроком 250 (за замовчуванням ``1500``)
---@field address_width integer|nil довжина адреси 3-5 байтів (за замовчуванням ``5``)
---@field crc integer|nil довжина CRC: 0, 1 або 2 байти (за замовчуванням ``2``; з ``auto_ack`` CRC обов'язковий)

---@class nrf24
nrf24 = {}

---Створює радіо nRF24L01+ модуля 004 RF на шині SPI2. Контакти беруться з секції ``rf`` налаштувань Лілки.
---
---Адреса - рядок довжиною ``address_width`` байтів (як передається в ефір, молодший байт першим) або ціле число.
---
---@param options Nrf24Options|nil параметри (усі необов'язкові)
---@return Nrf24Radio|nil radio об'єкт радіо або ``nil``, якщо модуль не знайдено
---@return string|nil error текст помилки
---@usage
--- local radio = assert(nrf24.new({channel = 76}))
--- radio:open_tx("LILKA")
--- radio:open_rx(1, "LILKB")
--- radio:send("Привіт!")
--- radio:listen()
--- local data, pipe = radio:read()
--- if data then print(pipe, data) end
function nrf24.new(options) end

---@class Nrf24Radio
Nrf24Radio = {}

---Задає адресу, на яку надсилаються пакети.
---
---@param address string|integer адреса
function Nrf24Radio:open_tx(address) end

---Відкриває канал прийому (pipe) з адресою. Канали 2-5 використовують лише перший байт адреси, решту - з каналу 1.
---
---@param pipe integer номер каналу 0-5
---@param address string|integer адреса
function Nrf24Radio:open_rx(pipe, address) end

---Закриває канал прийому.
---
---@param pipe integer номер каналу 0-5
function Nrf24Radio:close_rx(pipe) end

---Вмикає прийом.
function Nrf24Radio:listen() end

---Вимикає прийом. ``send()`` не потребує цього: він сам вимикає прийом на час передавання й потім вмикає знову.
function Nrf24Radio:stop_listening() end

---Надсилає пакет. Якщо радіо було в режимі прийому, воно до нього повертається.
---
---@param data string|integer[]|integer дані: рядок, таблиця байтів або один байт (до 32 байтів)
---@param timeout_ms integer|nil скільки чекати, мс (за замовчуванням ``100``)
---@return boolean ok ``true``, якщо пакет надіслано (з ``auto_ack`` - доставлено й підтверджено)
function Nrf24Radio:send(data, timeout_ms) end

---Перевіряє, чи є прийнятий пакет.
---
---@return integer|nil pipe номер каналу з пакетом або ``nil``, якщо пакетів немає
function Nrf24Radio:available() end

---Забирає прийнятий пакет, не чекаючи.
---
---@return string|nil data вміст пакета або ``nil``, якщо пакетів немає
---@return integer|nil pipe номер каналу, на який прийшов пакет
function Nrf24Radio:read() end

---Змінює канал.
---
---@param channel integer канал 0-125
function Nrf24Radio:set_channel(channel) end

---Перевіряє, чи є на поточному каналі сигнал, сильніший за -64 дБм (у режимі прийому).
---
---@return boolean carrier ``true``, якщо сигнал є
function Nrf24Radio:carrier() end

---Сканує всі 126 каналів і рахує, на скількох проходах на кожному був сигнал.
---
---@param passes integer|nil кількість проходів (за замовчуванням ``1``)
---@param dwell_us integer|nil скільки слухати кожен канал, мкс (за замовчуванням ``260``)
---@return integer[] hits кількість спрацювань: ``[1]`` - канал 0, ..., ``[126]`` - канал 125
function Nrf24Radio:scan(passes, dwell_us) end

---Звільняє радіо, шину SPI2 і контакти. Після завершення скрипта це відбувається автоматично.
function Nrf24Radio:close() end

return nrf24
