#include <iostream>
#include "structure.hpp"
#include "solver.hpp"
#include "optimizer.hpp"

int main() {
    Structure s(5, 3);
    s.setSupport(0, 0, true, true);   // Festlager links oben
    s.setSupport(0, 2, true, true);   // Festlager links unten
    s.setForce(4, 2, 0.0, 1.0);       // Kraft rechts unten nach unten

    for (int iter = 0; iter < 5; ++iter) {
        if (!Solver::solve(s)) {
            std::cout << "Solver fehlgeschlagen!\n";
            break;
        }
        int removed = Optimizer::step(s, 1);
        std::cout << "Iteration " << iter << ": " << removed << " Knoten entfernt.\n";
        if (removed == 0) break;
    }

    std::cout << "\nUebrige Struktur (X = aktiv, . = entfernt):\n";
    for (int z = 0; z < s.getHeight(); ++z) {
        for (int x = 0; x < s.getWidth(); ++x) {
            const auto& n = s.getNodes()[s.getNodeIndex(x, z)];
            std::cout << (n.active ? "X " : ". ");
        }
        std::cout << "\n";
    }

    return 0;
}