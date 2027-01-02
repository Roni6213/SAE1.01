/**
 * @file menu.cpp
 * @brief Menu principal et saisies
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic).
 */
#include <fstream>
#include <iostream>
#include <string>
#include "affichage.h"
#include "jeu.h"
#include "labyrinthe.h"
#include "menu.h"
#include "partie.h"
#include "scores.h"
#include "yaml.h"
using namespace std;

// pose une question et lit une ligne ; false si l'entree est fermee
static bool lireReponse (const string & question, string & reponse) {
    cout << question << flush;
    if (!getline(cin, reponse)) {
        return false;
    }
    reponse = nettoyer(reponse);
    return true;
}

// redemande jusqu'a obtenir un nombre ; false si l'entree est fermee
static bool lireNombre (const string & question, unsigned & nombre) {
    string reponse;
    while (lireReponse(question, reponse)) {
        if (estNombre(reponse)) {
            nombre = stoi(reponse);
            return true;
        }
        cout << "Entre un nombre entier positif." << endl;
    }
    return false;
}

static bool lireNbJoueurs (unsigned & nbJoueurs) {
    do {
        if (!lireNombre("Nombre de joueurs (1 ou 2) : ", nbJoueurs)) {
            return false;
        }
    } while (nbJoueurs != kUnJoueur && nbJoueurs != kDeuxJoueurs);
    return true;
}

// cherche le dossier qui contient config.yaml : ici, puis dans les dossiers parents
// (Qt Creator lance le programme depuis le dossier build)
static string trouverDossierProjet () {
    string dossier;
    for (unsigned i = 0; i <= kNbRemontees; i = i + 1) {
        ifstream essai(dossier + kFichierConfig);
        if (essai.is_open()) {
            return dossier;
        }
        dossier += kDossierParent;
    }
    return "";
}

static void enregistrerScore (unsigned nbCoups, const string & niveau, const string & dossier) {
    string pseudo;
    do {
        if (!lireReponse("Ton pseudo (sans espace) : ", pseudo)) {
            return;
        }
    } while (pseudo.empty() || pseudo.find(kEspace) != string::npos);

    const string fichier = dossier + kFichierScores;
    vector<score> listeScores = chargerScores(fichier);
    ajouterScore(listeScores, {pseudo, nbCoups, niveau});
    if (!sauvegarderScores(fichier, listeScores)) {
        cout << "Erreur : impossible d'ecrire dans " << fichier << endl;
    }
    afficherTop10(listeScores);
}

static void jouerAleatoire (const parametres & params, const string & dossier) {
    unsigned nbJoueurs, nbLignes, nbColonnes;
    if (!lireNbJoueurs(nbJoueurs)) {
        return;
    }
    cout << "Tailles impaires, de " << kTailleMin << " a " << kTailleMax
         << " (corrigees si besoin)." << endl;
    if (!lireNombre("Nombre de lignes : ", nbLignes)
        || !lireNombre("Nombre de colonnes : ", nbColonnes)) {
        return;
    }
    carte laCarte;
    genererLabyrinthe(laCarte, nbLignes, nbColonnes, nbJoueurs, params);
    vector<joueur> joueurs;
    // les scores ne concernent que le jeu en solo
    if (jouerPartie(laCarte, nbJoueurs, params, joueurs) && nbJoueurs == kUnJoueur) {
        string niveau = kNomAleatoire + " " + to_string(laCarte.grille.size()) + "x"
                        + to_string(laCarte.grille[0].size());
        enregistrerScore(joueurs[0].nbCoups, niveau, dossier);
    }
}

static void jouerFichier (const parametres & params, const string & dossier) {
    string nom;
    if (!lireReponse("Fichier du niveau (ex : niveaux/niveau1.yaml) : ", nom)) {
        return;
    }
    string chemin = nom;
    if (!ifstream(chemin).is_open()) {
        chemin = dossier + nom;
    }
    carte laCarte;
    unsigned nbJoueurs;
    vector<joueur> joueurs;
    if (initJeuFichier(chemin, laCarte, params) && lireNbJoueurs(nbJoueurs)
        && jouerPartie(laCarte, nbJoueurs, params, joueurs) && nbJoueurs == kUnJoueur) {
        enregistrerScore(joueurs[0].nbCoups, nom, dossier);
    }
}

// enchaine les niveaux en solo et additionne les coups
static void jouerCampagne (const parametres & params, const string & dossier) {
    unsigned total = 0;
    string reponse;
    for (unsigned i = 0; i < kNiveauxCampagne.size(); i = i + 1) {
        carte laCarte;
        vector<joueur> joueurs;
        if (!initJeuFichier(dossier + kNiveauxCampagne[i], laCarte, params)
            || !jouerPartie(laCarte, kUnJoueur, params, joueurs)) {
            return;
        }
        total = total + joueurs[0].nbCoups;
        cout << "Niveau " << i + 1 << "/" << kNiveauxCampagne.size()
             << " termine. Total : " << total << " coups." << endl;
        if (!lireReponse("Appuie sur Entree pour continuer.", reponse)) {
            return;
        }
    }
    cout << "Campagne terminee : Lumen est sauvee !" << endl;
    enregistrerScore(total, kNomCampagne, dossier);
}

static void choisirCouleur (parametres & params) {
    for (unsigned i = 0; i < kCouleursMur.size(); i = i + 1) {
        couleur(kCouleursMur[i]);
        cout << i + 1 << ". " << kNomsCouleurs[i] << endl;
    }
    couleur(KReset);
    unsigned choix;
    if (lireNombre("Couleur des murs : ", choix) && choix >= 1 && choix <= kCouleursMur.size()) {
        params.couleurMur = kCouleursMur[choix - 1];
    }
    else {
        cout << "Couleur inchangee." << endl;
    }
}

void ppal () {
    const string dossier = trouverDossierProjet();
    parametres params;
    initParams(params, dossier + kFichierConfig);

    unsigned choix = 0;
    while (true) {
        afficherMenu();
        if (!lireNombre("Ton choix : ", choix) || choix == kChoixQuitter) {
            return;
        }
        if (choix == kChoixAleatoire) jouerAleatoire(params, dossier);
        else if (choix == kChoixFichier) jouerFichier(params, dossier);
        else if (choix == kChoixCampagne) jouerCampagne(params, dossier);
        else if (choix == kChoixTop10) afficherTop10(chargerScores(dossier + kFichierScores));
        else if (choix == kChoixRegles) afficherRegles(dossier + kFichierRegles);
        else if (choix == kChoixCouleur) choisirCouleur(params);
        else cout << "Choix inconnu." << endl;
    }
}
