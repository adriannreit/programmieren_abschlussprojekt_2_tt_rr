#ifndef OPTIMIZER_HPP
#define OPTIMIZER_HPP

#include "structure.hpp"

class Optimizer {
public:
    // Berechnet die Verformungsenergie jeder aktiven Feder und verteilt sie auf die Knoten
    static void computeEnergies(Structure& structure);

    // Prüft per Breitensuche (BFS), ob die Struktur zusammenhängend ist
    // und alle Lasten noch mit mindestens einem Lager verbunden sind
    static bool isValidStructure(const Structure& structure);

    // Führt einen Optimierungsschritt aus: entfernt bis zu `nodes_to_remove`
    // der schwächsten Knoten (falls die Struktur dabei gültig bleibt).
    // Gibt die Anzahl der tatsächlich entfernten Knoten zurück.
    static int step(Structure& structure, int nodes_to_remove = 1);
};

#endif // OPTIMIZER_HPP