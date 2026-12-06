#include "level_between.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/scene_tree.hpp>

using namespace godot;

// Обязательная инициализация статического поля класса в .cpp файле
std::string LevelBetween::next_level_path = "";

void LevelBetween::_bind_methods() {
    ClassDB::bind_method(D_METHOD("_on_next_pressed"), &LevelBetween::_on_next_pressed);
    ClassDB::bind_method(D_METHOD("_on_menu_pressed"), &LevelBetween::_on_menu_pressed);

    ClassDB::bind_method(D_METHOD("get_main_menu_path"), &LevelBetween::get_main_menu_path);
    ClassDB::bind_method(D_METHOD("set_main_menu_path", "p_path"), &LevelBetween::set_main_menu_path);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "main_menu_path", PROPERTY_HINT_FILE, "*.tscn"), "set_main_menu_path", "get_main_menu_path");
}

LevelBetween::LevelBetween() {}
LevelBetween::~LevelBetween() {}

void LevelBetween::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) return;

    Button *next_btn = get_node<Button>("VBoxContainer/NextButton");
    if (next_btn != nullptr) {
        next_btn->connect("pressed", Callable(this, "_on_next_pressed"));
    }

    Button *menu_btn = get_node<Button>("VBoxContainer/MenuButton");
    if (menu_btn != nullptr) {
        menu_btn->connect("pressed", Callable(this, "_on_menu_pressed"));
    }
}

void LevelBetween::_on_next_pressed() {
    if (!next_level_path.empty()) { 
        get_tree()->call_deferred("change_scene_to_file", String(next_level_path.c_str())); 
    }
}

void LevelBetween::_on_menu_pressed() {
    if (!main_menu_path.is_empty()) {
        get_tree()->call_deferred("change_scene_to_file", main_menu_path);
    }
}

void LevelBetween::set_main_menu_path(const String &p_path) { main_menu_path = p_path; }
String LevelBetween::get_main_menu_path() const { return main_menu_path; }
