//---------- Réalisation de la classe <Trajet.cpp> (fichier Trajet.cpp) ------------
// Classe de base abstraite représentant un trajet générique.
// Gère les villes de départ et d'arrivée, ainsi que la copie des chaînes.  :contentReference[oaicite:0]{index=0}

using namespace std;
#include <iostream>
#include <cstring>
#include "trajet.h"

// Retourne la ville de départ
const char * Trajet::GetDepart() const {
    return villeDepart;
}

// Retourne la ville d’arrivée
const char * Trajet::GetArrivee() const {
    return villeArrivee;
}

//------------------------------------------------- Surcharge d'opérateurs
// Opérateur d’affectation : copie profonde des champs villeDepart et villeArrivee
Trajet & Trajet::operator = ( const Trajet & unTrajet ) {

    // Vérifie l'auto-affectation (sécurité)    
    if (this == &unTrajet) {
        return *this;
    }

    // Libère d'abord l’ancienne mémoire
    if (villeDepart != nullptr) {
        delete[] villeDepart;
    }
    if (villeArrivee != nullptr) {
        delete[] villeArrivee;
    }

    // Copie profonde de villeDepart
    if (unTrajet.villeDepart != nullptr){
        villeDepart = new char[strlen(unTrajet.villeDepart) + 1];
        strcpy(villeDepart, unTrajet.villeDepart);
    } else {
        villeDepart = nullptr;
    }

    // Copie profonde de villeArrivee
    if (unTrajet.villeArrivee != nullptr) {
        villeArrivee = new char[strlen(unTrajet.villeArrivee) + 1];
        strcpy(villeArrivee, unTrajet.villeArrivee);
    } else {
        villeArrivee = nullptr;
    }

    return *this; // Permet l’affectation en chaîne
} //----- Fin de operator =

//-------------------------------------------- Constructeurs - destructeur

// Constructeur de copie : copie profonde des deux chaînes
Trajet::Trajet ( const Trajet & unTrajet ) {
#ifdef MAP
    cout << "Appel au constructeur de copie de <Trajet>" << endl;
#endif

    if (unTrajet.villeDepart != nullptr) {
        villeDepart = new char[strlen(unTrajet.villeDepart) + 1];
        strcpy(villeDepart, unTrajet.villeDepart);
    } else {
        villeDepart = nullptr;
    }

    if (unTrajet.villeArrivee != nullptr) {
        villeArrivee = new char[strlen(unTrajet.villeArrivee) + 1];
        strcpy(villeArrivee, unTrajet.villeArrivee);
    } else {
        villeArrivee = nullptr;
    }
} //----- Fin de Trajet (constructeur de copie)

// Constructeur par défaut : initialise les pointeurs à nullptr
Trajet::Trajet ( ) {
#ifdef MAP
    cout << "Appel au constructeur de <Trajet>" << endl;
#endif
    villeDepart = nullptr;
    villeArrivee = nullptr;
} //----- Fin de Trajet

// Destructeur : libère toute la mémoire allouée dynamiquement
Trajet::~Trajet ( ) {
#ifdef MAP
    cout << "Appel au destructeur de <Trajet>" << endl;
#endif

    if (villeDepart != nullptr) {
        delete[] villeDepart;
    }

    if (villeArrivee != nullptr) {
        delete[] villeArrivee;
    }

} //----- Fin de ~Trajet
