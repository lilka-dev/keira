---@class keyboardUI
keyboardUI = {}

---Створює новий діалог для введення тексту через клавіатуру.
---
---@param prompt string Повідомлення, яке відображатиметься в діалозі.
---@return keyboardUI новий об'єкт діалогу
function keyboardUI(prompt) end

---Оновлює стан діалогу. Зазвичай викликається в циклі для оновлення діалогу.
function keyboardUI:update() end

---Малює діалог на екрані.
function keyboardUI:draw() end

---Перевіряє, чи завершено діалог.
---@return boolean true, якщо діалог завершено, false, якщо ні
function keyboardUI:isFinished() end

---Встановлює, чи слід маскувати введений текст (наприклад, для введення паролю).
---@param masked boolean true, якщо текст має бути маскований, false — якщо ні
function keyboardUI:setMasked(masked) end

---Встановлює значення для поля введення.
---@param value string нове значення поля введення
function keyboardUI:setValue(value) end

---Отримує значення, введене в діалозі.
---@return string значення введеного тексту
function keyboardUI:getValue() end


---@class alertUI
alertUI = {}

---Створює діалог з повідомленням для сповіщення користувача.
---
---@param title string Назва діалогу
---@param message string Повідомлення, яке відображатиметься в діалозі
---@return alertUI новий об'єкт діалогу
function alertUI(title, message) end

---Оновлює стан діалогу.
function alertUI:update() end

---Малює діалог на екрані.
function alertUI:draw() end

---Перевіряє, чи завершено діалог.
---@return boolean true, якщо діалог завершено, false — якщо ні
function alertUI:isFinished() end

---Встановлює нову назву для діалогу.
---@param title string нова назва діалогу
function alertUI:setTitle(title) end

---Встановлює нове повідомлення для діалогу.
---@param message string нове повідомлення для діалогу
function alertUI:setMessage(message) end

---Додає кнопку для активації (наприклад, 'a', 'b' тощо).
---@param button string кнопка для активації
function alertUI:addActivationButton(button) end

---Отримує кнопку, яку натиснув користувач.
---@return string ім'я натиснутої кнопки (наприклад, 'a', 'b')
function alertUI:getButton() end


---@class progressUI
progressUI = {}

---Створює діалог для відображення прогресу.
---
---@param title string Назва діалогу
---@param message string Повідомлення, яке відображатиметься в діалозі
---@return progressUI новий об'єкт діалогу
function progressUI(title, message) end

---Малює діалог на екрані.
function progressUI:draw() end

---Встановлює нове повідомлення для діалогу прогресу.
---@param message string нове повідомлення для діалогу
function progressUI:setMessage(message) end

---Встановлює поточний прогрес (від 0 до 100) для прогрес-бару.
---@param value integer поточний прогрес (0-100)
function progressUI:setProgress(value) end


---@alias UIButton "up"|"down"|"left"|"right"|"a"|"b"|"c"|"d"|"select"|"start"

---@class menuUI
menuUI = {}

---Створює меню зі списком пунктів.
---
---Меню саме малює пункти, переміщує курсор кнопками вгору/вниз, гортає сторінки кнопками вліво/вправо
---та показує смугу прокрутки. Пункт обирається кнопкою "A" (або іншою кнопкою активації).
---
---Індекси пунктів починаються з 1.
---
---@param title string Заголовок меню
---@return menuUI новий об'єкт меню
function menuUI(title) end

---Оновлює стан меню (обробляє натискання кнопок). Викликається в циклі.
function menuUI:update() end

---Малює меню на екрані.
function menuUI:draw() end

---Перевіряє, чи користувач обрав пункт меню.
---
---Повертає ``true`` лише один раз після вибору, тому те саме меню можна показувати повторно.
---@return boolean true, якщо пункт обрано, false — якщо ні
function menuUI:isFinished() end

---Встановлює новий заголовок меню.
---@param title string новий заголовок
function menuUI:setTitle(title) end

---Встановлює колір заголовку меню та смуги прокрутки.
---@param color integer колір (див. ``display.color565``)
function menuUI:setColor(color) end

---Встановлює колір фону меню.
---@param color integer колір (див. ``display.color565``)
function menuUI:setBackgroundColor(color) end

---Додає пункт у кінець меню.
---@param title string текст пункту
---@param color? integer колір тексту пункту (за замовчуванням білий)
---@param postfix? string текст, вирівняний до правого краю (наприклад, статус: "ON", "75%")
---@return integer індекс доданого пункту
function menuUI:addItem(title, color, postfix) end

---Змінює пункт меню. Значення ``nil`` залишає відповідне поле без змін.
---
---Зручно для оновлення статусу: ``menu:setItem(2, nil, nil, "OFF")``.
---@param index integer індекс пункту (від 1 до ``getItemCount()``)
---@param title? string новий текст пункту
---@param color? integer новий колір тексту пункту
---@param postfix? string новий текст праворуч
function menuUI:setItem(index, title, color, postfix) end

---Повертає пункт меню у вигляді таблиці з полями ``title``, ``color`` та ``postfix``.
---@param index integer індекс пункту
---@return table|nil пункт або nil, якщо індекс поза межами
function menuUI:getItem(index) end

---Повертає кількість пунктів меню.
---@return integer
function menuUI:getItemCount() end

---Видаляє всі пункти меню.
function menuUI:clearItems() end

---Встановлює курсор на пункт меню.
---
---Значення менше 1 переносить курсор на останній пункт, більше ``getItemCount()`` — на перший.
---@param index integer індекс пункту
function menuUI:setCursor(index) end

---Повертає індекс пункту під курсором (після вибору — індекс обраного пункту).
---@return integer|nil індекс пункту або nil, якщо меню порожнє
function menuUI:getCursor() end

---Додає кнопку, якою також можна обрати пункт (наприклад, "b" для виходу назад).
---
---За замовчуванням пункт обирається лише кнопкою "a".
---@param button UIButton кнопка
function menuUI:addActivationButton(button) end

---Прибирає кнопку активації.
---@param button UIButton кнопка
function menuUI:removeActivationButton(button) end

---Повертає кнопку, якою користувач обрав пункт.
---@return UIButton|nil ім'я кнопки або nil, якщо пункт ще не обирали
function menuUI:getButton() end


--------------------------
-- Приклад використання --
--------------------------

-- Створення діалогу для введення тексту
local keyboard_test = keyboardUI("Скажи моє ім'я") 
keyboard_test:setValue("ТЕСТ")
while true do      
    keyboard_test:draw()      
    keyboard_test:update()  
    if keyboard_test:isFinished() then
        break
    end
end

-- Створення сповіщення
local alert_test = alertUI("Хто ти?", keyboard_test:getValue()) 
alert_test:draw()      
while true do      
    alert_test:update()     
    if alert_test:isFinished() then
        break
    end
end

alert_test:setTitle("НІ!!! Ти є:")
alert_test:setMessage("КРАЩИЙ У СВІТІ")

-- Створення діалогу з кнопками
local alert_test = alertUI("Бажаєш пограти?", "[A]ТАК\n[B]НІ") 
alert_test:addActivationButton("a")
alert_test:addActivationButton("b")
alert_test:draw()      
while true do   
    alert_test:update()     
    if alert_test:isFinished() then
        break
    end
end

which_key = alert_test:getButton()

if which_key == "a" then
    alert_test:setTitle("ГАРАЗД")
    alert_test:setMessage("ПОГРАЙМО")
elseif which_key == "b" then
    alert_test:setTitle("Добре")
    alert_test:setMessage("...")
end

-- Створення діалогу прогресу
local progress_test = progressUI("Ракета", "Запуск") 
for i = 0, 100 do
    progress_test:setProgress(i)
    progress_test:draw()
end

-- Створення меню
local menu = menuUI("Налаштування")
menu:addItem("Звук", nil, "ON")
menu:addItem("Яскравість", nil, "75%")
menu:addItem("Вийти", display.color565(255, 64, 64))
menu:addActivationButton("b") -- [B] - назад

local sound = true
local brightness = 75
while true do
    menu:update()
    menu:draw()
    if menu:isFinished() then
        local index = menu:getCursor()
        if menu:getButton() == "b" or index == 3 then
            break
        elseif index == 1 then
            sound = not sound
            menu:setItem(1, nil, nil, sound and "ON" or "OFF")
        elseif index == 2 then
            brightness = brightness % 100 + 25
            menu:setItem(2, nil, nil, brightness .. "%")
        end
    end
end
