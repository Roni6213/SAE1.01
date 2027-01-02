/**
 * @file affichage.cpp
 * @brief Affichage dans le terminal (VT100)
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * [IA] Version finale : fichier largement reecrit par l'IA.
 */
#include <cstdlib>
#include <fstream>
#include <iostream>
#include "affichage.h"
#include "jeu.h"
#include "yaml.h"
using namespace std;

void clearScreen () {
    cout << kEffacerEcran;
}

void couleur (const unsigned & coul) {
    cout << kDebutCouleur << coul << kFinCouleur;
}

// une case est visible si un joueur est assez pres (carre autour de lui)
static bool estVisible (unsigned lig, unsigned col, const vector<joueur> & joueurs, int rayon) {
    for (unsigned i = 0; i < joueurs.size(); i = i + 1) {
        int ecartLigne = abs(static_cast<int>(lig) - static_cast<int>(joueurs[i].pos.ordonnee));
        int ecartColonne = abs(static_cast<int>(col) - static_cast<int>(joueurs[i].pos.abscisse));
        if (ecartLigne <= rayon && ecartColonne <= rayon) {
            return true;
        }
    }
    return false;
}

// symbole a montrer sur une case : joueur, puis garde, puis contenu de la grille
static char symboleAffiche (const carte & laCarte, const vector<joueur> & joueurs,
                            const position & p, bool nuit, const parametres & params) {
    for (unsigned i = 0; i < joueurs.size(); i = i + 1) {
        if (memePosition(joueurs[i].pos, p)) {
            return i == 0 ? params.symboleJoueur : kSymboleJoueur2;
        }
    }
    for (unsigned i = 0; i < laCarte.gardes.size(); i = i + 1) {
        if (memePosition(laCarte.gardes[i], p)) {
            return kGarde;
        }
    }
    char contenu = laCarte.grille[p.ordonnee][p.abscisse];
    if (contenu == kTeleporteur && nuit) {
        return kTeleporteurEteint;
    }
    return contenu;
}

static unsigned couleurDuSymbole (char symbole, const parametres & params) {
    if (symbole == params.symboleJoueur) return KCyan;
    if (symbole == kSymboleJoueur2) return KVert;
    if (symbole == params.symboleDrapeau) return KJaune;
    if (symbole == kMur) return params.couleurMur;
    if (symbole == kGarde) return KRouge;
    if (symbole == kTeleporteur) return KMagenta;
    if (symbole == kCle || symbole == kPorte) return KJaune;
    if (symbole == kBonus) return KBleu;
    return KReset;
}

void showmatrice2D (const carte & laCarte, const vector<joueur> & joueurs,
                    bool nuit, bool brouillard, const parametres & params) {
    if (laCarte.grille.empty()) {
        return;
    }
    const string bordure(laCarte.grille[0].size() + 2 * kEpaisseurBordure, kBordureH);
    const int rayon = nuit ? kRayonNuit : kRayonJour;

    cout << bordure << endl;
    for (unsigned i = 0; i < laCarte.grille.size(); i = i + 1) {
        cout << kBordureV;
        for (unsigned j = 0; j < laCarte.grille[i].size(); j = j + 1) {
            if (brouillard && !estVisible(i, j, joueurs, rayon)) {
                cout << kBrouillard;
                continue;
            }
            char symbole = symboleAffiche(laCarte, joueurs, {j, i}, nuit, params);
            couleur(couleurDuSymbole(symbole, params));
            cout << symbole;
            couleur(KReset);
        }
        cout << kBordureV << endl;
    }
    cout << bordure << endl;
}

void afficherHUD (const vector<joueur> & joueurs, unsigned actif,
                  unsigned nbTours, const parametres & params) {
    cout << "Tour " << nbTours + 1 << " - " << (estNuit(nbTours) ? "NUIT" : "JOUR") << endl;
    for (unsigned i = 0; i < joueurs.size(); i = i + 1) {
        const commandes & touches = i == 0 ? params.touchesJoueur1 : params.touchesJoueur2;
        cout << "Joueur " << i + 1 << " : " << joueurs[i].nbCoups << " coups, "
             << joueurs[i].nbCles << " cle(s)   [" << touches.haut << " haut, " << touches.bas
             << " bas, " << touches.gauche << " gauche, " << touches.droite << " droite]" << endl;
    }
    if (joueurs.size() > 1) {
        cout << "Au tour du joueur " << actif + 1 << endl;
    }
    cout << "Ctrl+C : abandonner" << endl;
}

void afficherMenu () {
    cout << kDecoration << " CAPTURE THE FLAG " << kDecoration << endl;
    cout << kChoixAleatoire << ". Labyrinthe aleatoire" << endl;
    cout << kChoixFichier   << ". Charger un niveau YAML" << endl;
    cout << kChoixCampagne  << ". Campagne" << endl;
    cout << kChoixTop10     << ". Meilleurs scores" << endl;
    cout << kChoixRegles    << ". Regles et histoire" << endl;
    cout << kChoixCouleur   << ". Couleur des murs" << endl;
    cout << kChoixQuitter   << ". Quitter" << endl;
}

void afficherTop10 (const vector<score> & listeScores) {
    cout << kDecoration << " TOP " << kNbMaxScores << " " << kDecoration << endl;
    if (listeScores.empty()) {
        cout << "Aucun score pour le moment." << endl;
        return;
    }
    for (unsigned i = 0; i < listeScores.size(); i = i + 1) {
        if (i == 0) {
            couleur(KJaune);
        }
        cout << i + 1 << ". " << listeScores[i].pseudo << " - " << listeScores[i].nbCoups
             << " coups (" << listeScores[i].niveau << ")" << endl;
        couleur(KReset);
    }
}

void afficherRegles (const string & nomFichier) {
    ifstream ifs(nomFichier);
    if (!ifs.is_open()) {
        cout << "Erreur : impossible d'ouvrir " << nomFichier << endl;
        return;
    }
    string ligneCourante;
    while (getline(ifs, ligneCourante)) {
        supprimerBOM(ligneCourante);
        supprimerRetourChariot(ligneCourante);
        cout << ligneCourante << endl;
    }
}

void afficherFinPartie (const vector<joueur> & joueurs, unsigned gagnant, unsigned nbTours) {
    cout << kDecoration << " DRAPEAU CAPTURE " << kDecoration << endl;
    if (joueurs.size() > 1) {
        cout << "Vainqueur : joueur " << gagnant + 1 << endl;
    }
    cout << "Tours joues : " << nbTours << endl;
    for (unsigned i = 0; i < joueurs.size(); i = i + 1) {
        cout << "Joueur " << i + 1 << " : " << joueurs[i].nbCoups << " coups, "
             << joueurs[i].nbContacts << " contact(s) avec un garde, "
             << joueurs[i].nbBonus << " bonus" << endl;
    }
}
