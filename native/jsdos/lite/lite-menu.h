// fury: the menu of the lite build, which has none. include/menu.h takes this class
// in place of its own. Nothing is stored: every item is the same empty one, names are
// taken as whatever the caller has (so no std::string is built), and the compiler
// drops the calls.
#ifndef FURY_LITE_MENU_H
#define FURY_LITE_MENU_H

class DOSBoxMenu {
public:
    enum item_type_t { item_type_id=0, submenu_type_id, separator_type_id, vseparator_type_id, MAX_id };
    typedef uint16_t item_handle_t;
    class item;
    typedef bool (*callback_t)(DOSBoxMenu * const,item * const);
    static constexpr item_handle_t unassigned_item_handle = 0xFFFFu;
    static constexpr callback_t unassigned_callback = nullptr;

    struct accelerator {
        accelerator() {}
        accelerator(char, unsigned char=0) {}
    };
    class displaylist {
    public:
        std::vector<item_handle_t> get_disp_list(void) const { return {}; }
    };
    class item {
    public:
        displaylist display_list;
        void refresh_item(DOSBoxMenu&) {}
        item& check(bool=true) { return *this; }
        item& enable(bool=true) { return *this; }
        bool is_checked(void) const { return false; }
        bool is_enabled(void) const { return false; }
        item_type_t get_type(void) const { return item_type_id; }
        void set_type(item_type_t) {}
        item_handle_t get_master_id(void) const { return unassigned_item_handle; }
        template <class T> item& set_text(const T&) { return *this; }
        template <class T> item& set_shortcut_text(const T&) { return *this; }
        template <class T> item& set_description(const T&) { return *this; }
        template <class T> item& set_mapper_event(const T&) { return *this; }
        item& set_accelerator(const accelerator&) { return *this; }
        item& set_callback_function(callback_t) { return *this; }
        bool is_allocated(void) const { return false; }
        std::string get_text(void) const { return {}; }
        std::string get_name(void) const { return {}; }
        std::string get_shortcut_text(void) const { return {}; }
    };

    template <class T> bool item_exists(const T&) { return false; }
    template <class T> item& get_item(const T&) { return none; }
    template <class T> item& alloc_item(item_type_t, const T&) { return none; }
    template <class T> void delete_item(const T&) {}
    template <class T> item_handle_t get_item_id_by_name(const T&) { return unassigned_item_handle; }
    std::vector<item> get_master_list(void) { return {}; }
    void displaylist_append(displaylist&, item_handle_t) {}
    void displaylist_clear(displaylist&) {}
    void clear_all_menu_items(void) {}
    void dump_log_debug(void) {}
    void rebuild(void) {}
    void unbuild(void) {}
    void showMenu(bool=true) {}
    void dispatchItemCommand(item&) {}
    bool isVisible(void) const { return false; }

    displaylist display_list;
private:
    item none;
};

extern DOSBoxMenu mainMenu;
void DOSBox_SetMenu(DOSBoxMenu &altMenu);

#endif
