//---------- Interface de la classe <Trajet> (fichier Trajet.h) ----------------
#if ! defined ( TRAJET_H )
#define TRAJET_H

//------------------------------------------------------------------------
// Rôle de la classe <Trajet>
// La classe Trajet sert de classe de base abstraite pour représenter un déplacement générique entre une ville de départ et une ville d’arrivée.
// Elle fournit les attributs et méthodes communes aux trajets simples et composés, et gère la mémoire associée à ces informations.
//------------------------------------------------------------------------

class Trajet {
    //----------------------------------------------------------------- PUBLIC
    public:
    //----------------------------------------------------- Méthodes publiques
        virtual void Afficher() const = 0;
        const char * GetDepart() const;
        const char * GetArrivee() const;
        virtual Trajet * Clone() const = 0;

    //------------------------------------------------- Surcharge d'opérateurs
        Trajet & operator = ( const Trajet & unTrajet );

    //-------------------------------------------- Constructeurs - destructeur
        Trajet ( const Trajet & unTrajet );
        Trajet ( );
        virtual ~Trajet ( );

    //------------------------------------------------------------------ PRIVE
    protected:
    char * villeDepart;
    char * villeArrivee;
    };

#endif // TRAJET_H