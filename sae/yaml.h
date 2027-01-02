/**
 * @file yaml.h
 * @brief Petites fonctions communes a la lecture des fichiers YAML
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic).
 */
#ifndef YAML_H
#define YAML_H

#include <string>
using namespace std;

/**
 * @brief Enleve les espaces au debut et a la fin d'un texte
 * @param texte : le texte a nettoyer
 * @return le texte nettoye (vide s'il ne contenait que des espaces)
 */
string nettoyer (const string & texte);

/**
 * @brief Teste si un texte est un nombre entier positif
 * @param texte : le texte a tester
 * @return true s'il contient de 1 a kNbChiffresMax chiffres, et rien d'autre
 */
bool estNombre (const string & texte);

/**
 * @brief Enleve le retour chariot final d'une ligne (fichiers crees sous Windows)
 * @param texte : la ligne a modifier
 */
void supprimerRetourChariot (string & texte);

/**
 * @brief [IA] Enleve la marque UTF-8 (BOM) au debut d'une ligne
 * @param texte : la ligne a modifier
 */
void supprimerBOM (string & texte);

#endif // YAML_H
