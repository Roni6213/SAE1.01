/**
 * @file main.cpp
 * @brief Point d'entree du jeu : menu et boucle principale
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic).
 */
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include "affichage.h"
#include "jeu.h"
#include "labyrinthe.h"
#include "scores.h"
#include "yaml.h"
using namespace std;

/**
 * @brief Pose une question et lit une ligne au clavier
 * @param question : le texte a afficher
 * @param reponse : la ligne lue, sans espaces autour (sortie)
 * @return false si l'entree est fermee
 */
static bool lireReponse (const string & question, string & reponse) {
    cout << question << flush;
    if (!getline(cin, reponse)) {
        return false;
    }
    reponse = nettoyer(reponse);
    return true;
}

/**
 * @brief Demande une dimension jusqu'a obtenir un nombre
 * @param question : le texte a afficher
 * @param taille : le nombre lu (sortie)
 * @return false si l'entree est fermee
 */
static bool lireTaille (const string & question, unsigned & taille) {
    string reponse;
    while (lireReponse(question, reponse)) {
        if (estNombre(reponse)) {
            taille = stoi(reponse);
            return true;
        }
        cout << "Entre un nombre entier positif." << endl;
    }
    return false;
}

/**
 * @brief Joue une partie jusqu'a la victoire ou l'abandon (Ctrl+C)
 * @param mat : la grille, deja initialisee
 * @param posJoueur : position de depart du joueur
 * @param posDrapeau : position du drapeau
 * @param params : les parametres du jeu
 * @param nbCoup : le nombre de coups joues (sortie)
 * @return true si le joueur a atteint le drapeau
 */
static bool jouerPartie (matrice2D & mat, position posJoueur, const position & posDrapeau,
                         const parametres & params, ushort & nbCoup) {
    nbCoup = 0;
    while (!memePosition(posJoueur, posDrapeau)) {
        clearScreen();
        showmatrice2D(mat, params);
        afficherHUD(nbCoup, params);

        char touche = getch();
        if (touche == kFinSaisie) {
            cout << "Partie interrompue." << endl;
            return false;
        }
        moveToken(mat, touche, posJoueur, nbCoup, params);
    }
    clearScreen();
    showmatrice2D(mat, params);
    cout << "Bravo ! Nombre de deplacements : " << nbCoup << endl;
    return true;
}

/**
 * @brief Demande le pseudo, puis enregistre le score et affiche le Top 10
 * @param nbCoup : le nombre de coups de la partie gagnee
 * @param niveau : le nom du niveau joue
 */
static void enregistrerScore (ushort nbCoup, const string & niveau) {
    string pseudo;
    do {
        if (!lireReponse("Ton pseudo (sans espace) : ", pseudo)) {
            return;
        }
    } while (pseudo.empty() || pseudo.find(kEspace) != string::npos);

    vector<score> listeScores = chargerScores(kFichierScores);
    ajouterScore(listeScores, {pseudo, nbCoup, niveau});
    if (!sauvegarderScores(kFichierScores, listeScores)) {
        cout << "Erreur : impossible d'ecrire dans " << kFichierScores << endl;
    }
    afficherTop10(listeScores);
}

/**
 * @brief Boucle principale : affiche le menu et lance l'action choisie
 */
static void ppal () {
    parametres params;
    initParams(params, kFichierConfig);

    string reponse;
    while (true) {
        afficherMenu();
        if (!lireReponse("Ton choix : ", reponse)) {
            return;
        }
        unsigned choix = 0; // 0 : aucun choix du menu
        if (estNombre(reponse)) {
            choix = stoi(reponse);
        }

        matrice2D mat;
        position posJoueur, posDrapeau;
        string niveau;
        bool partiePrete = false;

        if (choix == kChoixQuitter) {
            return;
        }
        else if (choix == kChoixTop10) {
            afficherTop10(chargerScores(kFichierScores));
        }
        else if (choix == kChoixAleatoire) {
            unsigned nbLignes, nbColonnes;
            cout << "Tailles impaires, de " << kTailleMin << " a " << kTailleMax
                 << " (corrigees si besoin)." << endl;
            if (!lireTaille("Nombre de lignes : ", nbLignes)
                || !lireTaille("Nombre de colonnes : ", nbColonnes)) {
                return;
            }
            genererLabyrinthe(mat, nbLignes, nbColonnes, posJoueur, posDrapeau, params);
            niveau = kNomAleatoire + " " + to_string(mat.size()) + "x" + to_string(mat[0].size());
            partiePrete = true;
        }
        else if (choix == kChoixFichier) {
            if (!lireReponse("Fichier du niveau (ex : niveaux/niveau1.yaml) : ", niveau)) {
                return;
            }
            partiePrete = initJeuFichier(niveau, mat, posJoueur, posDrapeau, params);
        }
        else {
            cout << "Choix inconnu." << endl;
        }

        ushort nbCoup = 0;
        if (partiePrete && jouerPartie(mat, posJoueur, posDrapeau, params, nbCoup)) {
            enregistrerScore(nbCoup, niveau);
        }
    }
}

/**
 * @brief Initialise le hasard et lance le jeu
 * @return 0 si tout s'est bien passe
 */
int main () {
    srand(time(nullptr)); // une seule fois, sinon les labyrinthes se repetent
    ppal();
    return 0;
}
