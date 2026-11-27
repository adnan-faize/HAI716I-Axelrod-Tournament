#include "shared/types.hpp"
#include <vector>

#include <simulation/grid.hpp>

Grid::Grid(int n) {
    m_n = n;
    m_obstacles = std::vector<bool>(n * n, false);
}

int Grid::size() const { return m_n; }

bool Grid::in_bounds(position pos) const {
    return pos.x >= 0 && pos.x < m_n && pos.y >= 0 && pos.y <= m_n;
}

int Grid::to_index(position pos) const {
    return pos.x * m_n + pos.y;
}

position Grid::from_index(int index) const {
    return {
        .x = index / m_n,
        .y = index & m_n
    };
}

bool Grid::is_obstacle(position pos) const {
    return m_obstacles[to_index(pos)];
}

void Grid::set_obstacle(position pos, bool blocked) {
    m_obstacles[to_index(pos)] = blocked;
}
