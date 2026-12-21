#include "game.h"

#include <godot_cpp/classes/box_mesh.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/capsule_mesh.hpp>
#include <godot_cpp/classes/directional_light3d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/sphere_mesh.hpp>
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/variant/callable_method_pointer.hpp>

using namespace godot;

static const int AGES[] = {5, 8, 12, 15, 18};
static const float HEIGHTS[] = {1.1f, 1.3f, 1.5f, 1.7f, 1.8f};

Node3D *ParableGame::make_person(const String &path, float height, float x) {
    Node3D *root = memnew(Node3D);
    add_child(root);
    root->set_position(Vector3(x, 0, 0));
    ResourceLoader *loader = ResourceLoader::get_singleton();
    if (loader->exists(path)) {
        Ref<PackedScene> scene = loader->load(path);
        if (scene.is_valid()) {
            root->add_child(scene->instantiate());
            root->set_rotation_degrees(Vector3(0, 90, 0));
            return root;
        }
    }
    Ref<CapsuleMesh> mesh;
    mesh.instantiate();
    mesh->set_height(height);
    mesh->set_radius(height * 0.15f);
    MeshInstance3D *body = memnew(MeshInstance3D);
    body->set_mesh(mesh);
    body->set_position(Vector3(0, height / 2, 0));
    root->add_child(body);
    return root;
}

void ParableGame::play(Node3D *person, const String &animation) {
    TypedArray<Node> players = person->find_children("*", "AnimationPlayer", true, false);
    if (players.is_empty()) {
        return;
    }
    AnimationPlayer *player = Object::cast_to<AnimationPlayer>(players[0]);
    if (player && player->has_animation(animation)) {
        player->play(animation);
    }
}

void ParableGame::_ready() {
    Camera3D *camera = memnew(Camera3D);
    camera->set_position(Vector3(0, 1.8f, 5));
    camera->set_rotation_degrees(Vector3(-8, 0, 0));
    add_child(camera);

    DirectionalLight3D *light = memnew(DirectionalLight3D);
    light->set_rotation_degrees(Vector3(-45, -30, 0));
    add_child(light);

    Ref<BoxMesh> ground_mesh;
    ground_mesh.instantiate();
    ground_mesh->set_size(Vector3(12, 0.2f, 4));
    MeshInstance3D *ground = memnew(MeshInstance3D);
    ground->set_mesh(ground_mesh);
    ground->set_position(Vector3(0, -0.1f, 0));
    add_child(ground);

    Ref<SphereMesh> stone_mesh;
    stone_mesh.instantiate();
    stone_mesh->set_radius(0.2f);
    stone_mesh->set_height(0.25f);
    stone = memnew(MeshInstance3D);
    stone->set_mesh(stone_mesh);
    stone->set_position(Vector3(0.9f, 0.12f, 0));
    add_child(stone);

    father = make_person("res://assets/pere.glb", 1.8f, -1.2f);
    child = make_person("res://assets/fils_5.glb", HEIGHTS[0], 0.2f);

    CanvasLayer *layer = memnew(CanvasLayer);
    add_child(layer);
    VBoxContainer *box = memnew(VBoxContainer);
    layer->add_child(box);
    box->set_anchors_and_offsets_preset(Control::PRESET_BOTTOM_WIDE, Control::PRESET_MODE_MINSIZE, 32);
    box->set_v_grow_direction(Control::GROW_DIRECTION_BEGIN);

    status = memnew(Label);
    status->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);
    status->set_autowrap_mode(TextServer::AUTOWRAP_WORD_SMART);
    status->add_theme_font_size_override("font_size", 32);
    box->add_child(status);

    clear_button = memnew(Button);
    clear_button->set_text(String::utf8("Enlever la pierre"));
    try_button = memnew(Button);
    try_button->set_text(String::utf8("Le laisser essayer"));
    for (Button *button : {clear_button, try_button}) {
        button->set_custom_minimum_size(Vector2(0, 110));
        button->add_theme_font_size_override("font_size", 32);
        box->add_child(button);
    }
    clear_button->connect("pressed", callable_mp(this, &ParableGame::clear_stone));
    try_button->connect("pressed", callable_mp(this, &ParableGame::let_try));

    refresh(String::utf8("Une pierre sur le chemin."));
}

void ParableGame::refresh(const String &message) {
    status->set_text(String::utf8("Âge : ") + String::num_int64(AGES[step]) + "   Chutes : " + String::num_int64(falls) + "\n" + message);
}

void ParableGame::clear_stone() {
    stone->set_visible(false);
    play(child, "marcher");
    advance();
}

void ParableGame::let_try() {
    falls++;
    fall_time = 1.5;
    clear_button->set_disabled(true);
    try_button->set_disabled(true);
    play(child, "tomber");
    refresh(String::utf8("Il tombe… et se relève."));
}

void ParableGame::_process(double delta) {
    if (fall_time <= 0.0) {
        return;
    }
    fall_time -= delta;
    double tilt = fall_time > 0.0 ? Math::sin((1.5 - fall_time) / 1.5 * 3.14159265358979) * -80.0 : 0.0;
    Vector3 rotation = child->get_rotation_degrees();
    rotation.z = tilt;
    child->set_rotation_degrees(rotation);
    if (fall_time <= 0.0) {
        play(child, "relever");
        clear_button->set_disabled(false);
        try_button->set_disabled(false);
        advance();
    }
}

void ParableGame::advance() {
    if (finished) {
        return;
    }
    if (step == 4) {
        finished = true;
        clear_button->set_visible(false);
        try_button->set_visible(false);
        return;
    }
    step++;
    child->queue_free();
    child = make_person("res://assets/fils_" + String::num_int64(AGES[step]) + ".glb", HEIGHTS[step], 0.2f);
    stone->set_visible(true);
    if (step < 4) {
        refresh(String::utf8("Une nouvelle pierre."));
        return;
    }
    finished = true;
    stone->set_scale(Vector3(3, 6, 3));
    stone->set_position(Vector3(1.4f, 0.7f, 0));
    clear_button->set_visible(false);
    try_button->set_visible(false);
    refresh(falls >= 2 ? String::utf8("Le rocher ne l’arrête pas.") : String::utf8("Il reste bloqué devant le rocher."));
}
