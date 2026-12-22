#pragma once

#include <Eigen/Core>

// Compare coefficients with the absolute tolerance used by the original tests.
template <class A, class B>
bool matrixNear(const Eigen::MatrixBase<A>& a, const Eigen::MatrixBase<B>& b,
                double tolerance = 1e-10) {
  if (a.rows() != b.rows() || a.cols() != b.cols()) return false;
  return ((a - b).array().abs() <= tolerance).all();
}
