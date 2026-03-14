#include "coin.hh"
#include "utils.hh"
using namespace std;
using namespace pro2;

const int _ = -1;
const int b = 0x5e6ddc;
const int y = pro2::yellow;
const int h = pro2::black;
const int w = pro2::white;
const int g = 0x00ffcc00;

// clang-format off
const vector<vector<vector<int>>> Coin::coin_sprite_normal_ = {

    // Frame 1 - moneda frontal
    {
        {_, _, _, g, g, g, g, g, _, _, _, _},
        {_, _, g, y, y, y, y, y, g, _, _, _},
        {_, g, y, y, y, y, y, y, y, g, _, _},
        {_, g, y, y, w, y, y, y, y, g, _, _},
        {_, g, y, y, y, y, y, y, y, g, _, _},
        {_, _, g, y, y, y, y, y, g, _, _, _},
        {_, _, _, g, g, g, g, g, _, _, _, _},
    },

    // Frame 2 - ligeramente girada
    {
        {_, _, _, _, g, g, g, g, _, _, _, _},
        {_, _, _, g, y, y, y, g, _, _, _, _},
        {_, _, g, y, y, y, y, y, g, _, _, _},
        {_, _, g, y, y, w, y, y, g, _, _, _},
        {_, _, g, y, y, y, y, y, g, _, _, _},
        {_, _, _, g, y, y, y, g, _, _, _, _},
        {_, _, _, _, g, g, g, g, _, _, _, _},
    },

    // Frame 3 - casi de perfil
    {
        {_, _, _, _, _, g, g, _, _, _, _, _},
        {_, _, _, _, g, y, g, _, _, _, _, _},
        {_, _, _, g, y, y, y, g, _, _, _, _},
        {_, _, _, g, y, w, y, g, _, _, _, _},
        {_, _, _, g, y, y, y, g, _, _, _, _},
        {_, _, _, _, g, y, g, _, _, _, _, _},
        {_, _, _, _, _, g, g, _, _, _, _, _},
    },

    // Frame 4 - perfil (muy fina)
    {
        {_, _, _, _, _, g, _, _, _, _, _, _},
        {_, _, _, _, g, y, _, _, _, _, _, _},
        {_, _, _, _, g, y, _, _, _, _, _, _},
        {_, _, _, _, g, w, _, _, _, _, _, _},
        {_, _, _, _, g, y, _, _, _, _, _, _},
        {_, _, _, _, g, y, _, _, _, _, _, _},
        {_, _, _, _, _, g, _, _, _, _, _, _},
    },
};
// clang-format on

void Coin::paint(pro2::Window& window) {
    Coin::update();
    const Pt top_left = {pos_.x - 6, pos_.y - 15};
    paint_sprite(window, top_left, coin_sprite_normal_[frame / FRAMES_PER_IMG], anim_step < 0);
}

void Coin::update() {
    frame += anim_step;
    if (frame >= coin_sprite_normal_.size() * FRAMES_PER_IMG) {
        anim_step = -anim_step;
        frame += anim_step;
    }
}