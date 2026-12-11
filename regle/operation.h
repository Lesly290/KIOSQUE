 // regles/Operation.h : la famille des opérations du kiosque.
// Operation (classe de base) -> Depot, Retrait, Transfert.
#pragma once
#include <string>

                  // Les deux caisses du kiosque, en FCFA (entiers : pas d'erreur d'arrondi).
struct Caisses {
    long especes = 0;
    long electronique = 0;
};

class Operation {
public:
    Operation(long montant, std::string numero)
        : m_montant(montant), m_numero(std::move(numero)) {}
    virtual ~Operation() = default;

    virtual std::string Nom() const = 0;
                                                              // Renvoie "" si l'opération est possible, sinon la raison du refus.
    virtual std::string Verifier(const Caisses& c) const = 0;
    virtual void Appliquer(Caisses& c) const = 0;
    virtual void Annuler(Caisses& c) const = 0;

    long Montant() const { return m_montant; }
    const std::string& Numero() const { return m_numero; }
    long Commission() const { return m_commission; }
    void FixerCommission(long commission) { m_commission = commission; }

protected:
    static std::string Insuffisant(const char* caisse, long dispo, long demande) {
        return std::string("Caisse ") + caisse + " insuffisante : " +
               std::to_string(dispo) + " disponibles, " +
               std::to_string(demande) + " demandés";
    }

    long m_montant;
    std::string m_numero;   // numéro du client (ou du destinataire)
    long m_commission = 0;
};

// Dépôt : le client donne des espèces, son compte est crédité.
class Depot : public Operation {
public:
    using Operation::Operation;
    std::string Nom() const override { return "Dépôt"; }
    std::string Verifier(const Caisses& c) const override {
        if (m_montant <= 0) return "Montant invalide";
        if (c.electronique < m_montant)
            return Insuffisant("électronique", c.electronique, m_montant);
        return "";
    }
    void Appliquer(Caisses& c) const override {
        c.especes += m_montant;
        c.electronique -= m_montant;
    }
    void Annuler(Caisses& c) const override {
        c.especes -= m_montant;
        c.electronique += m_montant;
    }
};

// Retrait : le client reçoit des espèces.
class Retrait : public Operation {
public:
    using Operation::Operation;
    std::string Nom() const override { return "Retrait"; }
    std::string Verifier(const Caisses& c) const override {
        if (m_montant <= 0) return "Montant invalide";
        if (c.especes < m_montant)
            return Insuffisant("espèces", c.especes, m_montant);
        return "";
    }
    void Appliquer(Caisses& c) const override {
        c.especes -= m_montant;
        c.electronique += m_montant;
    }
    void Annuler(Caisses& c) const override {
        c.especes += m_montant;
        c.electronique -= m_montant;
    }
};

// Transfert : espèces données pour être envoyées au compte d'un tiers.
class Transfert : public Operation {
public:
    using Operation::Operation;
    std::string Nom() const override { return "Transfert"; }
    std::string Verifier(const Caisses& c) const override {
        if (m_montant <= 0) return "Montant invalide";
        if (m_numero.empty()) return "Numéro du destinataire manquant";
        if (c.electronique < m_montant)
            return Insuffisant("électronique", c.electronique, m_montant);
        return "";
    }
    void Appliquer(Caisses& c) const override {
        c.especes += m_montant;
        c.electronique -= m_montant;
    }
    void Annuler(Caisses& c) const override {
        c.especes -= m_montant;
        c.electronique += m_montant;
    }
};
