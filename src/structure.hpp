#ifndef STRUCTURE_HPP
#define STRUCTURE_HPP

#include <vector>

struct Node {
    int id;
    double x;       // Position in x-Richtung (nach rechts)
    double z;       // Position in z-Richtung (nach unten)
    double mass = 1.0;

    // Randbedingungen (Lager)
    bool fix_x = false;
    bool fix_z = false;

    // Externe Kräfte
    double fx = 0.0;
    double fz = 0.0;

    // Berechnete Verschiebungen (vom Solver gefüllt)
    double ux = 0.0;
    double uz = 0.0;

    // Für die Topologieoptimierung
    bool active = true;
    double energy = 0.0; // Aufsummierte Verformungsenergie der anliegenden Federn
};

struct Spring {
    int id;
    int node_i;     // Index des ersten Massenpunkts
    int node_j;     // Index des zweiten Massenpunkts
    double k;       // Federsteifigkeit (1.0 oder 1/sqrt(2))

    // Für die Topologieoptimierung
    bool active = true;
    double energy = 0.0;
};

class Structure {
public:
    // Erstellt ein rechteckiges Gitter mit width x height Knoten
    Structure(int width, int height);

    // Gittergröße
    int getWidth() const { return width_; }
    int getHeight() const { return height_; }

    // Zugriff auf Knoten und Federn
    std::vector<Node>& getNodes() { return nodes_; }
    const std::vector<Node>& getNodes() const { return nodes_; }

    std::vector<Spring>& getSprings() { return springs_; }
    const std::vector<Spring>& getSprings() const { return springs_; }

    // Hilfsfunktion: (x, z)-Gitterkoordinate -> Knoten-Index
    int getNodeIndex(int x, int z) const;

    // Randbedingungen & Kräfte setzen
    void setSupport(int x, int z, bool fix_x, bool fix_z);
    void setForce(int x, int z, double fx, double fz);

    // Knoten (und automatisch alle angeschlossenen Federn) deaktivieren
    void deactivateNode(int node_id);

    // Verschiebungen und Energien vor einer neuen Berechnung zurücksetzen
    void resetResults();

private:
    int width_;
    int height_;
    std::vector<Node> nodes_;
    std::vector<Spring> springs_;

    void buildGrid();
};

#endif // STRUCTURE_HPP