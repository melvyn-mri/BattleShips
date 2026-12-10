/**
 * @file Main.cpp
 * @brief Point d'entree : lance une partie de bataille navale a deux joueurs.
 *
 * @mainpage BattleShips
 * Bataille navale en console pour deux joueurs sur le meme ordinateur.
 * - Partie : deroulement du jeu (placement, tours, fin de partie).
 * - Grille : plateau d'un joueur, sa flotte et l'etat des cases.
 * - Batteau : un bateau et les coups qu'il a recus.
 *
 * Les diagrammes UML sont dans le dossier UML/.
 */
#include "Partie.h"

/// @brief Place les flottes puis fait jouer les joueurs a tour de role jusqu'a la victoire.
int main()
{
	Partie partie;
	partie.Start();
	for (int j = 0; !partie.End(); j = 1 - j)
		partie.Tour(j);
}
