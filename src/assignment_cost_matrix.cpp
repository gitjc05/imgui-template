/**
 * @file assignment_cost_matrix.cpp
 * @brief Rectangular point assignment cost helpers.
 */

#include "assignment_cost_matrix.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
/**
 * @brief Returns the common row width or throws on ragged input.
 */
std::size_t rectangularColumnCount(const LAPJV::CostMatrix& costMatrix) {
    if (costMatrix.empty()) {
        return 0;
    }

    const std::size_t cols = costMatrix.front().size();
    for (const std::vector<LAPJV::Cost>& row : costMatrix) {
        if (row.size() != cols) {
            throw std::invalid_argument("Cost matrix rows must have equal length");
        }
    }
    return cols;
}
} // namespace

LAPJV::CostMatrix buildPointDistanceCostMatrix(
    const std::vector<cv::Point2i>& rows,
    const std::vector<cv::Point2i>& cols) {
    LAPJV::CostMatrix costs(rows.size(), std::vector<LAPJV::Cost>(cols.size(), 0.0));
    for (std::size_t row = 0; row < rows.size(); ++row) {
        for (std::size_t col = 0; col < cols.size(); ++col) {
            const double dx = static_cast<double>(rows[row].x - cols[col].x);
            const double dy = static_cast<double>(rows[row].y - cols[col].y);
            costs[row][col] = std::hypot(dx, dy);
        }
    }
    return costs;
}

PaddedCostMatrix padToSquare(const LAPJV::CostMatrix& costMatrix, LAPJV::Cost padValue) {
    const std::size_t rows = costMatrix.size();
    const std::size_t cols = rectangularColumnCount(costMatrix);
    const std::size_t dim = std::max(rows, cols);

    PaddedCostMatrix padded{
        .costs = LAPJV::CostMatrix(dim, std::vector<LAPJV::Cost>(dim, padValue)),
        .originalRows = rows,
        .originalCols = cols,
    };

    for (std::size_t row = 0; row < rows; ++row) {
        for (std::size_t col = 0; col < cols; ++col) {
            padded.costs[row][col] = costMatrix[row][col];
        }
    }
    return padded;
}

PaddedCostMatrix buildPaddedPointDistanceCostMatrix(
    const std::vector<cv::Point2i>& rows,
    const std::vector<cv::Point2i>& cols,
    LAPJV::Cost padValue) {
    return padToSquare(buildPointDistanceCostMatrix(rows, cols), padValue);
}

std::vector<int> trimRowAssignments(
    const std::vector<int>& rowToCol,
    std::size_t originalRows,
    std::size_t originalCols) {
    std::vector<int> trimmed(originalRows, -1);
    for (std::size_t row = 0; row < originalRows && row < rowToCol.size(); ++row) {
        const int col = rowToCol[row];
        if (col >= 0 && static_cast<std::size_t>(col) < originalCols) {
            trimmed[row] = col;
        }
    }
    return trimmed;
}

std::vector<int> trimColumnAssignments(
    const std::vector<int>& colToRow,
    std::size_t originalRows,
    std::size_t originalCols) {
    std::vector<int> trimmed(originalCols, -1);
    for (std::size_t col = 0; col < originalCols && col < colToRow.size(); ++col) {
        const int row = colToRow[col];
        if (row >= 0 && static_cast<std::size_t>(row) < originalRows) {
            trimmed[col] = row;
        }
    }
    return trimmed;
}
