#include <iostream>
#include <fstream>
#include "nlohmann/json.hpp"

using json = nlohmann::json;

enum type {
    FREE = 1,
    NoGo = UINT32_MAX,
    SLOW_1 = 100,
    SLOW_2 = 1000,
    SLOW_3 = 10000,
};

struct Node {
    uint16_t x, y;
    uint32_t cost {};
    bool walkable {true};

    Node(const uint16_t _x, const uint16_t _y) : x{_x}, y{_y} {};
};

struct Node_map {
    const uint8_t height, width;
    std::vector<std::vector<Node>> map {};

    Node_map(const auto& _height, const auto& _width) : height{_height}, width{_width} {
        map.resize(height, std::vector<Node>(width, Node(0, 0)));
    };
};


int main() {

    std::ifstream f(R"(C:\Software\A-Star-implementation\map.json)");
    json data = json::parse(f);
    auto& input_grid = data["grid"];

    Node_map grid(data["height"],data["width"]);


    for (int i = 0; i < grid.height; i++) {
        for (int j = 0; j < grid.width; j++) {
            Node n(i,j);
            switch (input_grid[i][j].get<int>()) {
                case 1:
                    n.cost = FREE;
                    break;
                case 2:
                    n.cost = SLOW_1;
                    break;
                case 3:
                    n.cost = SLOW_2;
                    break;
                case 4:
                    n.cost = SLOW_3;
                    break;
                case 5:
                    n.cost = NoGo;
                    n.walkable = false;
                    break;
                default:
                    break;
            }
            grid.map[i][j] = n;
        }
    }



    for (const auto& p : grid.map) {
        for (const auto q : p) {
            switch (q.cost) {
                case 1:
                    std::cout << " fr ";
                    break;
                case 100:
                    std::cout << " s2 ";
                    break;
                case 1000:
                    std::cout << " s3 ";
                    break;
                case UINT32_MAX:
                    std::cout << " no ";
                    break;
            }
        }
        std::cout << "\n";
    }

    return 0;
}