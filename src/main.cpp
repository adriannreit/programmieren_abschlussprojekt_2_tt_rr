#include "structure.hpp"
#include "gui.hpp"

int main() {
    // Klassischer halber MBB-Balken (Seitenverhältnis ca. 3:1)
    const int width = 25;   // Ungerade Zahl für exakte Mitte
    const int height = 5;
    Structure s(width, height);

    // 1. Links unten: Festlager (x und z fixiert)
    s.setSupport(0, height - 1, true, true);

    // 2. Rechts unten: Loslager (nur z fixiert)
    s.setSupport(width - 1, height - 1, false, true);

    // 3. Mitte oben: Externe Kraft nach unten
    s.setForce(width / 2, 0, 0.0, 1.0);

    // GUI starten (SPACE = 1 Schritt, A = Auto, D = Verformung, R = Reset)
    Gui::run(s);
    return 0;
}