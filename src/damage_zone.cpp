#include "damage_zone.h"
#include "player.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>

using namespace godot;

void DamageZone::_bind_methods() {
    ClassDB::bind_method(D_METHOD("get_damage"), &DamageZone::get_damage);
    ClassDB::bind_method(D_METHOD("set_damage", "p_damage"), &DamageZone::set_damage);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "damage"), "set_damage", "get_damage");

    ClassDB::bind_method(D_METHOD("get_damage_cooldown"), &DamageZone::get_damage_cooldown);
    ClassDB::bind_method(D_METHOD("set_damage_cooldown", "p_cd"), &DamageZone::set_damage_cooldown);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "damage_cooldown"), "set_damage_cooldown", "get_damage_cooldown");
}

DamageZone::DamageZone() {}
DamageZone::~DamageZone() {}

void DamageZone::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) return;
    set_collision_layer(0);
    set_collision_mask(2); // Видит только Player (2-й слой)
}

void DamageZone::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) return;

    if (current_timer > 0.0) {
        current_timer -= delta;
        return;
    }

    TypedArray<Node2D> bodies = get_overlapping_bodies();
    for (int i = 0; i < bodies.size(); i++) {
        Player *player = Object::cast_to<Player>(bodies[i]);
        if (player != nullptr) {
            player->take_damage(damage);
            current_timer = damage_cooldown;
            break;
        }
    }
}

void DamageZone::set_damage(int p_damage) { damage = p_damage; }
int DamageZone::get_damage() const { return damage; }

void DamageZone::set_damage_cooldown(double p_cd) { damage_cooldown = p_cd; }
double DamageZone::get_damage_cooldown() const { return damage_cooldown; }
