#include "game.hh"
#include <set>
#include "assert.hh"
#include "utils.hh"
using namespace pro2;

Game::Game(int width, int height)
    : mario_({width / 2, 150}, Keys::Space, Keys::Left, Keys::Right),
      platforms_{
          Platform(100, 300, 200, 211),
          Platform(0, 200, 250, 261),
          Platform(250, 400, 150, 161),
      },
      finished_(false),
      // Canvis
      paused_(false)
//
{
    assert(width > 0 && height > 0, "L'amplada i l'alcada del joc han de ser positives.");
    for (int i = 1; i < 200; i++) {
        platforms_.push_back(Platform(250 + i * 200, 400 + i * 200, 150, 161));
        coins_.push_back(Coin(Pt{((250 + i * 200) + (400 + i * 200)) / 2, 150}));
    }
    platform_finder_ = Finder(platforms_);
    coin_finder_ = Finder(coins_);
}

void Game::process_keys(pro2::Window& window) {
    if (window.is_key_down(Keys::Escape)) {
        finished_ = true;
        return;
    }
    // Canvis
    else if (window.was_key_pressed('P')) {
        paused_ = !paused_;
        return;
    }
    //
}

void Game::update_objects(pro2::Window& window) {
    mario_.update(window, platforms_, coins_);
}

void Game::update_camera(pro2::Window& window) {
    const Pt pos = mario_.pos();
    const Pt cam = window.camera_center();

    const int left = cam.x - window.width() / 4;
    const int right = cam.x + window.width() / 4;
    const int top = cam.y - window.height() / 4;
    const int bottom = cam.y + window.height() / 4;

    int dx = 0, dy = 0;
    if (pos.x > right) {
        dx = pos.x - right;
    } else if (pos.x < left) {
        dx = pos.x - left;
    }
    if (pos.y < top) {
        dy = pos.y - top;
    } else if (pos.y > bottom) {
        dy = pos.y - bottom;
    }
    window.move_camera({dx, dy});
}

void Game::update(pro2::Window& window) {
    process_keys(window);
    if (!paused_) {
        update_objects(window);
        update_camera(window);
    }
}

void Game::paint(pro2::Window& window) {
    window.clear(sky_blue);
    pro2::Rect cam = {
        window.camera_center().x - (window.width() / 2),
        window.camera_center().y - (window.height() / 2),
        window.camera_center().x + (window.width() / 2),
        window.camera_center().y + (window.height() / 2),
    };
    std::set<Platform *> plataformes = platform_finder_.query(cam);
    for (auto it = plataformes.begin(); it != plataformes.end(); it++) {
        (*it)->paint(window);
        if (window.frame_count() % 8 <= 3) {
            paint_rect(window, (*it)->get_rect(), pro2::yellow);
        }
    }

    std::set<Coin *> monedes = coin_finder_.query(cam);
    for (auto it = monedes.begin(); it != monedes.end(); it++) {
        if (!(*it)->is_claimed()) {
            (*it)->paint(window);
        }
    }
    mario_.paint(window);
    paint_frame(window);
}

void Game::paint_frame(pro2::Window& window) {
    int xini = window.camera_center().x - window.width() / 2;
    int xfin = xini + window.width() - 1;
    int yini = window.camera_center().y - window.height() / 2;
    int yfin = yini + window.height() - 1;
    paint_hline(window, xini, xfin, yini);
    paint_hline(window, xini, xfin, yfin);
    paint_vline(window, xini, yini, yfin);
    paint_vline(window, xfin, yini, yfin);
}