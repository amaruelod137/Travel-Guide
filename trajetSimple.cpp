//---------- Réalisation de la classe <Trajet.cpp> (fichier Trajet.cpp) ------------
// Classe dérivée représentant un trajet simple entre deux villes.  
// Ajoute un champ ModeOfTransport propre aux trajets simples. 

#include <iostream>
using namespace std;
#include "trajetSimple.h"
#include <cstring>
#include <iostream>

// Retourne le mode de transport utilisé
const char * TrajetSimple::GetModeOfTransport() const {
    return ModeOfTransport;
}

// Affiche un trajet simple sous la forme : A -> B en <mode>
void TrajetSimple::Afficher() const {
    cout << "Journey: " << Trajet::GetDepart() << " -> " << Trajet::GetArrivee() << " en " << ModeOfTransport << "\n"; 
}

// Clone polymorphique : crée une copie profonde du trajet simple
Trajet * TrajetSimple::Clone() const {
    return new TrajetSimple(*this);
}

//------------------------------------------------- Surcharge d'opérateurs
// Opérateur d’affectation : copie profonde + appel à celui de Trajet
TrajetSimple & TrajetSimple::operator = ( const TrajetSimple & unTrajetSimple ) {
    if (this == &unTrajetSimple) {
        return *this;
    }
    // Copie les attributs de la classe mère
    Trajet::operator=(unTrajetSimple);
    
    // Libère l'ancien mode de transport
    if (ModeOfTransport != nullptr) {
        delete[] ModeOfTransport;
    }

    // Copie profonde du mode de transport
    if (unTrajetSimple.ModeOfTransport != nullptr) {
        ModeOfTransport = new char[strlen(unTrajetSimple.ModeOfTransport) + 1];
        strcpy(ModeOfTransport, unTrajetSimple.ModeOfTransport);
    } else {
        ModeOfTransport = nullptr;
    }

    return *this;
} //----- Fin de operator =

//-------------------------------------------- Constructeurs - destructeur
TrajetSimple::TrajetSimple ( const TrajetSimple & unTrajetSimple ) : Trajet(unTrajetSimple){
#ifdef MAP
    cout << "Appel au constructeur de copie de <TrajetSimple>" << endl;
#endif

    if (unTrajetSimple.ModeOfTransport != nullptr) {
        ModeOfTransport = new char[strlen(unTrajetSimple.ModeOfTransport) + 1];
        strcpy(ModeOfTransport, unTrajetSimple.ModeOfTransport);
    } else {
        ModeOfTransport = nullptr;
    }
} 

// Constructeur complet : initialise les villes et le mode de transport
TrajetSimple::TrajetSimple(const char* depart, const char* arrivee, const char* mode) {
    villeDepart = new char[strlen(depart) + 1];
    strcpy(villeDepart, depart);

    villeArrivee = new char[strlen(arrivee) + 1];
    strcpy(villeArrivee, arrivee);

    ModeOfTransport = new char[strlen(mode) + 1];
    strcpy(ModeOfTransport, mode);
}

//----- Fin de TrajetSimple (constructeur de copie)
// Constructeur par défaut : initialise ModeOfTransport à nullptr
TrajetSimple::TrajetSimple ( ) : Trajet() {
#ifdef MAP
    cout << "Appel au constructeur de <TrajetSimple>" << endl;
#endif
    ModeOfTransport = nullptr;
} //----- Fin de TrajetSimple

// Destructeur : libère la mémoire du mode de transport
TrajetSimple::~TrajetSimple ( ) {
#ifdef MAP
    cout << "Appel au destructeur de <TrajetSimple>" << endl;
#endif

    if (ModeOfTransport != nullptr) {
        delete[] ModeOfTransport;
    }
} //----- Fin de ~TrajetSimple
