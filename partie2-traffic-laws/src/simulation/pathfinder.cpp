#include <queue>
#include <vector>

#include <shared/types.hpp>

#include <simulation/pathfinder.hpp>

position Pathfinder::next_step(const Grid& grid, position start, position goal, const Law& law) {
    if (start == goal) { return start; }

    const int total_cells = grid.size() * grid.size();
    const int start_index = grid.to_index(start);
    const int goal_index = grid.to_index(goal);

    std::vector<int> parent(total_cells, -1);
    std::queue<int> q;

    parent[start_index] = start_index;
    q.push(start_index);

    while (!q.empty()) {
        int u_idx = q.front();
        q.pop();

        if (u_idx == goal_index) { break; }

        position u = grid.from_index(u_idx);
        for (const position& v : law.legal_moves(grid, u)) {
            int v_idx = grid.to_index(v);
            if (parent[v_idx] == -1) {
                parent[v_idx] = u_idx;
                q.push(v_idx);
            }
        }
    }

    if (parent[goal_index] == -1) {
        return start;
    }

    int curr = goal_index;
    while (parent[curr] != start_index) {
        curr = parent[curr];
    }
    return grid.from_index(curr);
}
