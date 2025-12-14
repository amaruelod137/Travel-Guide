//---------- Interface de la classe <TrajetCompose> (fichier TrajetCompose.h) ----------------
#if ! defined ( TRAJETCOMPOSE_H )
#define TRAJETCOMPOSE_H
#include "trajet.h"

// Rôle de la classe <TrajetCompose>
// Classe représentant un trajet composé, formé de plusieurs sous-trajets successifs.
// Gère un tableau dynamique de Trajet* et assure une copie profonde de chaque étape.
//------------------------------------------------------------------------

class TrajetCompose : public Trajet{
    //----------------------------------------------------------------- PUBLIC
    public:
        //----------------------------------------------------- Méthodes publiques
        virtual void Afficher() const override;
        int GetNombreSousTrajets() const;
        const Trajet * GetSousTrajet(int index) const;
        virtual Trajet * Clone() const override;

    //------------------------------------------------- Surcharge d'opérateurs
        TrajetCompose & operator = ( const TrajetCompose & unTrajetCompose );

    //-------------------------------------------- Constructeurs - destructeur
        TrajetCompose ( const TrajetCompose & unTrajetCompose );
        TrajetCompose ( Trajet ** liste, int n );
        TrajetCompose();
        virtual ~TrajetCompose ( );

    //------------------------------------------------------------------ PRIVE

    protected:
        Trajet  ** sousTrajets;
        int nbSousTrajets;
};

#endif // TRAJETCOMPOSE_H
