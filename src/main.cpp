#include <iostream>
#include <iomanip>
#include "structure.hpp"
#include "solver.hpp"

int main() {
    Structure s(3, 2);
    s.setSupport(0, 0, true, true);   // Festlager links oben
    s.setSupport(0, 1, true, true);   // Festlager links unten
    s.setForce(2, 1, 0.0, 1.0);       // Kraft rechts unten nach unten

    if (Solver::solve(s)) {
        std::cout << std::fixed << std::setprecision(4);
        for (const auto& n : s.getNodes()) {
            std::cout << "Node " << n.id << " (" << n.x << ", " << n.z << "): "
                      << "ux = " << n.ux << ", uz = " << n.uz << "\n";
        }
    } else {
        std::cout << "Solver fehlgeschlagen!\n";
    }
    return 0;
}