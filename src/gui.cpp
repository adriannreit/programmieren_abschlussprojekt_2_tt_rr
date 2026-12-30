#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"

#include "gui.hpp"
#include "solver.hpp"
#include "optimizer.hpp"

#include <algorithm>
#include <cmath>
#include <string>

void Gui::drawSupport(int x, int y, bool fix_x, bool fix_z) {
    if (fix_x && fix_z) {
        // Festlager: grünes Quadrat mit Umrandung
        draw_rect(x - 8, y - 8, 16, 16, false, 40, 160, 70);
        draw_rect(x - 8, y - 8, 16, 16, true, 20, 90, 35);
    } else {
        // Loslager: oranger Kreis
        draw_circle(x, y, 8, false, 230, 140, 30);
        draw_circle(x, y, 8, true, 140, 80, 10);
    }
}

void Gui::drawForce(int x, int y, double fx, double fz) {
    double len = std::sqrt(fx * fx + fz * fz);
    if (len < 1e-12) return;

    // Normierter Richtungsvektor der Kraft
    double dir_x = fx / len;
    double dir_z = fz / len;

    // Senkrechter Vektor (für die Breite der Pfeilspitze)
    double perp_x = -dir_z;
    double perp_z = dir_x;

    int arrow_len = 40;
    int head_len = 12;   // Länge der Pfeilspitze
    int head_width = 6;  // Halbe Breite der Pfeilspitze

    int end_x = x + static_cast<int>(dir_x * arrow_len);
    int end_y = y + static_cast<int>(dir_z * arrow_len);

    // Schaft des Kraftpfeils (rot)
    draw_line(x, y, end_x, end_y, 210, 40, 40);

    // Basis-Punkt der Pfeilspitze (etwas hinter der Spitze)
    double base_x = end_x - dir_x * head_len;
    double base_y = end_y - dir_z * head_len;

    // Linker und rechter Flügel der Pfeilspitze
    int left_x  = static_cast<int>(base_x + perp_x * head_width);
    int left_y  = static_cast<int>(base_y + perp_z * head_width);
    int right_x = static_cast<int>(base_x - perp_x * head_width);
    int right_y = static_cast<int>(base_y - perp_z * head_width);

    draw_line(end_x, end_y, left_x, left_y, 210, 40, 40);
    draw_line(end_x, end_y, right_x, right_y, 210, 40, 40);
}

void Gui::drawStructure(const Structure& structure,
                        bool show_deformed,
                        double deform_scale,
                        int offset_x,
                        int offset_y,
                        double spacing) {
    const auto& nodes = structure.getNodes();
    const auto& springs = structure.getSprings();

    // 1. Unverformte Federn (hellgrau)
    for (const auto& s : springs) {
        if (!s.active) continue;
        const Node& ni = nodes[s.node_i];
        const Node& nj = nodes[s.node_j];
        if (!ni.active || !nj.active) continue;

        int x1 = offset_x + static_cast<int>(ni.x * spacing);
        int y1 = offset_y + static_cast<int>(ni.z * spacing);
        int x2 = offset_x + static_cast<int>(nj.x * spacing);
        int y2 = offset_y + static_cast<int>(nj.z * spacing);

        draw_line(x1, y1, x2, y2, 180, 180, 180);
    }

    // 2. Verformte Federn (blau)
    if (show_deformed) {
        for (const auto& s : springs) {
            if (!s.active) continue;
            const Node& ni = nodes[s.node_i];
            const Node& nj = nodes[s.node_j];
            if (!ni.active || !nj.active) continue;

            int x1 = offset_x + static_cast<int>((ni.x + ni.ux * deform_scale) * spacing);
            int y1 = offset_y + static_cast<int>((ni.z + ni.uz * deform_scale) * spacing);
            int x2 = offset_x + static_cast<int>((nj.x + nj.ux * deform_scale) * spacing);
            int y2 = offset_y + static_cast<int>((nj.z + nj.uz * deform_scale) * spacing);

            draw_line(x1, y1, x2, y2, 30, 80, 180);
        }
    }

    // 3. Knoten, Lager und Kräfte
    for (const auto& n : nodes) {
        if (!n.active) continue;

        int px = offset_x + static_cast<int>(
            (n.x + (show_deformed ? n.ux * deform_scale : 0.0)) * spacing
        );
        int py = offset_y + static_cast<int>(
            (n.z + (show_deformed ? n.uz * deform_scale : 0.0)) * spacing
        );

        if (n.fix_x || n.fix_z) {
            drawSupport(px, py, n.fix_x, n.fix_z);
        } else {
            draw_circle(px, py, 4, false, 40, 40, 40);
        }

        if (std::abs(n.fx) > 1e-12 || std::abs(n.fz) > 1e-12) {
            drawForce(px, py, n.fx, n.fz);
        }
    }
}

void Gui::run(Structure& structure) {
    Structure initial_structure = structure;
    Solver::solve(structure);

    int iteration = 0;
    bool auto_run = false;
    bool show_deformed = true;
    double deform_scale = 0.05;
    double target_fraction = 0.65; // Startwert: 65 % Restmasse
    double timer = 0.0;

    auto computeLayout = [&](int& offset_x, int& offset_y, double& spacing) {
        int win_w = get_screen_width();
        int win_h = get_screen_height();

        double avail_w = win_w - 160.0;
        double avail_h = win_h - 200.0;

        double sx = avail_w / std::max(1, structure.getWidth() - 1);
        double sy = avail_h / std::max(1, structure.getHeight() - 1);
        spacing = std::min(sx, sy);

        double grid_w = (structure.getWidth() - 1) * spacing;
        double grid_h = (structure.getHeight() - 1) * spacing;

        offset_x = static_cast<int>((win_w - grid_w) * 0.5);
        offset_y = static_cast<int>((win_h - grid_h) * 0.5 + 30.0);
    };

    auto computeMaxDisplacement = [&](const Structure& st) {
        double max_u = 0.0;
        for (const auto& n : st.getNodes()) {
            if (!n.active) continue;
            double u_mag = std::sqrt(n.ux * n.ux + n.uz * n.uz);
            if (u_mag > max_u) max_u = u_mag;
        }
        return max_u;
    };

    while (running()) {
        double dt = get_delta_time();

        // Tastatur-Steuerung
        if (was_pressed(KEY_SPACE)) {
            int removed = Optimizer::step(structure, 1, target_fraction);
            if (removed > 0) {
                Solver::solve(structure);
                iteration++;
            } else {
                auto_run = false;
            }
        }
        if (was_pressed(KEY_A)) {
            auto_run = !auto_run;
        }
        if (was_pressed(KEY_D)) {
            show_deformed = !show_deformed;
        }
        if (was_pressed(KEY_R)) {
            structure = initial_structure;
            Solver::solve(structure);
            iteration = 0;
            auto_run = false;
        }
        if (was_pressed(KEY_UP) || was_pressed(KEY_EQUAL)) {
            deform_scale *= 1.5;
        }
        if (was_pressed(KEY_DOWN) || was_pressed(KEY_MINUS)) {
            deform_scale /= 1.5;
        }
        if (was_pressed(KEY_RIGHT)) {
            target_fraction = std::min(0.95, target_fraction + 0.05);
        }
        if (was_pressed(KEY_LEFT)) {
            target_fraction = std::max(0.20, target_fraction - 0.05);
        }

        // Auto-Optimierung (alle 0.15 Sekunden 1 Schritt)
        if (auto_run) {
            timer += dt;
            if (timer >= 0.15) {
                timer = 0.0;
                int removed = Optimizer::step(structure, 1, target_fraction);
                if (removed > 0) {
                    Solver::solve(structure);
                    iteration++;
                } else {
                    auto_run = false;
                }
            }
        }

        // Aktive Knoten zählen
        int active_nodes = 0;
        for (const auto& n : structure.getNodes()) {
            if (n.active) active_nodes++;
        }

        // Automatische Deckelung der Verformung auf max. 0.5 Gittereinheiten
        double max_u = computeMaxDisplacement(structure);
        double effective_scale = deform_scale;
        if (max_u > 1e-12 && max_u * effective_scale > 0.5) {
            effective_scale = 0.5 / max_u;
        }

        int offset_x, offset_y;
        double spacing;
        computeLayout(offset_x, offset_y, spacing);

        // Zeichnen
        begin_drawing();

        drawStructure(structure, show_deformed, effective_scale, offset_x, offset_y, spacing);

        std::string status = "Iteration: " + std::to_string(iteration)
                           + " | Aktive Knoten: " + std::to_string(active_nodes)
                           + " / " + std::to_string(structure.getNodes().size())
                           + " (Ziel: " + std::to_string(static_cast<int>(std::round(target_fraction * 100))) + "%)"
                           + " | Auto: " + (auto_run ? "AN" : "AUS");
        draw_text(status, 20, 15, 20, 20, 20, 20);

        draw_text("[SPACE] Schritt | [A] Auto | [D] Verformung | [Hoch/Runter] Skalierung | [Links/Rechts] Zielmasse | [R] Reset",
                  20, 45, 16, 80, 80, 80);

        end_drawing();
    }
}