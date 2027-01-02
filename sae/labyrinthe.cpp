/**
 * @file labyrinthe.cpp
 * @brief Generation et chargement des labyrinthes
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * [IA] Version finale : fichier largement reecrit par l'IA.
 */
#include <cstdlib>
#include <fstream>
#include <iostream>
#include "chemin.h"
#include "jeu.h"
#include "labyrinthe.h"
#include "yaml.h"
using namespace std;

bool estValide (const matrice2D & mat, int lig, int col) {
    int nbLignes = mat.size();
    int nbColonnes = mat[0].size();
    return lig >= kDebutLaby && lig < nbLignes - kEpaisseurBordure
           && col >= kDebutLaby && col < nbColonnes - kEpaisseurBordure
           && mat[lig][col] == kMur;
}

// melange les directions (echanges aleatoires)
static void melanger (vector<unsigned> & directions) {
    for (unsigned i = directions.size() - 1; i > 0; i = i - 1) {
        unsigned j = rand() % (i + 1);
        unsigned echange = directions[i];
        directions[i] = directions[j];
        directions[j] = echange;
    }
}

// creuse le labyrinthe a partir de la case (lig, col)
static void creuser (matrice2D & mat, int lig, int col) {
    mat[lig][col] = kVide;

    vector<unsigned> ordre;
    for (unsigned sens = 0; sens < kNbDirections; sens = sens + 1) {
        ordre.push_back(sens);
    }
    melanger(ordre);

    for (unsigned i = 0; i < ordre.size(); i = i + 1) {
        int ligneSuivante = lig + kDecalageLigne[ordre[i]] * kPasCreusage;
        int colonneSuivante = col + kDecalageColonne[ordre[i]] * kPasCreusage;
        if (estValide(mat, ligneSuivante, colonneSuivante)) {
            // on casse aussi le mur entre les deux cases
            mat[lig + kDecalageLigne[ordre[i]]][col + kDecalageColonne[ordre[i]]] = kVide;
            creuser(mat, ligneSuivante, colonneSuivante);
        }
    }
}

static unsigned corrigerTaille (unsigned taille) {
    if (taille < kTailleMin) taille = kTailleMin;
    if (taille > kTailleMax) taille = kTailleMax;
    if (taille % kPasCreusage == 0) taille = taille + 1;
    return taille;
}

// place le drapeau sur la case la plus equitable entre les deux departs
static position drapeauEquitable (const carte & laCarte) {
    vector<vector<int>> depuis1 = calculerDistances(laCarte.grille, laCarte.depart1);
    vector<vector<int>> depuis2 = calculerDistances(laCarte.grille, laCarte.depart2);
    position meilleure = laCarte.depart1;
    int meilleurEcart = kTailleMax * kTailleMax;
    int meilleureDistance = 0;
    for (unsigned i = 0; i < laCarte.grille.size(); i = i + 1) {
        for (unsigned j = 0; j < laCarte.grille[i].size(); j = j + 1) {
            if (depuis1[i][j] > 0 && depuis2[i][j] > 0) {
                int ecart = abs(depuis1[i][j] - depuis2[i][j]);
                if (ecart < meilleurEcart
                    || (ecart == meilleurEcart && depuis1[i][j] > meilleureDistance)) {
                    meilleure = {j, i};
                    meilleurEcart = ecart;
                    meilleureDistance = depuis1[i][j];
                }
            }
        }
    }
    return meilleure;
}

// cases vides assez loin des deux departs
static vector<position> casesPourObjets (const carte & laCarte) {
    vector<vector<int>> depuis1 = calculerDistances(laCarte.grille, laCarte.depart1);
    vector<vector<int>> depuis2 = calculerDistances(laCarte.grille, laCarte.depart2);
    vector<position> cases;
    for (unsigned i = 0; i < laCarte.grille.size(); i = i + 1) {
        for (unsigned j = 0; j < laCarte.grille[i].size(); j = j + 1) {
            if (laCarte.grille[i][j] == kVide && depuis1[i][j] >= kDistanceMinDepart
                && depuis2[i][j] >= kDistanceMinDepart) {
                cases.push_back({j, i});
            }
        }
    }
    return cases;
}

// retire et renvoie une case au hasard (la liste ne doit pas etre vide)
static position prendreAuHasard (vector<position> & cases) {
    unsigned indice = rand() % cases.size();
    position choisie = cases[indice];
    cases[indice] = cases.back();
    cases.pop_back();
    return choisie;
}

void genererLabyrinthe (carte & laCarte, unsigned nbLignes, unsigned nbColonnes,
                        unsigned nbJoueurs, const parametres & params) {
    nbLignes = corrigerTaille(nbLignes);
    nbColonnes = corrigerTaille(nbColonnes);
    laCarte = carte();
    laCarte.grille.assign(nbLignes, ligne(nbColonnes, kMur));
    creuser(laCarte.grille, kDebutLaby, kDebutLaby);

    unsigned derniereColonne = nbColonnes - 1 - kEpaisseurBordure;
    unsigned derniereLigne = nbLignes - 1 - kEpaisseurBordure;
    unsigned premiere = kDebutLaby;
    laCarte.depart1 = {derniereColonne, premiere};   // en haut a droite
    position basGauche = {premiere, derniereLigne};
    if (nbJoueurs == kDeuxJoueurs) {
        laCarte.depart2 = basGauche;
        laCarte.drapeau = drapeauEquitable(laCarte);
    }
    else {
        laCarte.depart2 = laCarte.depart1;
        laCarte.drapeau = basGauche;
    }
    laCarte.grille[laCarte.drapeau.ordonnee][laCarte.drapeau.abscisse] = params.symboleDrapeau;

    vector<position> libres = casesPourObjets(laCarte);
    for (unsigned i = 0; i < kNbTeleportAleatoire && !libres.empty(); i = i + 1) {
        position place = prendreAuHasard(libres);
        laCarte.grille[place.ordonnee][place.abscisse] = kTeleporteur;
    }
    for (unsigned i = 0; i < kNbBonusAleatoire && !libres.empty(); i = i + 1) {
        position place = prendreAuHasard(libres);
        laCarte.grille[place.ordonnee][place.abscisse] = kBonus;
    }
    for (unsigned i = 0; i < kNbGardesAleatoire && !libres.empty(); i = i + 1) {
        laCarte.gardes.push_back(prendreAuHasard(libres));
    }
}

// verifie que le drapeau est atteignable, en ouvrant les portes avec les cles trouvees
static bool drapeauAccessible (matrice2D grille, const position & depart,
                               const position & drapeau) {
    unsigned nbOuvertes = 0;
    while (true) {
        vector<vector<int>> distances = calculerDistances(grille, depart);
        if (distances[drapeau.ordonnee][drapeau.abscisse] != kInaccessible) {
            return true;
        }
        unsigned nbCles = 0;
        vector<position> portes; // portes touchant la zone atteinte
        for (unsigned i = 0; i < grille.size(); i = i + 1) {
            for (unsigned j = 0; j < grille[i].size(); j = j + 1) {
                if (grille[i][j] == kCle && distances[i][j] != kInaccessible) {
                    nbCles = nbCles + 1;
                }
                for (unsigned sens = 0; sens < kNbDirections && grille[i][j] == kPorte; sens = sens + 1) {
                    int lig = static_cast<int>(i) + kDecalageLigne[sens];
                    int col = static_cast<int>(j) + kDecalageColonne[sens];
                    if (estLibre(grille, lig, col) && distances[lig][col] != kInaccessible) {
                        portes.push_back({j, i});
                        break;
                    }
                }
            }
        }
        if (portes.empty() || nbCles <= nbOuvertes) {
            return false;
        }
        grille[portes[0].ordonnee][portes[0].abscisse] = kVide;
        nbOuvertes = nbOuvertes + 1;
    }
}

// valeurs lues dans l'en-tete d'un niveau (-1 : absente)
struct enTete {
    int nbLignes = -1;
    int nbColonnes = -1;
    int ordonnee1 = -1, abscisse1 = -1;
    int ordonnee2 = -1, abscisse2 = -1;
    int ordonneeD = -1, abscisseD = -1;
};

// lit les lignes jusqu'a "grille:", renvoie true si cette ligne a ete trouvee
static bool lireEnTete (ifstream & ifs, enTete & valeurs) {
    string section;
    string ligneCourante;
    while (getline(ifs, ligneCourante)) {
        supprimerBOM(ligneCourante);
        size_t posSep = ligneCourante.find(kSeparateur);
        if (posSep == string::npos) {
            continue;
        }
        string cle = nettoyer(ligneCourante.substr(0, posSep));
        string valeur = nettoyer(ligneCourante.substr(posSep + 1));
        if (cle == kCleGrille) {
            return true;
        }
        if (cle == kCleJoueur || cle == kCleJoueur2 || cle == kCleDrapeau) {
            section = cle;
        }
        else if (estNombre(valeur)) {
            int nombre = stoi(valeur);
            bool estY = cle == kCleOrdonnee;
            bool estX = cle == kCleAbscisse;
            if (cle == kCleNbLignes) valeurs.nbLignes = nombre;
            else if (cle == kCleNbColonnes) valeurs.nbColonnes = nombre;
            else if (estY && section == kCleJoueur) valeurs.ordonnee1 = nombre;
            else if (estX && section == kCleJoueur) valeurs.abscisse1 = nombre;
            else if (estY && section == kCleJoueur2) valeurs.ordonnee2 = nombre;
            else if (estX && section == kCleJoueur2) valeurs.abscisse2 = nombre;
            else if (estY && section == kCleDrapeau) valeurs.ordonneeD = nombre;
            else if (estX && section == kCleDrapeau) valeurs.abscisseD = nombre;
        }
    }
    return false;
}

// lit la grille ; les gardes sont ranges a part
static bool lireGrille (ifstream & ifs, unsigned nbLignes, unsigned nbColonnes, carte & laCarte) {
    const string autorises = {kMur, kVide, kCle, kPorte, kTeleporteur, kBonus, kGarde};
    string ligneCourante;
    for (unsigned i = 0; i < nbLignes; i = i + 1) {
        if (!getline(ifs, ligneCourante)) {
            cout << "Erreur : la grille est incomplete." << endl;
            return false;
        }
        supprimerRetourChariot(ligneCourante);
        if (ligneCourante.size() < kIndentationGrille
            || ligneCourante.substr(0, kIndentationGrille) != string(kIndentationGrille, kEspace)) {
            cout << "Erreur : ligne " << i << " de la grille mal indentee." << endl;
            return false;
        }
        string contenu = ligneCourante.substr(kIndentationGrille);
        if (contenu.size() != nbColonnes) {
            cout << "Erreur : la ligne " << i << " n'a pas " << nbColonnes << " colonnes." << endl;
            return false;
        }
        if (contenu.find_first_not_of(autorises) != string::npos) {
            cout << "Erreur : caractere inconnu dans la grille." << endl;
            return false;
        }
        for (unsigned j = 0; j < contenu.size(); j = j + 1) {
            if (contenu[j] == kGarde) {
                laCarte.gardes.push_back({j, i});
                contenu[j] = kVide;
            }
        }
        laCarte.grille.push_back(ligne(contenu.begin(), contenu.end()));
    }
    while (getline(ifs, ligneCourante)) {
        if (!nettoyer(ligneCourante).empty()) {
            cout << "Erreur : du texte suit la grille." << endl;
            return false;
        }
    }
    return true;
}

// la case est-elle dans la grille et vide ?
static bool caseDeDepartValide (const matrice2D & grille, int lig, int col) {
    return lig >= 0 && col >= 0 && lig < static_cast<int>(grille.size())
           && col < static_cast<int>(grille[0].size()) && grille[lig][col] == kVide;
}

bool initJeuFichier (const string & nomFichier, carte & laCarte, const parametres & params) {
    ifstream ifs(nomFichier);
    if (!ifs.is_open()) {
        cout << "Erreur : impossible d'ouvrir " << nomFichier << endl;
        return false;
    }
    enTete lu;
    if (!lireEnTete(ifs, lu) || lu.nbLignes <= 0 || lu.nbColonnes <= 0
        || lu.nbLignes > static_cast<int>(kTailleMax)
        || lu.nbColonnes > static_cast<int>(kTailleMax)) {
        cout << "Erreur : en-tete du niveau incorrect dans " << nomFichier << endl;
        return false;
    }
    carte lue;
    if (!lireGrille(ifs, lu.nbLignes, lu.nbColonnes, lue)) {
        return false;
    }
    if (lu.ordonnee2 < 0 || lu.abscisse2 < 0) { // pas de joueur2 : meme depart
        lu.ordonnee2 = lu.ordonnee1;
        lu.abscisse2 = lu.abscisse1;
    }
    if (!caseDeDepartValide(lue.grille, lu.ordonnee1, lu.abscisse1)
        || !caseDeDepartValide(lue.grille, lu.ordonnee2, lu.abscisse2)
        || !caseDeDepartValide(lue.grille, lu.ordonneeD, lu.abscisseD)) {
        cout << "Erreur : depart ou drapeau absent, hors grille ou sur une case occupee." << endl;
        return false;
    }
    lue.depart1 = {static_cast<unsigned>(lu.abscisse1), static_cast<unsigned>(lu.ordonnee1)};
    lue.depart2 = {static_cast<unsigned>(lu.abscisse2), static_cast<unsigned>(lu.ordonnee2)};
    lue.drapeau = {static_cast<unsigned>(lu.abscisseD), static_cast<unsigned>(lu.ordonneeD)};
    if (memePosition(lue.depart1, lue.drapeau) || memePosition(lue.depart2, lue.drapeau)) {
        cout << "Erreur : un joueur commence sur le drapeau." << endl;
        return false;
    }
    if (!drapeauAccessible(lue.grille, lue.depart1, lue.drapeau)
        || !drapeauAccessible(lue.grille, lue.depart2, lue.drapeau)) {
        cout << "Erreur : le drapeau est inaccessible." << endl;
        return false;
    }
    lue.grille[lue.drapeau.ordonnee][lue.drapeau.abscisse] = params.symboleDrapeau;
    laCarte = lue;
    return true;
}
