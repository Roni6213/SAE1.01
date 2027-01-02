/**
 * @file labyrinthe.cpp
 * @brief Génération et chargement des labyrinthes
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * Les parties ecrites ou corrigees par l'IA sont signalees par [IA].
 */
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include "labyrinthe.h"
#include "yaml.h"
using namespace std;

bool estValide (const matrice2D & mat, int lig, int col, const parametres & params) {
    int nbLignes = mat.size();
    int nbColonnes = mat[0].size();
    return lig >= kDebutLaby && lig < nbLignes - 1
           && col >= kDebutLaby && col < nbColonnes - 1
           && mat[lig][col] == params.symboleMur;
}

// Mélange un vecteur (échange aléatoire)
static void melanger (vector<unsigned> & v) {
    for (unsigned i = v.size() - 1; i > 0; i = i - 1) {
        unsigned j = rand() % (i + 1);
        unsigned temp = v[i];
        v[i] = v[j];
        v[j] = temp;
    }
}

// Creuse le labyrinthe à partir de la case (lig, col)
static void creuser (matrice2D & mat, int lig, int col, const parametres & params) {
    const int dLig[kNbDirections] = {-kPasCreusage, 0, kPasCreusage, 0};
    const int dCol[kNbDirections] = {0, kPasCreusage, 0, -kPasCreusage};

    mat[lig][col] = params.symboleVide;

    vector<unsigned> ordre = {0, 1, 2, 3};
    melanger(ordre);

    for (unsigned i = 0; i < ordre.size(); i = i + 1) {
        int d = ordre[i];
        int nLig = lig + dLig[d];
        int nCol = col + dCol[d];
        if (estValide(mat, nLig, nCol, params)) {
            // on casse aussi le mur entre les deux cases
            mat[lig + dLig[d] / kPasCreusage][col + dCol[d] / kPasCreusage] = params.symboleVide;
            creuser(mat, nLig, nCol, params);
        }
    }
}

void genererLabyrinthe (matrice2D & mat, unsigned nbLignes, unsigned nbColonnes,
                       position & posJoueur, position & posDrapeau,
                       const parametres & params) {
    if (nbLignes < kTailleMin) nbLignes = kTailleMin;
    if (nbColonnes < kTailleMin) nbColonnes = kTailleMin;
    if (nbLignes > kTailleMax) nbLignes = kTailleMax;       // [IA]
    if (nbColonnes > kTailleMax) nbColonnes = kTailleMax;   // [IA]
    if (nbLignes % 2 == 0) nbLignes = nbLignes + 1;
    if (nbColonnes % 2 == 0) nbColonnes = nbColonnes + 1;

    mat.assign(nbLignes, ligne(nbColonnes, params.symboleMur));
    creuser(mat, kDebutLaby, kDebutLaby, params);

    // joueur en haut à droite, drapeau en bas à gauche
    posJoueur.ordonnee = kDebutLaby;
    posJoueur.abscisse = nbColonnes - 2;
    posDrapeau.ordonnee = nbLignes - 2;
    posDrapeau.abscisse = kDebutLaby;

    mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = params.symboleDrapeau;
}

// [IA] parcourt les cases libres depuis le joueur pour savoir si le drapeau est accessible
static bool drapeauAccessible (const matrice2D & grille, const position & joueur,
                               const position & drapeau, const parametres & params) {
    const int dLig[kNbDirections] = {-1, 0, 1, 0};
    const int dCol[kNbDirections] = {0, 1, 0, -1};
    const int nbLignes = grille.size();
    const int nbColonnes = grille[0].size();

    vector<vector<bool>> dejaVue(nbLignes, vector<bool>(nbColonnes, false));
    vector<position> aVisiter = {joueur};
    dejaVue[joueur.ordonnee][joueur.abscisse] = true;

    while (!aVisiter.empty()) {
        position courante = aVisiter.back();
        aVisiter.pop_back();
        for (unsigned d = 0; d < kNbDirections; d = d + 1) {
            int lig = static_cast<int>(courante.ordonnee) + dLig[d];
            int col = static_cast<int>(courante.abscisse) + dCol[d];
            if (lig >= 0 && lig < nbLignes && col >= 0 && col < nbColonnes
                && !dejaVue[lig][col] && grille[lig][col] != params.symboleMur) {
                dejaVue[lig][col] = true;
                aVisiter.push_back({static_cast<unsigned>(col), static_cast<unsigned>(lig)});
            }
        }
    }
    return dejaVue[drapeau.ordonnee][drapeau.abscisse];
}

bool initJeuFichier (const string & nomFichier, matrice2D & mat,
                    position & posJoueur, position & posDrapeau,
                    const parametres & params) {
    ifstream ifs(nomFichier);
    if (!ifs.is_open()) {
        cout << "Erreur : impossible d'ouvrir " << nomFichier << endl;
        return false;
    }

    int nbLignes = -1;
    int nbColonnes = -1;
    int ordJ = -1, absJ = -1, ordD = -1, absD = -1;
    string section = "";
    bool grilleTrouvee = false;
    string ligneCourante;

    // 1) en-tête du fichier, jusqu'à la ligne "grille:"
    while (!grilleTrouvee && getline(ifs, ligneCourante)) {
        size_t posSep = ligneCourante.find(kSeparateur);
        if (posSep != string::npos) {
            string cle = nettoyer(ligneCourante.substr(0, posSep));
            string valeur = nettoyer(ligneCourante.substr(posSep + 1));

            if (cle == kCleGrille) {
                grilleTrouvee = true;
            }
            else if (cle == kCleJoueur || cle == kCleDrapeau) {
                section = cle;
            }
            else if (estNombre(valeur)) {
                int nombre = stoi(valeur);
                if (cle == kCleNbLignes) nbLignes = nombre;
                else if (cle == kCleNbColonnes) nbColonnes = nombre;
                else if (cle == kCleOrdonnee && section == kCleJoueur) ordJ = nombre;
                else if (cle == kCleAbscisse && section == kCleJoueur) absJ = nombre;
                else if (cle == kCleOrdonnee && section == kCleDrapeau) ordD = nombre;
                else if (cle == kCleAbscisse && section == kCleDrapeau) absD = nombre;
            }
        }
    }

    if (!grilleTrouvee || nbLignes <= 0 || nbColonnes <= 0
        || ordJ < 0 || absJ < 0 || ordD < 0 || absD < 0) {
        cout << "Erreur : en-tete du niveau incorrect dans " << nomFichier << endl;
        return false;
    }

    // [IA]
    if (nbLignes > static_cast<int>(kTailleMax) || nbColonnes > static_cast<int>(kTailleMax)) {
        cout << "Erreur : grille trop grande (maximum " << kTailleMax << ")." << endl;
        return false;
    }

    unsigned nbLig = nbLignes;
    unsigned nbCol = nbColonnes;
    position joueur = {static_cast<unsigned>(absJ), static_cast<unsigned>(ordJ)};
    position drapeau = {static_cast<unsigned>(absD), static_cast<unsigned>(ordD)};

    if (joueur.ordonnee >= nbLig || joueur.abscisse >= nbCol
        || drapeau.ordonnee >= nbLig || drapeau.abscisse >= nbCol) {
        cout << "Erreur : joueur ou drapeau hors de la grille." << endl;
        return false;
    }

    // 2) lecture de la grille
    matrice2D grille;
    for (unsigned i = 0; i < nbLig; i = i + 1) {
        if (!getline(ifs, ligneCourante)) {
            cout << "Erreur : la grille est incomplete." << endl;
            return false;
        }
        supprimerRetourChariot(ligneCourante);
        if (ligneCourante.size() < kIndentationGrille) {
            cout << "Erreur : ligne " << i << " de la grille trop courte." << endl;
            return false;
        }
        // [IA] sinon les 2 premiers caracteres etaient supprimes sans verification
        if (ligneCourante.substr(0, kIndentationGrille) != string(kIndentationGrille, kEspace)) {
            cout << "Erreur : ligne " << i << " de la grille mal indentee." << endl;
            return false;
        }
        string contenu = ligneCourante.substr(kIndentationGrille);
        if (contenu.size() != nbCol) {
            cout << "Erreur : la ligne " << i << " n'a pas " << nbCol << " colonnes." << endl;
            return false;
        }

        ligne uneLigne;
        for (unsigned j = 0; j < contenu.size(); j = j + 1) {
            if (contenu[j] == kMur) {
                uneLigne.push_back(params.symboleMur);
            }
            else if (contenu[j] == kVide) {
                uneLigne.push_back(params.symboleVide);
            }
            else {
                cout << "Erreur : caractere inconnu dans la grille." << endl;
                return false;
            }
        }
        grille.push_back(uneLigne);
    }
    // [IA] apres la grille, seules des lignes vides sont acceptees
    while (getline(ifs, ligneCourante)) {
        if (!nettoyer(ligneCourante).empty()) {
            cout << "Erreur : du texte suit la grille (nbLignes trop petit ?)." << endl;
            return false;
        }
    }

    // 3) vérification de la cohérence
    if (grille[joueur.ordonnee][joueur.abscisse] == params.symboleMur
        || grille[drapeau.ordonnee][drapeau.abscisse] == params.symboleMur) {
        cout << "Erreur : le joueur ou le drapeau est sur un mur." << endl;
        return false;
    }
    if (joueur.ordonnee == drapeau.ordonnee && joueur.abscisse == drapeau.abscisse) {
        cout << "Erreur : le joueur et le drapeau sont sur la meme case." << endl;
        return false;
    }

    // [IA]
    if (!drapeauAccessible(grille, joueur, drapeau, params)) {
        cout << "Erreur : le drapeau est inaccessible." << endl;
        return false;
    }

    grille[joueur.ordonnee][joueur.abscisse] = params.symboleJoueur;
    grille[drapeau.ordonnee][drapeau.abscisse] = params.symboleDrapeau;

    mat = grille;
    posJoueur = joueur;
    posDrapeau = drapeau;
    return true;
}
