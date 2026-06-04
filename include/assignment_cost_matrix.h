/**
 * @file assignment_cost_matrix.h
 * @brief Cost-matrix helpers for rectangular point assignment problems.
 */

#pragma once

#include <cstddef>
#include <vector>

#include <opencv2/core/types.hpp>

#include "lapjv.h"

/**
 * @brief Rectangular problem metadata plus square padded costs.
 */
struct PaddedCostMatrix {
    LAPJV::CostMatrix costs;
    std::size_t originalRows = 0;
    std::size_t originalCols = 0;
};

/**
 * @brief Builds row-to-column Euclidean distance costs for 2D points.
 */
[[nodiscard]] LAPJV::CostMatrix buildPointDistanceCostMatrix(
    const std::vector<cv::Point2i>& rows,
    const std::vector<cv::Point2i>& cols);

/**
 * @brief Pads a rectangular cost matrix to square dimensions.
 * @param costMatrix Rectangular row-major input matrix.
 * @param padValue Value used for dummy rows/columns.
 * @return Square matrix with original dimensions recorded.
 */
[[nodiscard]] PaddedCostMatrix padToSquare(
    const LAPJV::CostMatrix& costMatrix,
    LAPJV::Cost padValue = 0.0);

/**
 * @brief Builds and zero-pads a point-distance assignment problem.
 */
[[nodiscard]] PaddedCostMatrix buildPaddedPointDistanceCostMatrix(
    const std::vector<cv::Point2i>& rows,
    const std::vector<cv::Point2i>& cols,
    LAPJV::Cost padValue = 0.0);

/**
 * @brief Maps assignments to dummy columns back to -1.
 */
[[nodiscard]] std::vector<int> trimRowAssignments(
    const std::vector<int>& rowToCol,
    std::size_t originalRows,
    std::size_t originalCols);

/**
 * @brief Maps assignments to dummy rows back to -1.
 */
[[nodiscard]] std::vector<int> trimColumnAssignments(
    const std::vector<int>& colToRow,
    std::size_t originalRows,
    std::size_t originalCols);
