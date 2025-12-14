using namespace std;
#include <iostream>
#include <cstring>

//------------------------------------------------------ Include personnel
#include "catalogue.h"
//------------------------------------------------------------- Constantes
#define CAPACITE 50

//-------------------------------------------- Constructeurs - destructeur
// Constructeur
Catalogue::Catalogue ( ) {
#ifdef MAP
    cout << "Appel au constructeur de <Catalogue>" << endl;
#endif
    nbTrajets = 0;
    trajets = new Trajet * [CAPACITE];

    // Crée un catalogue vide
    for(int i = 0; i < CAPACITE; i++)  {
        trajets[i] = nullptr;
    } //----- Fin de constructeur de <Catalogue>
}
// Destructeur
Catalogue::~Catalogue ( ) {
#ifdef MAP
    cout << "Appel au destructeur de <Catalogue>" << endl;
#endif
    // Supprimer tous les trajets du catalogue
    for (int i = 0; i < nbTrajets; i++) {
        if (trajets[i] != nullptr) {
            delete trajets[i];
            trajets[i] = nullptr;
        }
    }
    // Supprimer le Catalogue lui-même
    delete[] trajets;
    trajets = nullptr;
    nbTrajets = 0;
} //----- Fin de ~Catalogue

// Functions publiques:

/*Ajouter 
paramètres: unTrajet - pointeur vers un objet Trajet à ajouter au catalogue */
void Catalogue::Ajouter( Trajet * unTrajet )  {
    if(unTrajet == nullptr) return; 
    if (nbTrajets >= CAPACITE) {
        std::cout << "Catalogue est plein. Supprimer un trajet avant d'en ajouter un nouveau." << std::endl;
        return;
    }
    // Deep copy du trajet
    trajets[nbTrajets] = unTrajet -> Clone(); 
    nbTrajets++;
}

/*Retirer
paramètres: index - localisation du trajet à retirer */
void Catalogue::Retirer(int index) {
    if (index < 0 || index >= nbTrajets) {
        std::cout << "Index invalide. Impossible de retirer le trajet." << std::endl;
        return;
    }
    delete trajets[index];
    // Décaler les trajets restants pour conserver la continuité
    for (int i = index; i < (nbTrajets - 1); i++) {
        trajets[i] = trajets[i + 1];
    }
    nbTrajets--;
    trajets[nbTrajets] = nullptr;
    std::cout << "Trajet " << index << " retiré avec succès." << std::endl;
}
/*Modifier
paramètres: index - localisation du trajet à remplacer
            nouveauTrajet - pointeur vers l'objet Trajet à utiliser comme remplacement */
void Catalogue::Modifier(int index, Trajet * nouveauTrajet) {
    if (index < 0 || index >= nbTrajets || trajets[index] == nullptr) {
        std::cout << "Index invalide. Impossible de modifier le trajet." << std::endl;
        return;
    }
    // Libérer l'ancien trajet et remplacer par une copie du nouveau
    delete trajets[index];
    trajets[index] = nouveauTrajet->Clone();
    std::cout << "Trajet " << index << " modifié avec succès." << std::endl;
} 

/*Afficher*/
void Catalogue::Afficher() const {
    std::cout << "\nCatalogue des trajets :" << std::endl;
    for (int i = 0; i < nbTrajets; i++) {
        cout << (i + 1) << ". \t"; // Affichage indexé à partir de 1 pour l'utilisateur
        if (trajets[i] != nullptr) {
            trajets[i]->Afficher(); // Appel afficher de trajet simple/composé
            cout << "\n";
        }
        // Gérer le cas où le trajet est null (realistiquement ne devrait pas arriver)
        else {
            std::cout << "Trajet " << i << " est null." << std::endl;
        }
    }
}

// Retourne le nombre de trajets dans le catalogue
// nbTrajets gardé en protégé
int Catalogue::getNbTrajets() const {
    return nbTrajets;
}
/*Rechercher Simple
paramètres: depart - ville de départ
            arrivee - ville d'arrivée */
void Catalogue::RechercherSimple( const char * depart, const char * arrivee ) const {
    std::cout << "\nRésultats de la recherche pour le trajet de " << depart << " à " << arrivee << " :" << std::endl;
    bool found = false;
    for (int i = 0; i < nbTrajets; i++) {
        if (trajets[i] != nullptr) {
            // Vérifie si le trajet correspond aux critères
            if (strcmp(trajets[i]->GetDepart(), depart) == 0 && strcmp(trajets[i]->GetArrivee(), arrivee) == 0) {
                trajets[i]->Afficher();
                found = true;
            }
        }
    }
    if (!found) {
        std::cout << "Aucun trajet trouvé." << std::endl;
    }
}

/*Rechercher Avancée (Avec parcours en profondeur (dfs) )
paramètres: depart - ville de départ
            arrivee - ville d'arrivée */
void Catalogue::RechercherAvancee(const char * depart, const char * arrivee) const {
    if (depart == nullptr || arrivee == nullptr) {
        std::cout << "Départ ou arrivée invalide." << std::endl;
        return;
    }

    cout << "\nRésultats de la recherche avancée pour le trajet de " << depart << " à " << arrivee << " :" << std::endl;
    if (nbTrajets == 0) {
        std::cout << "Le catalogue est vide.\n" << std::endl;
        return;
    }
    // initialise un tableau pour indiquer les trajets visités
    bool* visited = new bool[nbTrajets];
    for (int i = 0; i < nbTrajets; i++) {
        visited[i] = false;
    }
    // initialise un tableau pour stocker le chemin actuel
    Trajet** pathStack = new Trajet*[nbTrajets];
    for (int i = 0; i < nbTrajets; i++) {
        pathStack[i] = nullptr;
    }

    bool found = false;
    // Lance la recherche en profondeur (DFS)
    dfs(depart, arrivee, visited, pathStack, 0, found);

    if (!found) {
        std::cout << "Aucun trajet trouvé.\n" << std::endl;
    }

    delete[] visited;
    delete[] pathStack;
}
//------------------------------------------------------------------ PRIVE

/*PrintPath (Afficher les trajets trouvés)
paramètres: pathStack - tableau de pointeurs vers les trajets formant le chemin
            depth - nombre de trajets dans le chemin */
void Catalogue::PrintPath( Trajet ** pathStack, int depth ) const {
    cout << "Trajet trouvé (" << depth << " trajets) :" << endl;
    for (int i = 0; i < depth; i++) {
        cout << "  " << (i + 1) << ") ";
        pathStack[i]->Afficher();
    }
    cout << "----" << endl;
}

/*dfs (Recherche en profondeur)
paramètres: villePresente - ville (nœud) actuelle dans la recherche
            arrivee - ville d'arrivée recherchée
            visited - tableau booléen indiquant les trajets déjà visités
            pathStack - tableau de pointeurs vers les trajets formant le chemin actuel
            depth - profondeur actuelle dans la recherche
            found - référence booléenne indiquant si au moins un trajet a été trouvé */
void Catalogue::dfs( const char* villePresente, const char* arrivee, bool* visited, Trajet ** pathStack, int depth, bool & found) const {
    // Met à jour les informations de départ/arrivée pour le trajet courant
    if (strcmp(villePresente, arrivee) == 0) {
        if (depth > 0) {
            PrintPath(pathStack, depth);
            found = true;
        }
        else {
            std::cout << "Départ et arrivée sont les mêmes. Aucun trajet nécessaire." << std::endl;
        }
        return;
    }
      
    for (int i = 0; i < nbTrajets; i++) {
        if (visited[i]) continue; // Ignore les trajets déjà visités
        // update depart et arrivee pour le trajet courant
        const char* dep = trajets[i]->GetDepart();
        const char* arr = trajets[i]->GetArrivee();
        // Si le trajet commence à la ville présente (Verification de correspondance)
        if(dep != nullptr && strcmp(dep, villePresente) == 0) {
            visited[i] = true;
            pathStack[depth] = trajets[i];
            // Appel récursif
            dfs(arr, arrivee, visited, pathStack, depth + 1, found);
            visited[i] = false;
            pathStack[depth] = nullptr;
        }
    }
}

//----------------------------------------------------- Méthodes protégées
