// regles/Kiosque.h : le kiosque, ses deux caisses et sa journée.
#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Bareme.h"
#include "Operation.h"

class Kiosque {
public:
    Kiosque(long especes, long electronique, Bareme bareme)
        : m_caisses{especes, electronique}, m_bareme(std::move(bareme)) {}

    // Exécute l'opération. Renvoie "" si elle est acceptée, sinon la raison du refus.
    // Une opération refusée est détruite et ne modifie aucune caisse.
    std::string Executer(std::unique_ptr<Operation> op) {
        std::string refus = op->Verifier(m_caisses);
        if (!refus.empty()) return refus;
        op->FixerCommission(m_bareme.Calculer(op->Montant()));
        op->Appliquer(m_caisses);
        m_commissionDuJour += op->Commission();
        m_operations.push_back(std::move(op));
        return "";
    }

    // Raccourcis : renvoient true si l'opération est acceptée, false si elle est refusée.
    // La raison d'un refus est ensuite disponible avec DernierRefus().
    bool FaireDepot(long montant, const std::string& numero) {
        return Raccourci(std::make_unique<Depot>(montant, numero));
    }
    bool FaireRetrait(long montant, const std::string& numero) {
        return Raccourci(std::make_unique<Retrait>(montant, numero));
    }
    bool FaireTransfert(long montant, const std::string& numeroDestinataire) {
        return Raccourci(std::make_unique<Transfert>(montant, numeroDestinataire));
    }
    const std::string& DernierRefus() const { return m_dernierRefus; }

    // Annule la dernière opération (elle est alors détruite). false s'il n'y en a pas.
    bool AnnulerDerniere() {
        if (m_operations.empty()) return false;
        const Operation& op = *m_operations.back();
        op.Annuler(m_caisses);
        m_commissionDuJour -= op.Commission();
        m_operations.pop_back();
        return true;
    }

    // Rapprochement du soir : écart = réel - attendu, pour chaque caisse.
    Caisses Ecart(long especesReelles, long electroniqueReel) const {
        return Caisses{especesReelles - m_caisses.especes,
                       electroniqueReel - m_caisses.electronique};
    }

    // Fin de journée : on efface les opérations et la commission du jour.
    void CloturerJournee() {
        m_operations.clear();
        m_commissionDuJour = 0;
    }

    long Especes() const { return m_caisses.especes; }
    long Electronique() const { return m_caisses.electronique; }
    long CommissionDuJour() const { return m_commissionDuJour; }
    const std::vector<std::unique_ptr<Operation>>& Operations() const { return m_operations; }

private:
    bool Raccourci(std::unique_ptr<Operation> op) {
        m_dernierRefus = Executer(std::move(op));
        return m_dernierRefus.empty();
    }

    Caisses m_caisses;
    Bareme m_bareme;
    long m_commissionDuJour = 0;
    std::string m_dernierRefus;
    std::vector<std::unique_ptr<Operation>> m_operations;
};
