#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include <godot_cpp/classes/control.hpp>

namespace godot {

class MainMenu : public Control {
    GDCLASS(MainMenu, Control)

private:
    String first_level_path = "res://levels/level_1.tscn";

protected:
    static void _bind_methods();

public:
    MainMenu();
    ~MainMenu();

    void _ready() override;

    void _on_start_pressed();
    void _on_quit_pressed();

    void set_first_level_path(const String &p_path);
    String get_first_level_path() const;
};

} // namespace godot

#endif
