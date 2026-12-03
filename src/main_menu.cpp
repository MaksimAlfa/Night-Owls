#include "main_menu.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/scene_tree.hpp>

using namespace godot;

void MainMenu::_bind_methods() {
    ClassDB::bind_method(D_METHOD("_on_start_pressed"), &MainMenu::_on_start_pressed);
    ClassDB::bind_method(D_METHOD("_on_quit_pressed"), &MainMenu::_on_quit_pressed);

    ClassDB::bind_method(D_METHOD("get_first_level_path"), &MainMenu::get_first_level_path);
    ClassDB::bind_method(D_METHOD("set_first_level_path", "p_path"), &MainMenu::set_first_level_path);
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "first_level_path", PROPERTY_HINT_FILE, "*.tscn"), "set_first_level_path", "get_first_level_path");
}

MainMenu::MainMenu() {}
MainMenu::~MainMenu() {}

void MainMenu::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) return;

    Button *start_btn = get_node<Button>("VBoxContainer/StartButton");
    if (start_btn != nullptr) {
        start_btn->connect("pressed", Callable(this, "_on_start_pressed"));
    }

    Button *quit_btn = get_node<Button>("VBoxContainer/QuitButton");
    if (quit_btn != nullptr) {
        quit_btn->connect("pressed", Callable(this, "_on_quit_pressed"));
    }
}

void MainMenu::_on_start_pressed() {
    if (!first_level_path.is_empty()) {
        get_tree()->call_deferred("change_scene_to_file", first_level_path);
    }
}

void MainMenu::_on_quit_pressed() {
    get_tree()->quit();
}

void MainMenu::set_first_level_path(const String &p_path) { first_level_path = p_path; }
String MainMenu::get_first_level_path() const { return first_level_path; }
