/**
 * @file chemin.cpp
 * @brief Distances dans le labyrinthe et deplacement des gardes
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic).
 */
#include <cstdlib>
#include "chemin.h"
#include "jeu.h"
using namespace std;

bool estLibre (const matrice2D & grille, int lig, int col) {
    return lig >= 0 && lig < static_cast<int>(grille.size())
           && col >= 0 && col < static_cast<int>(grille[0].size())
           && grille[lig][col] != kMur && grille[lig][col] != kPorte;
}

vector<vector<int>> calculerDistances (const matrice2D & grille, const position & origine) {
    vector<vector<int>> distances(grille.size(), vector<int>(grille[0].size(), kInaccessible));
    vector<position> aVisiter = {origine};
    distances[origine.ordonnee][origine.abscisse] = 0;

    // le vecteur sert de file : les cases les plus proches sont traitees d'abord
    for (unsigned i = 0; i < aVisiter.size(); i = i + 1) {
        position courante = aVisiter[i];
        for (unsigned sens = 0; sens < kNbDirections; sens = sens + 1) {
            int lig = static_cast<int>(courante.ordonnee) + kDecalageLigne[sens];
            int col = static_cast<int>(courante.abscisse) + kDecalageColonne[sens];
            if (estLibre(grille, lig, col) && distances[lig][col] == kInaccessible) {
                distances[lig][col] = distances[courante.ordonnee][courante.abscisse] + 1;
                aVisiter.push_back({static_cast<unsigned>(col), static_cast<unsigned>(lig)});
            }
        }
    }
    return distances;
}

bool voitJoueur (const matrice2D & grille, const position & garde, const position & cible) {
    for (unsigned sens = 0; sens < kNbDirections; sens = sens + 1) {
        int lig = garde.ordonnee;
        int col = garde.abscisse;
        for (int pas = 1; pas <= kRayonGarde; pas = pas + 1) {
            lig = lig + kDecalageLigne[sens];
            col = col + kDecalageColonne[sens];
            if (!estLibre(grille, lig, col)) {
                break;
            }
            if (lig == static_cast<int>(cible.ordonnee)
                && col == static_cast<int>(cible.abscisse)) {
                return true;
            }
        }
    }
    return false;
}

// [IA] les departs et le drapeau sont interdits aux gardes
static bool estInterditAuxGardes (const carte & laCarte, const position & place) {
    return memePosition(place, laCarte.depart1) || memePosition(place, laCarte.depart2)
           || memePosition(place, laCarte.drapeau);
}

// avance d'une case sur la meme ligne ou colonne que la cible
static position pasVers (const position & depuis, const position & cible) {
    position suivante = depuis;
    if (cible.abscisse > depuis.abscisse) suivante.abscisse = depuis.abscisse + 1;
    else if (cible.abscisse < depuis.abscisse) suivante.abscisse = depuis.abscisse - 1;
    else if (cible.ordonnee > depuis.ordonnee) suivante.ordonnee = depuis.ordonnee + 1;
    else if (cible.ordonnee < depuis.ordonnee) suivante.ordonnee = depuis.ordonnee - 1;
    return suivante;
}

// choisit au hasard une case voisine autorisee (ou reste sur place)
static position pasAuHasard (const carte & laCarte, const position & depuis) {
    vector<position> possibles;
    for (unsigned sens = 0; sens < kNbDirections; sens = sens + 1) {
        int lig = static_cast<int>(depuis.ordonnee) + kDecalageLigne[sens];
        int col = static_cast<int>(depuis.abscisse) + kDecalageColonne[sens];
        position voisine = {static_cast<unsigned>(col), static_cast<unsigned>(lig)};
        // [IA] un garde ne va ni sur le drapeau ni sur un depart
        if (estLibre(laCarte.grille, lig, col) && !estInterditAuxGardes(laCarte, voisine)) {
            possibles.push_back(voisine);
        }
    }
    if (possibles.empty()) {
        return depuis;
    }
    return possibles[rand() % possibles.size()];
}

void deplacerGardes (carte & laCarte, const vector<joueur> & joueurs) {
    for (unsigned i = 0; i < laCarte.gardes.size(); i = i + 1) {
        position & garde = laCarte.gardes[i];
        bool poursuit = false;
        for (unsigned j = 0; j < joueurs.size() && !poursuit; j = j + 1) {
            if (voitJoueur(laCarte.grille, garde, joueurs[j].pos)) {
                position suivante = pasVers(garde, joueurs[j].pos);
                if (!estInterditAuxGardes(laCarte, suivante)) { // [IA] sinon il reste sur place
                    garde = suivante;
                }
                poursuit = true;
            }
        }
        if (!poursuit) {
            garde = pasAuHasard(laCarte, garde);
        }
    }
}
