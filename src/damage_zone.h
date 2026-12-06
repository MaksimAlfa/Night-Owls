#ifndef DAMAGE_ZONE_H
#define DAMAGE_ZONE_H

#include <godot_cpp/classes/area2d.hpp>

namespace godot {

class DamageZone : public Area2D {
    GDCLASS(DamageZone, Area2D)

private:
    int damage = 20;
    double damage_cooldown = 1.0;
    double current_timer = 0.0;

protected:
    static void _bind_methods();

public:
    DamageZone();
    ~DamageZone();

    void _ready() override;
    void _physics_process(double delta) override;

    void set_damage(int p_damage);
    int get_damage() const;

    void set_damage_cooldown(double p_cd);
    double get_damage_cooldown() const;
};

} // namespace godot

#endif
