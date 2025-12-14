//---------- Réalisation de la classe <TrajetCompose> (fichier TrajetCompose.cpp) ------------
// Classe représentant un trajet composé, constitué de plusieurs sous-trajets simples.  
// Gère un tableau dynamique de Trajet* et réalise des copies profondes.

using namespace std;
#include <iostream>
#include <cstring>
#include "trajetCompose.h"

// Affichage détaillé du trajet composé et de toutes ses étapes
void TrajetCompose::Afficher() const {
    cout << "Trajet Composé : " << (villeDepart ? villeDepart : "") << " -> " << (villeArrivee ? villeArrivee : "") << "\n" << endl;

    for (int i = 0; i < nbSousTrajets; i++) {
        cout << "   " << (i + 1) << ") ";
        if (sousTrajets[i] != nullptr) {
            sousTrajets[i]->Afficher();
        }
        else {
            cout << "Sous-trajet null." << endl;
        }
    }
}

// Clone polymorphique : création d’une copie indépendante du trajet composé
Trajet * TrajetCompose::Clone() const {
    return new TrajetCompose(*this);
}

// Accès au nombre total de sous-trajets    
int TrajetCompose::GetNombreSousTrajets() const {
    return nbSousTrajets;
}

// Accès sécurisé à un sous-trajet donné
const Trajet * TrajetCompose::GetSousTrajet(int index) const {
    if (index < 0 || index >= nbSousTrajets) {
        return nullptr;
    }
    return sousTrajets[index];
}

//------------------------------------------------- Surcharge d'opérateurs
// Opérateur d’affectation : copie profonde de tous les sous-trajets
TrajetCompose & TrajetCompose::operator = ( const TrajetCompose & unTrajetCompose ) {
    if (this == &unTrajetCompose) {
        return *this; // Auto-affectation
    }

    // Copie des éléments hérités (villeDepart / villeArrivee)
    Trajet::operator=(unTrajetCompose);

    // Libération de l’ancienne liste
    if (sousTrajets != nullptr) {
        for (int i = 0; i < nbSousTrajets; i++) {
            delete sousTrajets[i];
        }
        delete[] sousTrajets;
    }

    // Copie profonde de la nouvelle liste
    nbSousTrajets = unTrajetCompose.nbSousTrajets;
    sousTrajets = new Trajet*[nbSousTrajets];

    for (int i = 0; i < nbSousTrajets; i++) {
        sousTrajets[i] = unTrajetCompose.sousTrajets[i]->Clone();
    }

    return *this;
}

//-------------------------------------------- Constructeurs - destructeur

// Constructeur de copie : copie profonde de tous les sous-trajets

TrajetCompose::TrajetCompose ( const TrajetCompose & unTrajetCompose ) : Trajet(unTrajetCompose) {
#ifdef MAP
    cout << "Appel au constructeur de copie de <TrajetCompose>" << endl;
#endif

    nbSousTrajets = unTrajetCompose.nbSousTrajets;
    sousTrajets = new Trajet*[nbSousTrajets];

    for (int i = 0; i < nbSousTrajets; i++) {
        sousTrajets[i] = unTrajetCompose.sousTrajets[i]->Clone();
    }
}

// Constructeur par défaut : aucun sous-trajet
TrajetCompose::TrajetCompose ( ) {
#ifdef MAP
    cout << "Appel au constructeur de <TrajetCompose>" << endl;
#endif
    sousTrajets = nullptr;
    nbSousTrajets = 0;
}

// Constructeur principal : copie la liste reçue et déduit la ville de départ/arrivée
TrajetCompose::TrajetCompose ( Trajet ** liste, int n ) {
#ifdef MAP
    cout << "Appel au constructeur (Trajet**, int) de <TrajetCompose>" << endl;
#endif
    nbSousTrajets = n;
    sousTrajets = new Trajet*[nbSousTrajets];
    villeDepart = nullptr;
    villeArrivee = nullptr;

    // Copie profonde des sous-trajets
    for (int i = 0; i < nbSousTrajets; i++) {
        sousTrajets[i] = liste[i]->Clone();
    }

    // Mise à jour automatique de la première et dernière ville
    if (nbSousTrajets > 0) {
        const char * dep = sousTrajets[0]->GetDepart();
        const char * arr = sousTrajets[nbSousTrajets - 1]->GetArrivee();

        if (villeDepart != nullptr) {
            delete[] villeDepart;
        }

        villeDepart = new char[strlen(dep) + 1];
        strcpy(villeDepart, dep);

        if (villeArrivee != nullptr) {
            delete[] villeArrivee;
        }

        villeArrivee = new char[strlen(arr) + 1];
        strcpy(villeArrivee, arr);
    } else {
        villeDepart = nullptr;
        villeArrivee = nullptr;
    }
}

// Destructeur : libère tous les sous-trajets et le tableau
TrajetCompose::~TrajetCompose ( ) {
#ifdef MAP
    cout << "Appel au destructeur de <TrajetCompose>" << endl;
#endif
    if (sousTrajets != nullptr) {
        for (int i = 0; i < nbSousTrajets; i++) {
            delete sousTrajets[i];
        }
        delete[] sousTrajets;
    }
}
