/**
 * @file partie.cpp
 * @brief Deroulement d'une partie
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic).
 */
#include <iostream>
#include "affichage.h"
#include "chemin.h"
#include "jeu.h"
#include "partie.h"
using namespace std;

static joueur creerJoueur (const position & depart) {
    joueur nouveau;
    nouveau.pos = depart;
    nouveau.depart = depart;
    return nouveau;
}

bool jouerPartie (carte laCarte, unsigned nbJoueurs, const parametres & params,
                  vector<joueur> & joueurs) {
    joueurs = {creerJoueur(laCarte.depart1)};
    if (nbJoueurs == kDeuxJoueurs) {
        joueurs.push_back(creerJoueur(laCarte.depart2));
    }
    unsigned actif = 0;
    unsigned nbTours = 0;
    string message;

    while (true) {
        clearScreen();
        showmatrice2D(laCarte, joueurs, estNuit(nbTours), true, params);
        afficherHUD(joueurs, actif, nbTours, params);
        cout << message << endl;

        char touche = getch();
        if (touche == kFinSaisie) {
            cout << "Partie abandonnee." << endl;
            return false;
        }
        const commandes & touches = actif == 0 ? params.touchesJoueur1 : params.touchesJoueur2;
        if (!moveToken(laCarte, joueurs[actif], touche, touches, estNuit(nbTours))) {
            continue; // mur, porte fermee ou mauvaise touche : le tour ne passe pas
        }
        message = "";
        bool touchee = verifierContact(joueurs[actif], laCarte.gardes);

        if (!touchee && memePosition(joueurs[actif].pos, laCarte.drapeau)) {
            clearScreen();
            showmatrice2D(laCarte, joueurs, estNuit(nbTours), false, params);
            afficherFinPartie(joueurs, actif, nbTours + 1);
            return true;
        }

        // les gardes jouent apres chaque deplacement d'un joueur
        deplacerGardes(laCarte, joueurs);
        for (unsigned i = 0; i < joueurs.size(); i = i + 1) {
            if (verifierContact(joueurs[i], laCarte.gardes)) {
                touchee = true;
            }
        }
        if (touchee) {
            message = "Un garde ! +" + to_string(kPenaliteGarde) + " coups, retour au depart.";
        }

        actif = (actif + 1) % joueurs.size();
        if (actif == 0) {
            nbTours = nbTours + 1;
        }
    }
}
