
//---------- Interface de la classe <TrajetSimple> (fichier trajetSimple.h) ----------------
#if ! defined ( TRAJETSIMPLE_H )
#define TRAJETSIMPLE_H
#include "trajet.h"

//------------------------------------------------------------------------
// Rôle de la classe <TrajetSimple>
// Classe représentant un trajet simple entre deux villes, utilisant un seul mode de transport.
// Hérite de Trajet et ajoute la gestion du mode de transport propre aux trajets simples.
//------------------------------------------------------------------------

class TrajetSimple : public Trajet{
    //----------------------------------------------------------------- PUBLIC

    public:
    //----------------------------------------------------- Méthodes publiques
        void Afficher() const override;
        const char * GetModeOfTransport() const;
        virtual Trajet * Clone() const override; 
        
    //------------------------------------------------- Surcharge d'opérateurs
        TrajetSimple & operator = ( const TrajetSimple & unTrajetSimple );

    //-------------------------------------------- Constructeurs - destructeur
        TrajetSimple(const char* depart, const char* arrivee, const char* mode);
        TrajetSimple ( const TrajetSimple & unTrajetSimple );
        TrajetSimple ( );
        virtual ~TrajetSimple ( );
    //------------------------------------------------------------------ PRIVE

    protected:
    char * ModeOfTransport;
};

#endif // TRAJETSIMPLE_H