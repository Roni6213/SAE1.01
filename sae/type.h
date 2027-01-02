/**
 * @file type.h
 * @brief Types et structures de données du jeu
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * Modifications : kVide, couleurs du theme Musee de nuit.
 */
#ifndef TYPE_H
#define TYPE_H

#include <string>
#include <vector>
#include <sys/types.h>
#include "constantes.h"
using namespace std;

typedef vector <char> ligne;      ///< une ligne de la grille
typedef vector <ligne> matrice2D; ///< la grille

/** @brief Une coordonnée dans la grille */
struct position {
    unsigned abscisse; ///< numéro de colonne
    unsigned ordonnee; ///< numéro de ligne
};

/** @brief Les paramètres de configuration du jeu */
struct parametres {
    char toucheHaut   = kToucheHautDefaut;
    char toucheBas    = kToucheBasDefaut;
    char toucheGauche = kToucheGaucheDefaut;
    char toucheDroite = kToucheDroiteDefaut;

    char symboleJoueur  = kSymboleJoueur1;
    char symboleDrapeau = kSymboleArrivee;
    char symboleMur     = kMur;
    char symboleVide    = kVide;

    unsigned couleurJoueur  = KCyan;
    unsigned couleurDrapeau = KJaune;
    unsigned couleurMur     = KReset;
};

/** @brief Une entrée du classement */
struct score {
    string pseudo;
    unsigned nbCoups;
    string niveau; ///< ex : "niveau1.yaml" ou "Aleatoire"
};

#endif // TYPE_H
