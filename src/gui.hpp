#ifndef GUI_HPP
#define GUI_HPP

#include "structure.hpp"

class Gui {
public:
    // Öffnet das MCIGraph-Fenster (1280x720) und startet die Hauptschleife.
    // Steuerung in der ersten Version:
    //   LEERTASTE -> 1 Optimierungsschritt ausführen
    //   A         -> Auto-Optimierung an/aus
    //   D         -> Verformte Struktur ein-/ausblenden
    //   + / -     -> Skalierung der Verformung anpassen
    //   R         -> Struktur auf Ausgangszustand zurücksetzen
    static void run(Structure& structure);

private:
    static void drawStructure(const Structure& structure,
                              bool show_deformed,
                              double deform_scale,
                              int offset_x,
                              int offset_y,
                              double spacing);

    static void drawSupport(int x, int y, bool fix_x, bool fix_z);
    static void drawForce(int x, int y, double fx, double fz);
};

#endif // GUI_HPP