#include "optimizer.hpp"
#include "solver.hpp"
#include <algorithm>
#include <cmath>
#include <queue>
#include <vector>

void Optimizer::computeEnergies(Structure& structure) {
    auto& nodes = structure.getNodes();
    auto& springs = structure.getSprings();

    // Alte Energien zurücksetzen
    for (auto& n : nodes) n.energy = 0.0;
    for (auto& s : springs) s.energy = 0.0;

    for (auto& s : springs) {
        if (!s.active) continue;

        Node& ni = nodes[s.node_i];
        Node& nj = nodes[s.node_j];
        if (!ni.active || !nj.active) continue;

        ComputeMatrix Ko = Solver::computeSpringMatrix(ni, nj, s.k);

        ComputeVector u_local(4);
        u_local << ni.ux, ni.uz, nj.ux, nj.uz;

        // Verformungsenergie c = 0.5 * u^T * K_o * u
        double c = 0.5 * u_local.transpose() * Ko * u_local;
        s.energy = std::max(0.0, c);

        // Gleichmäßig auf beide Endpunkte verteilen
        ni.energy += 0.5 * s.energy;
        nj.energy += 0.5 * s.energy;
    }
}

bool Optimizer::isValidStructure(const Structure& structure) {
    const auto& nodes = structure.getNodes();
    const auto& springs = structure.getSprings();
    const int n_nodes = static_cast<int>(nodes.size());

    // Adjazenzliste für aktive Federn aufbauen
    std::vector<std::vector<int>> adj(n_nodes);
    for (const auto& s : springs) {
        if (!s.active) continue;
        if (!nodes[s.node_i].active || !nodes[s.node_j].active) continue;
        adj[s.node_i].push_back(s.node_j);
        adj[s.node_j].push_back(s.node_i);
    }

    // Startknoten für BFS finden (vorzugsweise ein aktives Lager)
    int start_node = -1;
    int total_active = 0;
    for (const auto& n : nodes) {
        if (!n.active) continue;
        total_active++;
        if (start_node == -1 && (n.fix_x || n.fix_z)) {
            start_node = n.id;
        }
    }

    if (start_node == -1 || total_active == 0) return false;

    // Breitensuche (BFS) vom Startlager aus
    std::vector<bool> visited(n_nodes, false);
    std::queue<int> q;
    q.push(start_node);
    visited[start_node] = true;
    int visited_count = 0;

    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        visited_count++;

        for (int neighbor : adj[curr]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }

    // Prüfen, ob alle aktiven Knoten erreicht wurden (Struktur fällt nicht auseinander)
    if (visited_count != total_active) return false;

    // Prüfen, ob alle Knoten mit externer Kraft erreicht wurden (mit Lager verbunden)
    for (const auto& n : nodes) {
        if (!n.active) continue;
        bool has_force = (std::abs(n.fx) > 1e-12 || std::abs(n.fz) > 1e-12);
        if (has_force && !visited[n.id]) {
            return false;
        }
    }

    return true;
}

int Optimizer::step(Structure& structure, int nodes_to_remove, double target_fraction) {
    auto& nodes = structure.getNodes();
    auto& springs = structure.getSprings();

    // 0. Soll-Masse / Volumenlimit prüfen
    const int total_nodes = static_cast<int>(nodes.size());
    const int min_nodes = static_cast<int>(total_nodes * target_fraction);

    int active_nodes = 0;
    for (const auto& n : nodes) {
        if (n.active) active_nodes++;
    }

    if (active_nodes <= min_nodes) {
        return 0; // Ziel-Massenanteil erreicht -> nichts mehr entfernen
    }

    int max_removable = active_nodes - min_nodes;
    int limit = std::min(nodes_to_remove, max_removable);

    // 1. Energien berechnen
    computeEnergies(structure);

    // 2. Kandidaten sammeln (nur aktive Knoten ohne Lager und ohne Kraft)
    std::vector<int> candidates;
    for (const auto& n : nodes) {
        if (!n.active) continue;
        bool is_support = (n.fix_x || n.fix_z);
        bool has_force = (std::abs(n.fx) > 1e-12 || std::abs(n.fz) > 1e-12);
        if (!is_support && !has_force) {
            candidates.push_back(n.id);
        }
    }

    // 3. Nach Energie aufsteigend sortieren (schwächste zuerst)
    std::sort(candidates.begin(), candidates.end(), [&](int a, int b) {
        return nodes[a].energy < nodes[b].energy;
    });

    // 4. Knoten probeweise entfernen und Strukturvalidität prüfen
    int removed = 0;
    for (int id : candidates) {
        if (removed >= limit) break;

        nodes[id].active = false;
        std::vector<int> affected_springs;
        for (auto& s : springs) {
            if (s.active && (s.node_i == id || s.node_j == id)) {
                s.active = false;
                affected_springs.push_back(s.id);
            }
        }

        if (isValidStructure(structure)) {
            nodes[id].ux = 0.0;
            nodes[id].uz = 0.0;
            nodes[id].energy = 0.0;
            removed++;
        } else {
            // Rückgängig machen: Knoten & Federn wieder aktivieren
            nodes[id].active = true;
            for (int sid : affected_springs) {
                springs[sid].active = true;
            }
        }
    }

    return removed;
}