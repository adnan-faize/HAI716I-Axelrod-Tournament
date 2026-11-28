#include <algorithm>
#include <stdexcept>
#include <vector>

#include <shared/types.hpp>
#include <simulation/grid.hpp>

Grid::Grid(int n) : m_n(n), m_obstacles(n * n, false) {}

int Grid::size() const { return m_n; }

bool Grid::in_bounds(position pos) const {
    return pos.x >= 0 && pos.x < m_n && pos.y >= 0 && pos.y < m_n;
}

int Grid::to_index(position pos) const {
    return pos.x * m_n + pos.y;
}

position Grid::from_index(int index) const {
    return {
        .x = index / m_n,
        .y = index % m_n
    };
}

bool Grid::is_obstacle(position pos) const {
    if (!in_bounds(pos)) { return true; }
    return m_obstacles[to_index(pos)];
}

void Grid::set_obstacle(position pos, bool blocked) {
    if (in_bounds(pos)) {
        m_obstacles[to_index(pos)] = blocked;
    }
}

int Grid::free_cell_count() const {
    return static_cast<int>(std::count(m_obstacles.begin(), m_obstacles.end(), false));
}

position Grid::random_free_cell(std::mt19937& rng) const {
    int count = 0;
    int chosen = -1;
    for (int i = 0; i < m_n * m_n; ++i) {
        if (!m_obstacles[i]) {
            ++count;
            std::uniform_int_distribution<int> dist(0, count - 1);
            if (dist(rng) == 0) {
                chosen = i;
            }
        }
    }
    if (chosen == -1) {
        throw std::runtime_error("Grid has no free cells");
    }
    return from_index(chosen);
}
