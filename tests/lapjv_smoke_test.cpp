/**
 * @file lapjv_smoke_test.cpp
 * @brief Minimal executable checks for the standalone LAPJV module.
 */

#include <cmath>
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

#include "assignment_cost_matrix.h"
#include "lapjv.h"

namespace {
/**
 * @brief Checks floating-point equality for tiny deterministic tests.
 */
bool near(double lhs, double rhs) {
    return std::abs(lhs - rhs) < 1.0e-9;
}

/**
 * @brief Exhaustively computes the optimal assignment cost for small matrices.
 */
double bruteForceCost(const LAPJV::CostMatrix& costs) {
    std::vector<int> cols(costs.size());
    std::iota(cols.begin(), cols.end(), 0);

    double best = std::numeric_limits<double>::max();
    do {
        double total = 0.0;
        for (std::size_t row = 0; row < costs.size(); ++row) {
            total += costs[row][static_cast<std::size_t>(cols[row])];
        }
        best = std::min(best, total);
    } while (std::next_permutation(cols.begin(), cols.end()));
    return best;
}

/**
 * @brief Small deterministic generator to avoid test dependencies.
 */
std::uint32_t nextRand(std::uint32_t& state) {
    state = state * 1664525U + 1013904223U;
    return state;
}
} // namespace

int main() {
    LAPJV solver;
    std::vector<int> rowToCol;
    std::vector<int> colToRow;

    const LAPJV::CostMatrix costs{
        {4.0, 1.0, 3.0},
        {2.0, 0.0, 5.0},
        {3.0, 2.0, 2.0},
    };
    const double total = solver.solve(costs, rowToCol, colToRow);
    if (!near(total, 5.0) || rowToCol != std::vector<int>{1, 0, 2} ||
        colToRow != std::vector<int>{1, 0, 2}) {
        std::cerr << "Square assignment smoke test failed\n";
        return 1;
    }

    const std::vector<cv::Point2i> rows{{0, 0}, {10, 0}, {30, 0}};
    const std::vector<cv::Point2i> cols{{1, 0}, {11, 0}};
    const PaddedCostMatrix padded = buildPaddedPointDistanceCostMatrix(rows, cols);
    const double paddedTotal = solver.solve(padded.costs, rowToCol, colToRow);
    const std::vector<int> trimmedRows =
        trimRowAssignments(rowToCol, padded.originalRows, padded.originalCols);
    const std::vector<int> trimmedCols =
        trimColumnAssignments(colToRow, padded.originalRows, padded.originalCols);

    if (!near(paddedTotal, 2.0) || trimmedRows != std::vector<int>{0, 1, -1} ||
        trimmedCols != std::vector<int>{0, 1}) {
        std::cerr << "Padded point assignment smoke test failed\n";
        return 1;
    }

    std::uint32_t state = 1U;
    for (int dim = 2; dim <= 5; ++dim) {
        for (int trial = 0; trial < 50; ++trial) {
            LAPJV::CostMatrix randomCosts(
                static_cast<std::size_t>(dim),
                std::vector<double>(static_cast<std::size_t>(dim), 0.0));
            for (std::vector<double>& row : randomCosts) {
                for (double& cost : row) {
                    cost = static_cast<double>(nextRand(state) % 101U) - 20.0;
                }
            }

            const double solverCost = solver.solve(randomCosts, rowToCol, colToRow);
            const double expectedCost = bruteForceCost(randomCosts);
            if (!near(solverCost, expectedCost)) {
                std::cerr << "Random brute-force comparison failed\n";
                return 1;
            }
        }
    }

    return 0;
}
