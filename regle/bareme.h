
// Aucune dépendance à NKWindow, NKCanvas ni NKGui : logique pure.
#pragma once
#include <vector>

struct Tranche {
    long min;         // montant minimal de la tranche (FCFA)
    long max;         // montant maximal de la tranche (FCFA)
    long commission;  // commission pour une opération dans cette tranche
};

class Bareme {
public:
    // Ajoute une tranche, par exemple Ajouter(1, 5000, 100).
    void Ajouter(long min, long max, long commission) {
        m_tranches.push_back(Tranche{min, max, commission});
    }

    // Commission d'une opération de ce montant (0 si aucune tranche ne convient).
    long Calculer(long montant) const {
        for (const Tranche& t : m_tranches) {
            if (montant >= t.min && montant <= t.max) {
                return t.commission;
            }
        }
        return 0;
    }

private:
    std::vector<Tranche> m_tranches;
};
