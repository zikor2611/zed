#ifndef VEHICULE_H
#define VEHICULE_H

#include <string>
#include <vector>

using namespace std;

class Vehicule {
protected:
    string marque;
    string modele;
    int annee;

public:
    Vehicule(string m, string mod, int a) : marque(m), modele(mod), annee(a) {}
    virtual ~Vehicule() {}

    string getMarque() const { return marque; }
    string getModele() const { return modele; }
    int getAnnee() const { return annee; }

    virtual string getType() const = 0;
    virtual string getDetails() const = 0;
    virtual string getDisplayText() const = 0;
};

class Voiture : public Vehicule {
private:
    int nombrePortes;

public:
    Voiture(string m, string mod, int a, int portes) 
        : Vehicule(m, mod, a), nombrePortes(portes) {}

    string getType() const override { return "VOITURE"; }
    
    int getNombrePortes() const { return nombrePortes; }
    
    string getDetails() const override {
        return "Portes: " + to_string(nombrePortes);
    }

    string getDisplayText() const override {
        return "[ EMSI-AUTO ] " + marque + " " + modele + " (" + to_string(annee) + ") | Portes: " + to_string(nombrePortes);
    }
};

class Moto : public Vehicule {
private:
    int cylindree;

public:
    Moto(string m, string mod, int a, int cc) 
        : Vehicule(m, mod, a), cylindree(cc) {}

    string getType() const override { return "MOTO"; }
    
    int getCylindree() const { return cylindree; }
    
    string getDetails() const override {
        return "Moteur: " + to_string(cylindree) + "cc";
    }

    string getDisplayText() const override {
        return "[ EMSI-MOTO ] " + marque + " " + modele + " (" + to_string(annee) + ") | Moteur: " + to_string(cylindree) + "cc";
    }
};

class Camion : public Vehicule {
private:
    double tonnage;

public:
    Camion(string m, string mod, int a, double t) 
        : Vehicule(m, mod, a), tonnage(t) {}

    string getType() const override { return "CAMION"; }
    
    double getTonnage() const { return tonnage; }
    
    string getDetails() const override {
        return "Charge Max: " + to_string(tonnage) + "T";
    }

    string getDisplayText() const override {
        return "[ LOGISTIQUE] " + marque + " " + modele + " (" + to_string(annee) + ") | Charge Max: " + to_string(tonnage) + "T";
    }
};

#endif // VEHICULE_H
