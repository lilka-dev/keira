---@meta

---@class IrOptions
---@field tx integer|false|nil пін передавача (за замовчуванням - з налаштувань модуля ``ir``); ``false`` - без передавача
---@field rx integer|false|nil пін приймача (за замовчуванням - з налаштувань модуля ``ir``); ``false`` - без приймача
---@field carrier integer|nil частота несучої, Гц: 10000 ... 100000 (за замовчуванням - з налаштувань модуля ``ir``, типово ``38000``)

---@class IrCode
---@field protocol string ``"NEC"``, ``"SAMSUNG"``, ``"SONY"`` або ``"UNKNOWN"``, якщо кадр не розпізнано
---@field address integer|nil адреса (лише для розпізнаного кадру)
---@field command integer|nil команда (лише для розпізнаного кадру)
---@field repeat boolean|nil ``true`` для кадру повтору (лише для розпізнаного кадру)
---@field bits integer|nil кількість бітів (лише для розпізнаного кадру)
---@field raw integer[] тривалості імпульсів і пауз, мкс (є завжди)

---@class ir
ir = {}

---Створює інфрачервоний передавач і приймач модуля 002 IR (KY-005 + KY-022).
---
---@param options IrOptions|nil параметри (усі необов'язкові)
---@return IrTransceiver|nil transceiver об'єкт або ``nil`` у разі помилки
---@return string|nil error текст помилки
---@usage
--- local remote = assert(ir.new())
--- remote:send("NEC", 0x00, 0x45)
--- local code = remote:receive()
--- if code then print(code.protocol, code.address, code.command) end
function ir.new(options) end

---@class IrTransceiver
IrTransceiver = {}

---Кодує й надсилає кадр пульта.
---
---Для ``"SONY"`` довжина кадру залежить від адреси: до 5 бітів - 12-бітний кадр, до 8 бітів - 15-бітний, до 13 бітів - 20-бітний.
---
---@param protocol string ``"NEC"``, ``"SAMSUNG"`` або ``"SONY"``
---@param address integer адреса пристрою
---@param command integer команда
---@param repeats integer|nil скільки разів повторити: 0-20 (за замовчуванням ``0``, для ``"SONY"`` - ``2``)
---@return boolean ok ``true``, якщо кадр надіслано
function IrTransceiver:send(protocol, address, command, repeats) end

---Надсилає довільну послідовність імпульсів.
---
---@param durations integer[] тривалості, мкс: імпульс, пауза, імпульс... (починається з імпульсу, кожна 1-65535, до 380 значень)
---@param carrier integer|nil частота несучої, Гц (за замовчуванням ``0`` - задана в ``new``)
---@return boolean ok ``true``, якщо послідовність надіслано
function IrTransceiver:send_raw(durations, carrier) end

---Забирає один прийнятий кадр, не чекаючи.
---
---@return IrCode|nil code кадр або ``nil``, якщо нічого не прийнято
function IrTransceiver:receive() end

---Звільняє канали RMT і контакти. Після завершення скрипта це відбувається автоматично.
function IrTransceiver:close() end

return ir
