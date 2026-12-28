#ifndef SOLVER_HPP
#define SOLVER_HPP

#include <vector>
#include <Eigen/Dense>
#include "structure.hpp"

using ComputeMatrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
using ComputeVector = Eigen::VectorXd;

class Solver {
public:
    // Berechnet das Kronecker-Produkt K ⊗ O (aus der Beispielimplementierung)
    static ComputeMatrix kroneckerProd(const ComputeMatrix& K, const ComputeMatrix& O);

    // Berechnet die Element-Steifigkeitsmatrix K_o einer einzelnen Feder (4x4)
    static ComputeMatrix computeSpringMatrix(const Node& ni, const Node& nj, double k);

    // Löst K_g * u = F für die gesamte Struktur und schreibt ux, uz in die Knoten
    static bool solve(Structure& structure, double eps = 1e-9);
};

#endif // SOLVER_HPP