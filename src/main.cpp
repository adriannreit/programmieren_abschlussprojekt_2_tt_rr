#include <iostream>
#include "structure.hpp"

int main() {
    Structure s(3, 2);
    s.setSupport(0, 0, true, true);   // Festlager links oben
    s.setSupport(2, 1, false, true);  // Loslager rechts unten
    s.setForce(1, 0, 0.0, 1.0);       // Kraft nach unten

    std::cout << "Knoten: " << s.getNodes().size() << "\n";
    std::cout << "Federn: " << s.getSprings().size() << "\n";
    return 0;
}