/**
 * @file affichage.cpp
 * @brief Fonctions d'affichage dans le terminal (VT100)
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * Modifications : constantes VT100, afficherHUD.
 */
#include <iostream>
#include "affichage.h"
using namespace std;

void clearScreen () {
    cout << kEffacerEcran;
}

void couleur (const unsigned & coul) {
    cout << kDebutCouleur << coul << kFinCouleur;
}

void showmatrice2D (const matrice2D & mat, const parametres & params) {
    if (mat.size() == 0) {
        return;
    }
    unsigned nbColonnes = mat[0].size();

    for (unsigned i = 0; i < nbColonnes + 2; i = i + 1) {
        cout << kBordureH;
    }
    cout << endl;

    for (unsigned i = 0; i < mat.size(); i = i + 1) {
        cout << kBordureV;
        for (unsigned j = 0; j < mat[i].size(); j = j + 1) {
            if (mat[i][j] == params.symboleJoueur) {
                couleur(params.couleurJoueur);
            }
            else if (mat[i][j] == params.symboleDrapeau) {
                couleur(params.couleurDrapeau);
            }
            else if (mat[i][j] == params.symboleMur) {
                couleur(params.couleurMur);
            }
            cout << mat[i][j];
            couleur(KReset);
        }
        cout << kBordureV << endl;
    }

    for (unsigned i = 0; i < nbColonnes + 2; i = i + 1) {
        cout << kBordureH;
    }
    cout << endl;
}

// [IA]
void afficherHUD (ushort nbCoup, const parametres & params) {
    cout << "Coups : " << nbCoup << "   Touches : "
         << params.toucheGauche << " (gauche) " << params.toucheHaut << " (haut) "
         << params.toucheDroite << " (droite) " << params.toucheBas << " (bas)" << endl;
}

void afficherMenu () {
    cout << "===== CAPTURE THE FLAG =====" << endl;
    cout << kChoixAleatoire << ". Labyrinthe aleatoire" << endl;
    cout << kChoixFichier   << ". Charger un niveau YAML" << endl;
    cout << kChoixTop10     << ". Meilleurs scores" << endl;
    cout << kChoixQuitter   << ". Quitter" << endl;
}

void afficherTop10 (const vector<score> & listeScores) {
    cout << "===== TOP " << kNbMaxScores << " =====" << endl;
    if (listeScores.size() == 0) {
        cout << "Aucun score pour le moment." << endl;
        return;
    }
    for (unsigned i = 0; i < listeScores.size(); i = i + 1) {
        if (i == 0) {
            couleur(KJaune); // le premier en jaune (or)
        }
        cout << i + 1 << ". " << listeScores[i].pseudo
             << " - " << listeScores[i].nbCoups << " coups ("
             << listeScores[i].niveau << ")" << endl;
        couleur(KReset);
    }
}
