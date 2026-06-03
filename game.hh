#ifndef GAME_HH
#define GAME_HH

#include <vector>
#include "coin.hh"
#include "finder.hh"
#include "mario.hh"
#include "platform.hh"
#include "window.hh"

class Game {
    Mario                 mario_;
    std::vector<Platform> platforms_;
    std::vector<Coin>     coins_;
    Finder<Platform>      platform_finder_;
    Finder<Coin>          coin_finder_;
    bool                  finished_;

    void process_keys(pro2::Window& window);
    void update_objects(pro2::Window& window);
    void update_camera(pro2::Window& window);

    // Canvis
    bool paused_;
    //

 public:
    Game(int width, int height);

    void update(pro2::Window& window);
    void paint(pro2::Window& window);

    bool is_finished() const {
        return finished_;
    }

    // Canvis
    bool is_paused() const {
        return paused_;
    }

    void paint_frame(pro2::Window& window);
    //

 private:
    static constexpr int sky_blue = 0x5c94fc;
};

#endif