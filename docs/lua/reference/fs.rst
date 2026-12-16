``fs`` - Робота з файловою системою
-------------------------------

Функції для роботи читання/запису файлів.

Приклад:

.. code-block:: lua
    :linenos:

    fs.mkpath("/sd/notes")

    local file = fs.open("/sd/notes/hello.txt", "w")
    file:write("Hello, world!")
    file:close()

    for i, name in ipairs(fs.ls("/sd/notes")) do
        print(name)
    end

.. lua:autoclass:: fs

.. lua:autoclass:: File
