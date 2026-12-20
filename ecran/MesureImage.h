// ecran/MesureImage.h : mesure du temps d'image (moyenne et pire cas).
// C++ standard seulement : aucune dépendance au kit, donc testable sans fenêtre.
#pragma once
#include <cstdio>
#include <string>

class MesureImage {
public:
    // À appeler à chaque image avec le temps écoulé depuis l'image précédente,
    // en secondes (par exemple horloge.Tick().delta).
    void Ajouter(double secondes) {
        const double ms = secondes * 1000.0;
        m_total += ms;
        ++m_nombre;
        if (ms > m_pire) m_pire = ms;
    }

    long Nombre() const { return m_nombre; }
    double MoyenneMs() const { return m_nombre ? m_total / (double)m_nombre : 0.0; }
    double PireCasMs() const { return m_pire; }

    // Texte à recopier dans MESURES.md.
    std::string Rapport() const {
        char tampon[160];
        std::snprintf(tampon, sizeof(tampon),
                      "%ld images : moyenne %.2f ms (%.0f images/s), pire cas %.2f ms",
                      m_nombre, MoyenneMs(),
                      MoyenneMs() > 0.0 ? 1000.0 / MoyenneMs() : 0.0, PireCasMs());
        return std::string(tampon);
    }

private:
    double m_total = 0.0;
    double m_pire = 0.0;
    long m_nombre = 0;
};
