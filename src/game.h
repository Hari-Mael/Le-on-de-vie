#pragma once
#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/mesh.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/node3d.hpp>

class ParableGame : public godot::Node3D {
    GDCLASS(ParableGame, godot::Node3D)

public:
    void _ready() override;
    void _process(double delta) override;

protected:
    static void _bind_methods() {}

private:
    godot::Node3D *father = nullptr;
    godot::Node3D *child = nullptr;
    godot::MeshInstance3D *stone = nullptr;
    godot::Label *status = nullptr;
    godot::Button *clear_button = nullptr;
    godot::Button *try_button = nullptr;
    godot::Button *restart_button = nullptr;
    int step = 0;
    int falls = 0;
    double fall_time = 0.0;
    bool finished = false;

    godot::Node3D *make_person(const godot::String &path, float height, float x, const godot::Color &shirt);
    void add_part(godot::Node3D *parent, const godot::Ref<godot::Mesh> &mesh, const godot::Vector3 &position, const godot::Color &color);
    void add_limb(godot::Node3D *parent, float length, float radius, const godot::Vector3 &position, const godot::Color &color);
    void restart();
    void play(godot::Node3D *person, const godot::String &animation);
    void clear_stone();
    void let_try();
    void advance();
    void refresh(const godot::String &message);
};
