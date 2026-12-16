
#include "lualilka_ui.h"
#include "lilka.h"
#include "keira/app.h"
#include "lualilka_display.h"

// <KEYBOARD UI ------------------------------------------------->

int lualilka_create_object_keyboardUI(lua_State* L) {
    lilka::InputDialog** userdata =
        reinterpret_cast<lilka::InputDialog**>(lua_newuserdata(L, sizeof(lilka::InputDialog)));
    *userdata = new lilka::InputDialog(luaL_checkstring(L, 1));

    luaL_setmetatable(L, OBJECT_UI_KEYBOARD);
    return 1;
}

int lualilka_delete_object_keyboardUI(lua_State* L) {
    lilka::InputDialog** userdata = reinterpret_cast<lilka::InputDialog**>(lua_touserdata(L, 1));

    if (*userdata) {
        delete *userdata;
        *userdata = nullptr;
    }

    return 0;
}

int lualilka_update_object_keyboardUI(lua_State* L) {
    lilka::InputDialog** userdata = reinterpret_cast<lilka::InputDialog**>(lua_touserdata(L, 1));
    (*userdata)->update();

    return 0;
}

int lualilka_draw_object_keyboardUI(lua_State* L) {
    lilka::InputDialog** userdata = reinterpret_cast<lilka::InputDialog**>(lua_touserdata(L, 1));

    lua_getfield(L, LUA_REGISTRYINDEX, "app");
    App* app = static_cast<App*>(lua_touserdata(L, -1));
    (*userdata)->draw(getDrawable(L));
    lua_pop(L, 1);
    // Queue draw
    app->queueDraw();

    return 0;
}

int lualilka_isFinished_object_keyboardUI(lua_State* L) {
    lilka::InputDialog** userdata = reinterpret_cast<lilka::InputDialog**>(lua_touserdata(L, 1));
    bool isFinished = (*userdata)->isFinished();

    lua_pushboolean(L, isFinished);
    return 1;
}

int lualilka_setMasked_object_keyboardUI(lua_State* L) {
    lilka::InputDialog** userdata = reinterpret_cast<lilka::InputDialog**>(lua_touserdata(L, 1));
    (*userdata)->setMasked(lua_toboolean(L, 2));

    return 0;
}

int lualilka_setValue_object_keyboardUI(lua_State* L) {
    lilka::InputDialog** userdata = reinterpret_cast<lilka::InputDialog**>(lua_touserdata(L, 1));
    (*userdata)->setValue(lua_tostring(L, 2));

    return 0;
}

int lualilka_getValue_object_keyboardUI(lua_State* L) {
    lilka::InputDialog** userdata = reinterpret_cast<lilka::InputDialog**>(lua_touserdata(L, 1));
    String value = (*userdata)->getValue();

    lua_pushstring(L, value.c_str());

    return 1;
}

// <ALERT UI ------------------------------------------------->

int lualilka_create_object_alertUI(lua_State* L) {
    lilka::Alert** userdata = reinterpret_cast<lilka::Alert**>(lua_newuserdata(L, sizeof(lilka::Alert)));
    *userdata = new lilka::Alert(luaL_checkstring(L, 1), luaL_checkstring(L, 2));

    luaL_setmetatable(L, OBJECT_UI_ALERT);
    return 1;
}

int lualilka_delete_object_alertUI(lua_State* L) {
    lilka::Alert** userdata = reinterpret_cast<lilka::Alert**>(lua_touserdata(L, 1));

    if (*userdata) {
        delete *userdata;
        *userdata = nullptr;
    }

    return 0;
}

int lualilka_update_object_alertUI(lua_State* L) {
    lilka::Alert** userdata = reinterpret_cast<lilka::Alert**>(lua_touserdata(L, 1));
    (*userdata)->update();

    return 0;
}

int lualilka_draw_object_alertUI(lua_State* L) {
    lilka::Alert** userdata = reinterpret_cast<lilka::Alert**>(lua_touserdata(L, 1));

    lua_getfield(L, LUA_REGISTRYINDEX, "app");
    App* app = static_cast<App*>(lua_touserdata(L, -1));
    (*userdata)->draw(getDrawable(L));
    lua_pop(L, 1);
    // Queue draw
    app->queueDraw();

    return 0;
}

int lualilka_isFinished_object_alertUI(lua_State* L) {
    lilka::Alert** userdata = reinterpret_cast<lilka::Alert**>(lua_touserdata(L, 1));
    bool isFinished = (*userdata)->isFinished();

    lua_pushboolean(L, isFinished);
    return 1;
}

int lualilka_setTitle_object_alertUI(lua_State* L) {
    lilka::Alert** userdata = reinterpret_cast<lilka::Alert**>(lua_touserdata(L, 1));
    (*userdata)->setTitle(lua_tostring(L, 2));

    return 0;
}

int lualilka_setMessage_object_alertUI(lua_State* L) {
    lilka::Alert** userdata = reinterpret_cast<lilka::Alert**>(lua_touserdata(L, 1));
    (*userdata)->setMessage(lua_tostring(L, 2));

    return 0;
}

int lualilka_addActivationButton_object_alertUI(lua_State* L) {
    lilka::Alert** userdata = reinterpret_cast<lilka::Alert**>(lua_touserdata(L, 1));

    const char* keys[] = {"up", "down", "left", "right", "a", "b", "c", "d", "select", "start"};
    const int keysCount = sizeof(keys) / sizeof(keys[0]);

    String key = luaL_checkstring(L, 2);
    lilka::Button which_key;
    for (int i = 0; i < keysCount; ++i) {
        if (key == keys[i]) {
            which_key = (lilka::Button)i;
        }
    }

    (*userdata)->addActivationButton(which_key);

    return 0;
}

int lualilka_getButton_object_alertUI(lua_State* L) {
    lilka::Alert** userdata = reinterpret_cast<lilka::Alert**>(lua_touserdata(L, 1));

    const char* keys[] = {"up", "down", "left", "right", "a", "b", "c", "d", "select", "start"};

    lilka::Button button = (*userdata)->getButton();
    lua_pushstring(L, keys[button]);

    return 1;
}

// <PROGRESS UI ------------------------------------------------->

int lualilka_create_object_ProgressDialog(lua_State* L) {
    lilka::ProgressDialog** userdata =
        reinterpret_cast<lilka::ProgressDialog**>(lua_newuserdata(L, sizeof(lilka::ProgressDialog)));
    *userdata = new lilka::ProgressDialog(luaL_checkstring(L, 1), luaL_checkstring(L, 2));

    luaL_setmetatable(L, OBJECT_UI_PROGRESS);
    return 1;
}

int lualilka_delete_object_ProgressDialog(lua_State* L) {
    lilka::ProgressDialog** userdata = reinterpret_cast<lilka::ProgressDialog**>(lua_touserdata(L, 1));

    if (*userdata) {
        delete *userdata;
        *userdata = nullptr;
    }

    return 0;
}

int lualilka_draw_object_ProgressDialog(lua_State* L) {
    lilka::ProgressDialog** userdata = reinterpret_cast<lilka::ProgressDialog**>(lua_touserdata(L, 1));

    lua_getfield(L, LUA_REGISTRYINDEX, "app");
    App* app = static_cast<App*>(lua_touserdata(L, -1));
    (*userdata)->draw(getDrawable(L));
    lua_pop(L, 1);
    // Queue draw
    app->queueDraw();

    return 0;
}

int lualilka_setMessage_object_ProgressDialog(lua_State* L) {
    lilka::ProgressDialog** userdata = reinterpret_cast<lilka::ProgressDialog**>(lua_touserdata(L, 1));
    (*userdata)->setMessage(lua_tostring(L, 2));

    return 0;
}

int lualilka_setProgress_object_ProgressDialog(lua_State* L) {
    lilka::ProgressDialog** userdata = reinterpret_cast<lilka::ProgressDialog**>(lua_touserdata(L, 1));
    (*userdata)->setProgress(lua_tointeger(L, 2));

    return 0;
}

// <MENU UI ------------------------------------------------->
// Item indices are 1-based on the Lua side and 0-based in lilka::Menu.

// Order matches lilka::Button (UP..START)
static const char* const lualilka_menuUI_buttons[] =
    {"up", "down", "left", "right", "a", "b", "c", "d", "select", "start", NULL};

static lilka::Menu* lualilka_check_menuUI(lua_State* L) {
    lilka::Menu** userdata = reinterpret_cast<lilka::Menu**>(luaL_checkudata(L, 1, OBJECT_UI_MENU));
    if (*userdata == nullptr) {
        luaL_error(L, OBJECT_UI_MENU " object is no longer valid");
    }
    return *userdata;
}

int lualilka_create_object_menuUI(lua_State* L) {
    const char* title = luaL_checkstring(L, 1);

    lilka::Menu** userdata = reinterpret_cast<lilka::Menu**>(lua_newuserdata(L, sizeof(lilka::Menu*)));
    *userdata = nullptr;
    luaL_setmetatable(L, OBJECT_UI_MENU);
    *userdata = new lilka::Menu(title);

    return 1;
}

int lualilka_delete_object_menuUI(lua_State* L) {
    lilka::Menu** userdata = reinterpret_cast<lilka::Menu**>(lua_touserdata(L, 1));

    if (*userdata) {
        delete *userdata;
        *userdata = nullptr;
    }

    return 0;
}

int lualilka_update_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);

    if (menu->getItemCount() == 0) {
        // lilka::Menu::update() reads items[cursor] when an activation button is pressed, which crashes on an empty
        // menu. Run it against a temporary placeholder so activation buttons (e.g. "b" for back) still finish it.
        menu->addItem("");
        menu->update();
        menu->clearItems();
    } else {
        menu->update();
    }

    return 0;
}

int lualilka_draw_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);

    lua_getfield(L, LUA_REGISTRYINDEX, "app");
    App* app = static_cast<App*>(lua_touserdata(L, -1));
    lilka::Canvas* canvas = getDrawable(L);
    menu->draw(canvas);
    // lilka::Menu::draw() leaves its own text state behind (bound clipped to the last row, title font at size 2 on an
    // empty menu). Restore the Lua canvas defaults so later display.print() calls are not clipped or scaled.
    canvas->setFont(FONT_10x20);
    canvas->setTextSize(1);
    canvas->setTextColor(lilka::colors::White);
    canvas->setTextBound(0, 0, canvas->width(), canvas->height());
    lua_pop(L, 1);
    // Queue draw
    app->queueDraw();

    return 0;
}

int lualilka_isFinished_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);

    lua_pushboolean(L, menu->isFinished());
    return 1;
}

int lualilka_setTitle_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);
    const char* title = luaL_checkstring(L, 2);

    menu->setTitle(title);
    return 0;
}

int lualilka_setColor_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);
    uint16_t color = luaL_checkinteger(L, 2);

    menu->setColor(color);
    return 0;
}

int lualilka_setBackgroundColor_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);
    uint16_t color = luaL_checkinteger(L, 2);

    menu->setBackgroundColor(color);
    return 0;
}

// menu:addItem(title, [color], [postfix]) -> index
int lualilka_addItem_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);
    const char* title = luaL_checkstring(L, 2);
    uint16_t color = luaL_optinteger(L, 3, lilka::colors::White);
    const char* postfix = luaL_optstring(L, 4, "");

    menu->addItem(title, 0, color, postfix);

    lua_pushinteger(L, menu->getItemCount());
    return 1;
}

// menu:setItem(index, [title], [color], [postfix]) - nil keeps the current value
int lualilka_setItem_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);
    lua_Integer index = luaL_checkinteger(L, 2);
    const char* title = luaL_optstring(L, 3, NULL);
    bool hasColor = !lua_isnoneornil(L, 4);
    uint16_t color = luaL_optinteger(L, 4, 0);
    const char* postfix = luaL_optstring(L, 5, NULL);
    luaL_argcheck(L, index >= 1 && index <= menu->getItemCount(), 2, "item index out of range");

    lilka::MenuItem item{};
    menu->getItem(index - 1, &item);
    menu->setItem(
        index - 1,
        title ? String(title) : item.title,
        item.icon,
        hasColor ? color : item.color,
        postfix ? String(postfix) : item.postfix
    );

    return 0;
}

// menu:getItem(index) -> {title, color, postfix} | nil
int lualilka_getItem_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);
    lua_Integer index = luaL_checkinteger(L, 2);

    lilka::MenuItem item{};
    if (index < 1 || index > menu->getItemCount() || !menu->getItem(index - 1, &item)) {
        lua_pushnil(L);
        return 1;
    }

    lua_createtable(L, 0, 3);
    lua_pushstring(L, item.title.c_str());
    lua_setfield(L, -2, "title");
    lua_pushinteger(L, item.color);
    lua_setfield(L, -2, "color");
    lua_pushstring(L, item.postfix.c_str());
    lua_setfield(L, -2, "postfix");

    return 1;
}

int lualilka_getItemCount_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);

    lua_pushinteger(L, menu->getItemCount());
    return 1;
}

int lualilka_clearItems_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);

    menu->clearItems();
    return 0;
}

int lualilka_setCursor_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);
    lua_Integer index = luaL_checkinteger(L, 2);

    if (menu->getItemCount() == 0) {
        // lilka::Menu::setCursor() would store -1 on an empty menu
        menu->setCursor(0);
    } else {
        // lilka::Menu::setCursor() wraps out-of-range values to the first/last item
        int16_t cursor = index < 1 ? -1 : (index > menu->getItemCount() ? menu->getItemCount() : index - 1);
        menu->setCursor(cursor);
    }

    return 0;
}

// menu:getCursor() -> index | nil (when the menu is empty)
int lualilka_getCursor_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);

    if (menu->getItemCount() == 0) {
        lua_pushnil(L);
    } else {
        lua_pushinteger(L, menu->getCursor() + 1);
    }

    return 1;
}

int lualilka_addActivationButton_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);
    int button = luaL_checkoption(L, 2, NULL, lualilka_menuUI_buttons);

    menu->addActivationButton(static_cast<lilka::Button>(button));
    return 0;
}

int lualilka_removeActivationButton_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);
    int button = luaL_checkoption(L, 2, NULL, lualilka_menuUI_buttons);

    menu->removeActivationButton(static_cast<lilka::Button>(button));
    return 0;
}

// menu:getButton() -> button name | nil (nothing selected yet)
int lualilka_getButton_object_menuUI(lua_State* L) {
    lilka::Menu* menu = lualilka_check_menuUI(L);
    lilka::Button button = menu->getButton();

    if (button <= lilka::Button::START) {
        lua_pushstring(L, lualilka_menuUI_buttons[button]);
    } else {
        lua_pushnil(L);
    }

    return 1;
}

int lualilka_UI_register_keyboard(lua_State* L) {
    lua_register(L, OBJECT_UI_KEYBOARD, lualilka_create_object_keyboardUI);
    luaL_newmetatable(L, OBJECT_UI_KEYBOARD);
    lua_pushcfunction(L, lualilka_delete_object_keyboardUI);
    lua_setfield(L, -2, "__gc");
    lua_pushvalue(L, -1);
    lua_setfield(L, -2, "__index");

    lua_pushcfunction(L, lualilka_update_object_keyboardUI);
    lua_setfield(L, -2, "update");
    lua_pushcfunction(L, lualilka_draw_object_keyboardUI);
    lua_setfield(L, -2, "draw");
    lua_pushcfunction(L, lualilka_isFinished_object_keyboardUI);
    lua_setfield(L, -2, "isFinished");
    lua_pushcfunction(L, lualilka_setMasked_object_keyboardUI);
    lua_setfield(L, -2, "setMasked");
    lua_pushcfunction(L, lualilka_setValue_object_keyboardUI);
    lua_setfield(L, -2, "setValue");
    lua_pushcfunction(L, lualilka_getValue_object_keyboardUI);
    lua_setfield(L, -2, "getValue");
    return 0;
}

int lualilka_UI_register_alert(lua_State* L) {
    lua_register(L, OBJECT_UI_ALERT, lualilka_create_object_alertUI);
    luaL_newmetatable(L, OBJECT_UI_ALERT);
    lua_pushcfunction(L, lualilka_delete_object_alertUI);
    lua_setfield(L, -2, "__gc");
    lua_pushvalue(L, -1);
    lua_setfield(L, -2, "__index");

    lua_pushcfunction(L, lualilka_update_object_alertUI);
    lua_setfield(L, -2, "update");
    lua_pushcfunction(L, lualilka_draw_object_alertUI);
    lua_setfield(L, -2, "draw");
    lua_pushcfunction(L, lualilka_isFinished_object_alertUI);
    lua_setfield(L, -2, "isFinished");
    lua_pushcfunction(L, lualilka_setTitle_object_alertUI);
    lua_setfield(L, -2, "setTitle");
    lua_pushcfunction(L, lualilka_setMessage_object_alertUI);
    lua_setfield(L, -2, "setMessage");

    lua_pushcfunction(L, lualilka_addActivationButton_object_alertUI);
    lua_setfield(L, -2, "addActivationButton");
    lua_pushcfunction(L, lualilka_getButton_object_alertUI);
    lua_setfield(L, -2, "getButton");
    return 0;
}

int lualilka_UI_register_progress(lua_State* L) {
    lua_register(L, OBJECT_UI_PROGRESS, lualilka_create_object_ProgressDialog);
    luaL_newmetatable(L, OBJECT_UI_PROGRESS);
    lua_pushcfunction(L, lualilka_delete_object_ProgressDialog);
    lua_setfield(L, -2, "__gc");
    lua_pushvalue(L, -1);
    lua_setfield(L, -2, "__index");
    lua_pushcfunction(L, lualilka_draw_object_ProgressDialog);
    lua_setfield(L, -2, "draw");
    lua_pushcfunction(L, lualilka_setMessage_object_ProgressDialog);
    lua_setfield(L, -2, "setMessage");
    lua_pushcfunction(L, lualilka_setProgress_object_ProgressDialog);
    lua_setfield(L, -2, "setProgress");

    lua_pop(L, 1);

    return 0;
}

int lualilka_UI_register_menu(lua_State* L) {
    static const luaL_Reg methods[] = {
        {"update", lualilka_update_object_menuUI},
        {"draw", lualilka_draw_object_menuUI},
        {"isFinished", lualilka_isFinished_object_menuUI},
        {"setTitle", lualilka_setTitle_object_menuUI},
        {"setColor", lualilka_setColor_object_menuUI},
        {"setBackgroundColor", lualilka_setBackgroundColor_object_menuUI},
        {"addItem", lualilka_addItem_object_menuUI},
        {"setItem", lualilka_setItem_object_menuUI},
        {"getItem", lualilka_getItem_object_menuUI},
        {"getItemCount", lualilka_getItemCount_object_menuUI},
        {"clearItems", lualilka_clearItems_object_menuUI},
        {"setCursor", lualilka_setCursor_object_menuUI},
        {"getCursor", lualilka_getCursor_object_menuUI},
        {"addActivationButton", lualilka_addActivationButton_object_menuUI},
        {"removeActivationButton", lualilka_removeActivationButton_object_menuUI},
        {"getButton", lualilka_getButton_object_menuUI},
        {NULL, NULL},
    };

    lua_register(L, OBJECT_UI_MENU, lualilka_create_object_menuUI);
    luaL_newmetatable(L, OBJECT_UI_MENU);
    lua_pushcfunction(L, lualilka_delete_object_menuUI);
    lua_setfield(L, -2, "__gc");
    lua_pushvalue(L, -1);
    lua_setfield(L, -2, "__index");
    luaL_setfuncs(L, methods, 0);

    lua_pop(L, 1);

    return 0;
}
