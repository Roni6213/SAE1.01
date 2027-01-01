/**
 * @file affichage.cpp
 * @brief Fonctions d'affichage dans le terminal (VT100)
 */
#include <iostream>
#include "affichage.h"
using namespace std;

void clearScreen () {
    cout << "\033[H\033[2J";
}

void couleur (const unsigned & coul) {
    cout << "\033[" << coul << "m";
}

void showmatrice2D (const matrice2D & mat, const parametres & params) {
    if (mat.size() == 0) {
        return;
    }
    unsigned nbColumn = mat[0].size();

    for (unsigned i = 0; i < nbColumn + 2; i = i + 1) {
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

    for (unsigned i = 0; i < nbColumn + 2; i = i + 1) {
        cout << kBordureH;
    }
    cout << endl;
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
