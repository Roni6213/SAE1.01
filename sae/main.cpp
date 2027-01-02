/**
 * @file main.cpp
 * @brief Point d'entree du jeu
 *
 * SOURCE : code ecrit par une IA (Claude, Anthropic).
 */
#include <cstdlib>
#include <ctime>
#include "jeu.h"
#include "menu.h"

/**
 * @brief Initialise le hasard et la console, puis lance le menu
 * @return 0 si tout s'est bien passe
 */
int main () {
    srand(time(nullptr));
    preparerConsole();
    ppal();
    return 0;
}
