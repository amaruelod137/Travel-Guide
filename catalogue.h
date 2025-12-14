//---------- Interface de la classe <catalogue> (fichier catalogue.h) ----------------
#if ! defined ( CATALOGUE_H )
#define CATALOGUE_H
#include "trajet.h"
//-----------------------------------
// Rôle de la classe <Catalogue>
// Conteneur de trajets, 
// permet de modifier, d'afficher et de rechercher des trajets.
//------------------------------------------------------------------------

class Catalogue {
//----------------------------------------------------------------- PUBLIC

public:
    //----------------------------------------------------- Méthodes publiques
    void Ajouter( Trajet * unTrajet );
    void Retirer( int index );
    void Afficher() const;
    void Modifier( int index, Trajet * nouveauTrajet );
    void RechercherSimple( const char * depart, const char * arrivee ) const;
    void RechercherAvancee(const char * depart, const char * arrivee) const;
    int getNbTrajets() const;

    //------------------------------------------------- Surcharge d'opérateurs
    Catalogue(const Catalogue&) = delete;
    Catalogue& operator=(const Catalogue&) = delete; 

    //-------------------------------------------- Constructeurs - destructeur
        Catalogue ( );
        virtual ~Catalogue ( );

    //------------------------------------------------------------------ PRIVE

    protected:
    Trajet** trajets;
    int nbTrajets;
    // Functions pour aider à la recherche avancée
    void dfs( const char* villePresente, const char* arrivee, bool* visited, Trajet ** pathStack, int depth, bool & found) const;
    void PrintPath( Trajet ** pathStack, int depth ) const;
};

#endif // CATALOGUE_H
