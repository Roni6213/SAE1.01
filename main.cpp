/**
 * @file main.cpp
 * @brief Capture the flag
 */
#include <iostream>
#include <vector>
#include <map>
#include <iomanip>
#include <string>
#include <type.h>
#include <constantes.h>
#include <labyrinthe.h>
#include <scores.h>
using namespace std;

/**
 * @date 14/12/26
 * @author Roni CELIK, Matias DEFER, Abderrahman ID-YASSI
 * @brief demandez un pseudo et enregistre le score + l'affiche
 * @param nbCoups : Le score du joueur
 * @param niveau : Le nom du niveau joué
 */
void enregistrerScore (unsigned nbCoups, const string & niveau) {
    score s;
    cout << "Pseudo du joueur : ";
    cin >> s.pseudo;
    s.nbCoups = nbCoups;
    s.niveau = niveau;

    vector<score> scores = chargerScores, scores);
    ajouterScore(scores, s);
    afficherTop10(scores);

}

int main()
{
    cout << "Hello World!" << endl;
    return 0;
}
