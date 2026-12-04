---@meta

---@class CanFilter
---@field code integer|nil код фільтра (за замовчуванням ``0``)
---@field mask integer|nil маска фільтра: біт ``1`` не перевіряється (за замовчуванням ``0xFFFFFFFF`` - приймати все)
---@field single boolean|nil один фільтр замість двох (за замовчуванням ``true``)

---@class CanOptions
---@field bitrate integer|nil швидкість шини: 25000, 50000, 100000, 125000, 250000, 500000, 800000 або 1000000 (за замовчуванням ``500000``)
---@field mode string|nil ``"normal"`` (за замовчуванням), ``"listen"`` - лише слухати, ``"no_ack"`` - без підтверджень (для перевірки без інших вузлів)
---@field tx integer|nil пін TX (за замовчуванням - з налаштувань модуля ``can``)
---@field rx integer|nil пін RX (за замовчуванням - з налаштувань модуля ``can``)
---@field filter CanFilter|nil апаратний фільтр прийому

---@class CanSendOptions
---@field extended boolean|nil 29-бітний ідентифікатор (за замовчуванням - якщо ``id`` більший за ``0x7FF``)
---@field rtr boolean|nil запит віддаленого кадру (за замовчуванням ``false``)
---@field timeout integer|nil скільки чекати місця в черзі, мс (за замовчуванням ``100``)

---@class CanFrame
---@field id integer ідентифікатор кадру
---@field data string дані (до 8 байтів)
---@field dlc integer довжина даних з кадру
---@field extended boolean ``true`` для 29-бітного ідентифікатора
---@field rtr boolean ``true`` для запиту віддаленого кадру

---@class CanStatus
---@field state string стан шини: ``"stopped"``, ``"running"``, ``"bus_off"`` або ``"recovering"``
---@field tx_error_counter integer лічильник помилок передавання
---@field rx_error_counter integer лічильник помилок прийому
---@field tx_failed integer скільки кадрів не вдалося надіслати
---@field rx_missed integer скільки кадрів втрачено через переповнену чергу
---@field rx_overrun integer скільки разів переповнювався буфер прийому
---@field arbitration_lost integer скільки разів програно арбітраж
---@field bus_errors integer кількість помилок шини
---@field rx_queued integer кадрів у черзі прийому
---@field tx_queued integer кадрів у черзі передавання

---@class can
can = {}

---Створює контролер CAN (TWAI) для модуля 008 CAN (SN65HVD232).
---
---@param options CanOptions|nil параметри (усі необов'язкові)
---@return CanBus|nil bus об'єкт шини або ``nil`` у разі помилки
---@return string|nil error текст помилки
---@usage
--- local bus = assert(can.new({bitrate = 500000}))
--- bus:send(0x123, "hello")
--- local frame = bus:receive()
--- if frame then print(frame.id, frame.data) end
function can.new(options) end

---@class CanBus
CanBus = {}

---Надсилає кадр.
---
---@param id integer ідентифікатор кадру
---@param data string|integer[]|integer|nil дані: рядок, таблиця байтів або один байт (до 8 байтів); для ``rtr`` - бажана довжина
---@param options CanSendOptions|nil параметри кадру
---@return boolean ok ``true``, якщо кадр поставлено в чергу
---@return string|nil error назва помилки ESP-IDF
function CanBus:send(id, data, options) end

---Забирає прийнятий кадр.
---
---@param timeout_ms integer|nil скільки чекати кадр, мс (за замовчуванням ``0`` - не чекати)
---@return CanFrame|nil frame кадр або ``nil``, якщо його немає
function CanBus:receive(timeout_ms) end

---Повертає стан шини та лічильники помилок.
---
---@return CanStatus|nil status стан або ``nil``, якщо його не вдалося прочитати
function CanBus:status() end

---Відновлює роботу після стану ``"bus_off"``.
---
---@return boolean ok ``true``, якщо відновлення почалося
function CanBus:recover() end

---Зупиняє контролер і звільняє контакти. Після завершення скрипта це відбувається автоматично.
function CanBus:close() end

return can
