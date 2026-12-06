#ifndef LEVEL_BETWEEN_H
#define LEVEL_BETWEEN_H

#include <godot_cpp/classes/control.hpp>
#include <string>

namespace godot {

class LevelBetween : public Control {
    GDCLASS(LevelBetween, Control)

private:
    String main_menu_path = "res://main_menu.tscn";

protected:
    static void _bind_methods();

public:
    // Статическая переменная: запоминает следующий уровень при переключении сцен
    static std::string next_level_path;

    LevelBetween();
    ~LevelBetween();

    void _ready() override;

    void _on_next_pressed();
    void _on_menu_pressed();

    void set_main_menu_path(const String &p_path);
    String get_main_menu_path() const;
};

} // namespace godot

#endif
