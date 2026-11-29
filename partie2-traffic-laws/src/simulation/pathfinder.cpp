#include <queue>
#include <vector>

#include <shared/types.hpp>
#include <simulation/pathfinder.hpp>

namespace {

    position bfs_next_step(
        const Grid& grid,
        position start,
        position goal,
        const Law& law,
        const std::vector<bool>* occupied
    ) {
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
                if (occupied && (*occupied)[v_idx]) { continue; }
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

}

position Pathfinder::next_step(
    const Grid& grid,
    position start,
    position goal,
    const Law& law,
    const std::vector<bool>* occupied
) {
    if (start == goal) { return start; }

    if (occupied) {
        position detoured = bfs_next_step(grid, start, goal, law, occupied);
        if (detoured != start) {
            return detoured;
        }

        // If no full path around occupied cells exists, step onto any free legal neighbor
        // to break head-on deadlocks rather than staying stuck.
        for (const position& v : law.legal_moves(grid, start)) {
            if (!(*occupied)[grid.to_index(v)]) {
                return v;
            }
        }
    }

    return bfs_next_step(grid, start, goal, law, nullptr);
}
