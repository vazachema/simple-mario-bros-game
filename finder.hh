#include <iostream>
#include <map>
#include <set>
#include <vector>

template <typename T>
class Finder {
    std::map<pro2::Pt, std::set<T *>> chunks;
    std::map<T *, pro2::Pt>           where_is;

 public:
    Finder() {}

    Finder(std::vector<T>& objects) {
        for (T& obj : objects) {
            add(&obj);
        }
    }

    void add(T *t) {
        pro2::Rect r = t->get_rect();

        int x0 = r.left / 512;
        int x1 = (r.right - 1) / 512;
        int y0 = r.top / 512;
        int y1 = (r.bottom - 1) / 512;

        for (int x = x0; x <= x1; ++x) {
            for (int y = y0; y <= y1; ++y) {
                pro2::Pt c = {x * 512, y * 512};
                chunks[c].insert(t);
            }
        }

        where_is[t] = t->get_chunk();
    }

    void update(T *t) {
        remove(t);
        add(t);
    }

    void remove(T *t) {
        pro2::Pt c = where_is[t];
        chunks[c].erase(t);
        where_is.erase(t);
    }

    /**
     * @brief Retorna el conjunt d'objectes amb rectangles total o
     *        parcialment dins de `rect`.
     *
     * Si el nombre de rectangles del contenidor és `n`, el cost
     * de l'algorisme ha de ser O(log n).
     *
     * @param rect El rectangle de cerca
     *
     * @returns Un conjunt de punters a objectes que tenen un rectangle
     *          parcial o totalment dins de `rect`
     */
    std::set<T *> query(pro2::Rect rect) {
        std::set<T *> result;

        int x0 = rect.left / 512;
        int x1 = rect.right / 512;
        int y0 = rect.top / 512;
        int y1 = rect.bottom / 512;

        for (int x = x0; x <= x1; ++x) {
            for (int y = y0; y <= y1; ++y) {
                pro2::Pt c = {x * 512, y * 512};

                auto it = chunks.find(c);
                if (it != chunks.end()) {
                    result.insert(it->second.begin(), it->second.end());
                }
            }
        }

        return result;
    }
};
