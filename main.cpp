#include <iostream>
#include <cstring>
//------------------------------------------------------ Include personnel
#include "catalogue.h"
#include "trajetSimple.h"
#include "trajetCompose.h"
#include "trajet.h"

#define SORTIE 0
#define VILLE_MAX 100
#define MAX_SOUS_TRAJETS 10

using namespace std;

// Cree un chaine claire et lisible pour le mode de transport
const char* Transport(int type) {
    switch (type) {
        case 1: return "Voiture";
        case 2: return "Train";
        case 3: return "Avion";
        case 4: return "Bateau";
        default: return "Inconnu";
    }
}

// Crée un TrajetSimple en demandant les informations à l'utilisateur
// paramètres: requiredDepart - ville de départ prédéfinie (optionnelle)
TrajetSimple* CreerTrajetSimple(const char* requiredDepart = nullptr) {
    char depart[VILLE_MAX];
    char arrivee[VILLE_MAX];
    int transport;

    // Utilise pour ajouter un trajet pour un trajet composé (départ fixé)
    if (requiredDepart != nullptr && strlen(requiredDepart) != 0) {
        cout << "Ville de départ (fixée à " << requiredDepart << "): " << requiredDepart << endl;
        strcpy(depart, requiredDepart);
    } 
    // Sinon, demande à l'utilisateur
    else {
        cout << "Ville de départ: ";
        cin >> depart;
    }
    cout << "Ville d'arrivée: ";
    cin >> arrivee;
    cout << "Mode de transport: \n[1] Voiture \n[2] Train \n[3] Avion \n[4] Bateau" << endl;
    cin >> transport;

    const char* modeTransport = Transport(transport);
    // Construit et retourne le nouveau TrajetSimple
    return new TrajetSimple(depart, arrivee, modeTransport);
}

// Crée un TrajetCompose en demandant les informations à l'utilisateur
TrajetCompose* creerTrajetCompose() {
    Trajet* sousTrajets[MAX_SOUS_TRAJETS];
    int nbSousTrajets = 0;
    bool finie = false;
    char villePresent[VILLE_MAX] = "";

    /* Boucle pour ajouter des sous-trajets jusqu'à ce que l'utilisateur 
     décide de terminer ou Max_sous_trajets est atteint */
    while(!finie && nbSousTrajets < MAX_SOUS_TRAJETS) {
        cout << "\nEtape " << (nbSousTrajets + 1) << ":" << endl;
        TrajetSimple* nouveauSousTrajet = nullptr;
        if (nbSousTrajets == 0) {
            nouveauSousTrajet = CreerTrajetSimple();
            if (nouveauSousTrajet == nullptr) {
                return nullptr; 
            }
        } else {
            if(strcmp(villePresent, "") == 0) {
                cout << "Erreur: La ville présente n'est pas définie." << endl;
                break; 
            }
            // Construit le sous trajet simple
            nouveauSousTrajet = CreerTrajetSimple(villePresent);
            if (nouveauSousTrajet == nullptr) {
                // Clean up allocated steps
                for (int i = 0; i < nbSousTrajets; i++) {
                    delete sousTrajets[i];
                }
                return nullptr;
            }
        }

        sousTrajets[nbSousTrajets] = nouveauSousTrajet;
        // Met à jour la ville présente pour le prochain sous-trajet
        strcpy(villePresent, nouveauSousTrajet->GetArrivee());
        nbSousTrajets++;

        cout << "Lieu présent: " << villePresent << endl;
        cout << "\n[1] Ajouter une autre étape \n[2] Terminer \n[0] Annuler" << endl;            
        int choix;
        cin >> choix;
        // Construire le trajet composé
        if (choix == 2) {
            finie = true;
            
            TrajetCompose* nouveauCompose = new TrajetCompose(sousTrajets, nbSousTrajets);

            for( int i = 0; i < nbSousTrajets; i++ ) {
                delete sousTrajets[i];
            }
            return nouveauCompose;
        }
        // Annuler la création du trajet composé
         else if (choix == 0) {
            for( int i = 0; i < nbSousTrajets; i++ ) {
                delete sousTrajets[i];
            }
            return nullptr;
        }
    }
    return nullptr;
}
 
/* Menu pour la recherche de trajets
paramètres: catalogue - référence au catalogue de trajets (const) */
int MenuRechercher(const Catalogue & catalogue){
    char depart[VILLE_MAX];
    char arrivee[VILLE_MAX];
    int typeRecherche;
    std::cout << "\nOptions de recherche: \n[1] Recherche Simple (Trajets Directs) \n[2] Recherche Avancée (Combinaisons) \n[3] Retour\n[0] Quitter\n" << std::endl;
    std::cout << "Selectionnez un nombre: " << std::endl;
    std::cin >> typeRecherche;

    if ( typeRecherche == 3 || typeRecherche == 0) {
        return typeRecherche;
    }

    std::cout << "\nVille de départ: ";
    std::cin >> depart;
    std::cout << "\nVille d'arrivée: ";
    std::cin >> arrivee;

    switch(typeRecherche) {
        case 1:
            catalogue.RechercherSimple(depart, arrivee);
            break;
        case 2:
            catalogue.RechercherAvancee(depart, arrivee);
            break;
        case 3:
            break;
        case SORTIE:
            break;
        default:
            std::cout << "Option invalide." << std::endl;
            break;
    }
    return typeRecherche;
}

/* MenuModifier - modification des trajets dans le catalogue 
paramètres: catalogue - référence au catalogue de trajets */
int MenuModifier(Catalogue & catalogue) {
    int modDecision = -1; // valeur par défaut pour entrer dans la boucle

    while(modDecision != 5 && modDecision != SORTIE) {
        std::cout << "\nOptions de modification: \n[1] Ajouter TrajetSimple \n[2] Ajouter TrajetCompose \n[3] Modifier Trajet \n[4] Retirer Trajet \n[5] Retour \n[0] Quitter" << std::endl;
        std::cout << "\nSelectionnez un nombre: " << std::endl;
        std::cin >> modDecision;
        switch (modDecision) {

        case 1: { //Ajouter Simple
            TrajetSimple * nouveauSimple = CreerTrajetSimple();
            if (nouveauSimple != nullptr) {
                catalogue.Ajouter(nouveauSimple); // ajoute une copie dans le catalogue
                delete nouveauSimple;             // supprime l'original après l'ajout
            }
            break;
        }
        case 2: { //Ajouter Compose
            TrajetCompose* nouveauCompose = creerTrajetCompose();

            if(nouveauCompose != nullptr) {
                catalogue.Ajouter(nouveauCompose); // ajoute une copie dans le catalogue
                delete nouveauCompose;             // supprime l'original après l'ajout
                cout << "\nTrajet composé ajouté au catalogue." << endl;
            }
            break;
        }
        case 3: { // Modifier Trajet
            catalogue.Afficher();
            int index;
            cout << "\nEntrez le nombre du trajet à modifier: ";
            cin >> index;
            
            if (index < 1 || index > catalogue.getNbTrajets()) {
                cout << "\nIndex invalide." << endl;
                break;
            }
            cout << "\nType de nouveau trajet: \n[1] Trajet Simple \n[2] Trajet Composé" << endl;
            int typeNouveau;
            cin >> typeNouveau;
            Trajet* nouveauTrajet = nullptr;

            if (typeNouveau == 1) {
                nouveauTrajet = CreerTrajetSimple();
            } else if (typeNouveau == 2) {
                nouveauTrajet = creerTrajetCompose();
            } else {
                cout << "\nType invalide." << endl;
                break;
            }
            // Remplace le trajet existant par le nouveau
            if (nouveauTrajet != nullptr) {
                catalogue.Modifier(index - 1, nouveauTrajet);
            }

            break;
        }

        case 4: {// Retirer Trajet        
            catalogue.Afficher();
            int index;
            cout << "\nEntrez le nombre du trajet à retirer: ";
            cin >> index;
            if (index < 1 || index > catalogue.getNbTrajets()) {
                cout << "\nIndex invalide." << endl;
                break;
            }

            catalogue.Retirer(index - 1); // Ajuster pour l'indexation 0-based
            break;
        }
        case 5: // Retour
            break;
        case SORTIE: // Quitter
            break;
        default:
            std::cout << "\nOption invalide. Veuillez réessayer." << std::endl;
            break;
        }

    }
    return modDecision;
}               

int main() {
    int decision = -1;
    std::cout << "\n-------------------------------\nBienvenue dans le catalogue de trajets !\n" << std::endl;
    Catalogue catalogue;
    while (decision != SORTIE) {
        std::cout << "Options: \n[1] Modifier Catalogue \n[2] Afficher Catalogue \n[3] Rechercher Trajet \n[0] Quitter\n" << std::endl;
        std::cout << "\nSelectionnez un nombre: " << std::endl;
        std::cin >> decision;
        cout << "\n";
        switch (decision) {
        case 1: { //Modifier
                int temp;
                    temp = MenuModifier(catalogue);
                    if (temp == SORTIE) {
                        std::cout << "\nMerci d'avoir utilisé le catalogue de trajets. Au revoir !" << std::endl;
                        return 0;
                    }
                while(temp != 5); // Boucle jusqu'à ce que l'utilisateur choisisse de revenir au menu principal ou de quitter
            }
            break;
        case 2:
            catalogue.Afficher();
            break;
        case 3: {
                int temp;
                temp = MenuRechercher(catalogue);
                if (temp == SORTIE) {
                    std::cout << "\nMerci d'avoir utilisé le catalogue de trajets. Au revoir !" << std::endl;
                    return 0;
                }
            }
            break;
        case 0: {
            std::cout << "\nMerci d'avoir utilisé le catalogue de trajets. Au revoir !" << std::endl;
            decision = SORTIE;
            break;
        }
        default:
            std::cout << "\nOption invalide. Veuillez réessayer." << std::endl;
            break;
        }
    } 

    return 0;
}