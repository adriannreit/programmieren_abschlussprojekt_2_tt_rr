#include "solver.hpp"
#include <cmath>

ComputeMatrix Solver::kroneckerProd(const ComputeMatrix& K, const ComputeMatrix& O) {
    ComputeMatrix result(2 * K.rows(), 2 * K.cols());

    for (Eigen::Index i = 0; i < K.rows(); ++i) {
        for (Eigen::Index j = 0; j < K.cols(); ++j) {
            result.block<2, 2>(2 * i, 2 * j) = K(i, j) * O;
        }
    }

    return result;
}

ComputeMatrix Solver::computeSpringMatrix(const Node& ni, const Node& nj, double k) {
    ComputeVector e_n(2);
    e_n << (nj.x - ni.x), (nj.z - ni.z);
    e_n.normalize();

    ComputeMatrix O = e_n * e_n.transpose();

    ComputeMatrix K(2, 2);
    K <<  k, -k,
         -k,  k;

    return kroneckerProd(K, O);
}

bool Solver::solve(Structure& structure, double eps) {
    auto& nodes = structure.getNodes();
    const auto& springs = structure.getSprings();

    const int n_nodes = static_cast<int>(nodes.size());
    const int n_dofs = 2 * n_nodes;

    structure.resetResults();

    // 1. Globale Steifigkeitsmatrix K_g und Kraftvektor F initialisieren
    ComputeMatrix Kg = ComputeMatrix::Zero(n_dofs, n_dofs);
    ComputeVector F = ComputeVector::Zero(n_dofs);

    // 2. Alle aktiven Federn per Superposition in K_g eintragen
    for (const auto& s : springs) {
        if (!s.active) continue;

        const Node& ni = nodes[s.node_i];
        const Node& nj = nodes[s.node_j];
        if (!ni.active || !nj.active) continue;

        ComputeMatrix Ko = computeSpringMatrix(ni, nj, s.k);

        int dof[4] = {
            2 * s.node_i,     // ux_i
            2 * s.node_i + 1, // uz_i
            2 * s.node_j,     // ux_j
            2 * s.node_j + 1  // uz_j
        };

        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                Kg(dof[r], dof[c]) += Ko(r, c);
            }
        }
    }

    // 3. Kraftvektor und Liste der gesperrten Freiheitsgrade aufbauen
    std::vector<int> u_fixed_idx;
    for (int i = 0; i < n_nodes; ++i) {
        if (!nodes[i].active) {
            u_fixed_idx.push_back(2 * i);
            u_fixed_idx.push_back(2 * i + 1);
            continue;
        }

        F(2 * i)     = nodes[i].fx;
        F(2 * i + 1) = nodes[i].fz;

        if (nodes[i].fix_x) u_fixed_idx.push_back(2 * i);
        if (nodes[i].fix_z) u_fixed_idx.push_back(2 * i + 1);
    }

    // 4. Randbedingungen einarbeiten (wie im Beispiel)
    for (int d : u_fixed_idx) {
        Kg.row(d).setZero();
        Kg.col(d).setZero();
        Kg(d, d) = 1.0;
        F(d) = 0.0;
    }

    // 5. Lösen: Ku = f -> ggf. mit Regularisierung neu versuchen
    ComputeVector u = Kg.ldlt().solve(F);
    if (!u.allFinite()) {
        Kg.diagonal().array() += eps;
        u = Kg.ldlt().solve(F);
    }

    if (!u.allFinite()) {
        return false;
    }

    // Feste Verschiebungen exakt auf 0 setzen
    for (int d : u_fixed_idx) {
        u(d) = 0.0;
    }

    // 6. Ergebnisse in die Knoten zurückschreiben
    for (int i = 0; i < n_nodes; ++i) {
        if (!nodes[i].active) continue;
        nodes[i].ux = u(2 * i);
        nodes[i].uz = u(2 * i + 1);
    }

    return true;
}