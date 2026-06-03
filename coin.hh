#ifndef COIN_HH
#define COIN_HH

#include <iostream>
#include <vector>
#include "window.hh"

class Coin {
 private:
    pro2::Pt pos_;
    int      frame;
    int      FRAMES_PER_IMG = 4, anim_step = 1;
    bool     claimed = false;

 public:
    Coin(pro2::Pt pos) : pos_(pos), frame(0), claimed(false), anim_step(1) {}

    void paint(pro2::Window& window);

    pro2::Pt pos() const {
        return pos_;
    }

    void set_y(int y) {
        pos_.y = y;
    }

    bool is_claimed() const{
        return claimed;
    }

    bool has_been_claimed(pro2::Pt p, int H_SIZE, int V_SIZE) {
        if (p.x >= pos_.x - (coin_sprite_normal_[0].size() + H_SIZE) &&
            p.x <= pos_.x + (coin_sprite_normal_[0].size() + H_SIZE)) {
            if (p.y >= pos_.y - (coin_sprite_normal_.size() + V_SIZE) &&
                p.y <= pos_.y + (coin_sprite_normal_.size() + V_SIZE)) {
                claimed = true;
            }
        }
        return claimed;
    }

    pro2::Rect get_rect() const{
        return {pos_.x - coin_sprite_normal_[0].size(), pos_.y + coin_sprite_normal_.size(),
                pos_.x + coin_sprite_normal_[0].size(), pos_.y - coin_sprite_normal_.size()};
    }

    pro2::Pt get_chunk() const{
        return {pos_.x & ~(512 - 1), pos_.y & ~(512 - 1)};
    }

 private:
    void                                                    update();
    static const std::vector<std::vector<std::vector<int>>> coin_sprite_normal_;
};

#endif