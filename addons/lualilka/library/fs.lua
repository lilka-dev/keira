---@meta

---@class fs
fs = {}

---Повернути таблицю зі списком файлів та директорій за вказаним шляхом.
---
---Якщо директорії немає або її не вдалося прочитати, виникає помилка.
---
---@param path string шлях до директорії
---@return table
---@usage
--- local entries = fs.ls("/sd/folder")
--- for i, name in ipairs(entries) do
---     print(name)
--- end
function fs.ls(path) end

---Створити директорію разом з усіма відсутніми батьківськими директоріями (як ``mkdir -p``).
---
---Якщо директорія вже існує, нічого не відбувається. Якщо на шляху є файл або директорію не вдалося
---створити, виникає помилка. Директорії підтримує SD-картка (``/sd``), а SPIFFS — ні.
---
---@param path string шлях до директорії
---@usage
--- fs.mkpath("/sd/path/to/a/folder")
function fs.mkpath(path) end

---Видалити файл або порожню директорію за вказаним шляхом.
---
---Якщо видалити не вдалося (наприклад, файлу немає або директорія не порожня), виникає помилка.
---
---@param path string шлях до файлу або директорії
---@usage
--- fs.remove("/sd/file.txt")
function fs.remove(path) end

---Перейменувати файл або директорію.
---
---@param old_path string старий шлях до файлу або директорії
---@param new_path string новий шлях до файлу або директорії
---
---@usage
--- fs.rename("/sd/file.txt", "/sd/file2.txt")
function fs.rename(old_path, new_path) end

---Об'єднати частини шляху
---
---@param lpath string ліва половина шляху
---@param rpath string права половина шляху
---
---@usage
--- fs.joinpath("/sd", "path/on/sdcard/file.txt")
function fs.joinpath(lpath, rpath) end

---@class File
File = {}

---Відкрити файл за вказаним шляхом.
---
---Якщо файл не вдалося відкрити, повертається об'єкт, у якого ``exists()`` повертає ``false``.
---Закривайте файл методом ``close()``, коли він більше не потрібен, або оголосіть змінну з ``<close>``.
---
---@param path string шлях до файлу
---@param mode string режим відкриття файлу (за замовчуванням r) (див. функцію ``fopen`` у документації ANSI C)
---@return File
---
---@usage
--- local file = fs.open("/tmp/file.txt", "a+") -- Відкриває файл для додавання тексту
--- file:write("Hello, world!\n") -- Дописує текст в кінець файлу
function fs.open(path, mode) end

---Повернути розмір файлу.
---
---@return integer
function File:size() end

---Перевірити, чи файл відкрито.
---
---Повертає ``false``, якщо ``fs.open()`` не зміг відкрити файл або файл уже закрито.
---
---@return boolean
function File:exists() end

---Перемістити вказівник файлу на певну позицію.
---
---@param pos integer позиція в файлі (від початку, не менше 0)
function File:seek(pos) end

---Прочитати з файлу.
---
---Повертає не більше ``count`` байт (менше, якщо файл закінчився; порожній рядок у кінці файлу).
---Дані можуть бути двійковими.
---
---@param count integer максимальна кількість байт, які потрібно прочитати (не менше 0)
---@return string
function File:read(count) end

---Записати у файл.
---
---Рядок записується повністю, зокрема байти ``\0``.
---
---@param content string дані, які потрібно записати
---@usage
--- local file = fs.open("/sd/file.txt", "w") -- Відкриває файл для запису
--- file:write("Hello, world!\n") -- Записує текст у файл
--- file:write("Привіт, світ!\n") -- Дописує текст у файл
function File:write(content) end

---Закрити файл і звільнити його дескриптор. Повторний виклик нічого не робить.
---
---Файл також закривається, коли змінна з ``<close>`` виходить з області видимості, або під час збирання сміття.
---@usage
--- local file = fs.open("/sd/file.txt", "w")
--- file:write("Hello, world!\n")
--- file:close()
---
--- do
---     local log <close> = fs.open("/sd/log.txt", "a")
---     log:write("рядок\n")
--- end -- тут файл уже закрито
function File:close() end

return fs
