#include "structure.hpp"
#include <cmath>
#include <stdexcept>

Structure::Structure(int width, int height)
    : width_(width), height_(height) {
    if (width < 2 || height < 2) {
        throw std::invalid_argument("Bauraum muss mindestens 2x2 Knoten groß sein.");
    }
    buildGrid();
}

int Structure::getNodeIndex(int x, int z) const {
    return z * width_ + x;
}

void Structure::buildGrid() {
    nodes_.clear();
    springs_.clear();

    // 1. Alle Knoten (Massenpunkte) anlegen
    int node_id = 0;
    for (int z = 0; z < height_; ++z) {
        for (int x = 0; x < width_; ++x) {
            Node n;
            n.id = node_id++;
            n.x = static_cast<double>(x);
            n.z = static_cast<double>(z);
            nodes_.push_back(n);
        }
    }

    // 2. Alle Federn anlegen (horizontal, vertikal, beide Diagonalen)
    const double k_straight = 1.0;
    const double k_diag = 1.0 / std::sqrt(2.0);
    int spring_id = 0;

    auto addSpring = [&](int i, int j, double k) {
        Spring s;
        s.id = spring_id++;
        s.node_i = i;
        s.node_j = j;
        s.k = k;
        springs_.push_back(s);
    };

    for (int z = 0; z < height_; ++z) {
        for (int x = 0; x < width_; ++x) {
            int current = getNodeIndex(x, z);

            // Horizontal nach rechts
            if (x + 1 < width_) {
                addSpring(current, getNodeIndex(x + 1, z), k_straight);
            }
            // Vertikal nach unten
            if (z + 1 < height_) {
                addSpring(current, getNodeIndex(x, z + 1), k_straight);
            }
            // Diagonal nach rechts unten
            if (x + 1 < width_ && z + 1 < height_) {
                addSpring(current, getNodeIndex(x + 1, z + 1), k_diag);
            }
            // Diagonal nach links unten
            if (x - 1 >= 0 && z + 1 < height_) {
                addSpring(current, getNodeIndex(x - 1, z + 1), k_diag);
            }
        }
    }
}

void Structure::setSupport(int x, int z, bool fix_x, bool fix_z) {
    if (x < 0 || x >= width_ || z < 0 || z >= height_) return;
    int idx = getNodeIndex(x, z);
    nodes_[idx].fix_x = fix_x;
    nodes_[idx].fix_z = fix_z;
}

void Structure::setForce(int x, int z, double fx, double fz) {
    if (x < 0 || x >= width_ || z < 0 || z >= height_) return;
    int idx = getNodeIndex(x, z);
    nodes_[idx].fx = fx;
    nodes_[idx].fz = fz;
}

void Structure::deactivateNode(int node_id) {
    if (node_id < 0 || node_id >= static_cast<int>(nodes_.size())) return;
    nodes_[node_id].active = false;
    nodes_[node_id].ux = 0.0;
    nodes_[node_id].uz = 0.0;
    nodes_[node_id].energy = 0.0;

    // Alle angeschlossenen Federn ebenfalls deaktivieren
    for (auto& s : springs_) {
        if (s.node_i == node_id || s.node_j == node_id) {
            s.active = false;
            s.energy = 0.0;
        }
    }
}

void Structure::resetResults() {
    for (auto& n : nodes_) {
        n.ux = 0.0;
        n.uz = 0.0;
        n.energy = 0.0;
    }
    for (auto& s : springs_) {
        s.energy = 0.0;
    }
}