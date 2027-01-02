/**
 * @file scores.h
 * @brief Sauvegarde et chargement du classement Top 10 (YAML)
 *
 * SOURCE : code de l'equipe, modifie par une IA (Claude, Anthropic).
 * Seule cette mention a ete ajoutee ; voir scores.cpp.
 */
#ifndef SCORES_H
#define SCORES_H

#include <string>
#include <vector>
#include "type.h"
using namespace std;

/**
 * @brief Charge les scores depuis un fichier YAML
 * @param nomFichier : le fichier de scores
 * @return les scores lus (vecteur vide si le fichier n'existe pas)
 */
vector<score> chargerScores (const string & nomFichier);

/**
 * @brief Ajoute un score, trie par nombre de coups croissant et garde les kNbMaxScores meilleurs
 * @param listeScores : le classement (modifié)
 * @param nouveauScore : le score à ajouter
 */
void ajouterScore (vector<score> & listeScores, const score & nouveauScore);

/**
 * @brief Écrit le classement dans un fichier YAML
 * @param nomFichier : le fichier à écrire
 * @param listeScores : le classement
 * @return true si l'écriture a réussi
 */
bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores);

#endif // SCORES_H
