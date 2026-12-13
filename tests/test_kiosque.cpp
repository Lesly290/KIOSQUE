// tests/test_kiosque.cpp : test console en dix étapes, sans fenêtre.
// Il rejoue un scénario écrit d'avance et vérifie la logique de regles/.
#include <iostream>
#include <string>
#include "../regles/Kiosque.h"

static int g_echecs = 0;

// Vérifie une condition et affiche OK ou ECHEC (marche aussi en Release).
static void Verifier(bool condition, const std::string& message) {
    if (condition) {
        std::cout << "  OK    " << message << "\n";
    } else {
        std::cout << "  ECHEC " << message << "\n";
        ++g_echecs;
    }
}

static void VerifierSoldes(const Kiosque& k, long especes, long electronique, long commission) {
    Verifier(k.Especes() == especes, "espèces = " + std::to_string(especes));
    Verifier(k.Electronique() == electronique, "électronique = " + std::to_string(electronique));
    Verifier(k.CommissionDuJour() == commission, "commission du jour = " + std::to_string(commission));
}

int main() {
    
    Bareme bareme;
    bareme.Ajouter(1, 50000, 100);
    bareme.Ajouter(50001, 200000, 200);

    Kiosque k(100000, 200000, bareme);   

    std::cout << "Étape 1 : dépôt de 20 000\n";
    Verifier(k.FaireDepot(20000, "670000001"), "dépôt accepté");
    VerifierSoldes(k, 120000, 180000, 100);

    std::cout << "Étape 2 : retrait de 30 000\n";
    Verifier(k.FaireRetrait(30000, "670000001"), "retrait accepté");
    VerifierSoldes(k, 90000, 210000, 200);

    std::cout << "Étape 3 : transfert de 10 000\n";
    Verifier(k.FaireTransfert(10000, "670000002"), "transfert accepté");
    VerifierSoldes(k, 100000, 200000, 300);

    std::cout << "Étape 4 : retrait de 150 000 (REFUS : espèces insuffisantes)\n";
    Verifier(!k.FaireRetrait(150000, "670000001"), "retrait refusé");
    Verifier(!k.DernierRefus().empty(), "une raison de refus est donnée");
    VerifierSoldes(k, 100000, 200000, 300);

    std::cout << "Étape 5 : dépôt de 60 000\n";
    Verifier(k.FaireDepot(60000, "670000003"), "dépôt accepté");
    VerifierSoldes(k, 160000, 140000, 500);

    std::cout << "Étape 6 : retrait de 0 (REFUS : montant invalide)\n";
    Verifier(!k.FaireRetrait(0, "670000001"), "retrait refusé");
    VerifierSoldes(k, 160000, 140000, 500);

    std::cout << "Étape 7 : transfert sans numéro (REFUS)\n";
    Verifier(!k.FaireTransfert(5000, ""), "transfert refusé");
    VerifierSoldes(k, 160000, 140000, 500);

    std::cout << "Étape 8 : annulation du dernier dépôt\n";
    Verifier(k.AnnulerDerniere(), "annulation faite");
    VerifierSoldes(k, 100000, 200000, 300);

    std::cout << "Étape 9 : retrait de 100 000\n";
    Verifier(k.FaireRetrait(100000, "670000001"), "retrait accepté");
    VerifierSoldes(k, 0, 300000, 500);
    Verifier(k.Operations().size() == 4, "4 opérations dans la journée");

    std::cout << "Étape 10 : rapprochement du soir et clôture\n";
    Caisses ecart = k.Ecart(0, 300000);
    Verifier(ecart.especes == 0 && ecart.electronique == 0, "écart nul si tout est juste");
    ecart = k.Ecart(500, 300000);
    Verifier(ecart.especes == 500, "écart de 500 détecté sur les espèces");
    k.CloturerJournee();
    Verifier(k.Operations().empty() && k.CommissionDuJour() == 0, "journée clôturée");

    std::cout << "\n";
    if (g_echecs == 0) {
        std::cout << "TOUS LES TESTS PASSENT\n";
        return 0;
    }
    std::cout << g_echecs << " ECHEC(S)\n";
    return 1;
}
