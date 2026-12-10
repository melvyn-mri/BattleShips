/**
 * @file Partie.h
 * @brief Declaration de la classe Partie.
 */
#pragma once
#include "Grille.h"

/**
 * @brief Partie de bataille navale a deux joueurs sur la meme console.
 *
 * Le joueur j (0 ou 1) possede grilles[j] ; il tire sur grilles[1 - j].
 */
class Partie
{
public:
	/// @brief Chaque joueur place sa flotte, l'un apres l'autre.
	void Start();

	/**
	 * @brief Le joueur j tire une fois sur la grille de l'adversaire.
	 * @param j Numero du joueur (0 ou 1).
	 */
	void Tour(int j);

	/**
	 * @brief Affiche la grille du joueur j et ce qu'il sait de la grille adverse.
	 * @param j Numero du joueur (0 ou 1).
	 */
	void Affiche(int j) const;

	/**
	 * @brief Indique si la partie est finie.
	 * @return true si une des deux flottes est entierement coulee.
	 */
	bool End() const;

private:
	Grille grilles[2]; ///< Une grille par joueur.

	/**
	 * @brief Demande au joueur j de placer un bateau jusqu'a ce que le placement soit valide.
	 * @param j Numero du joueur (0 ou 1).
	 * @param taille Taille du bateau a placer.
	 */
	void PlaceBateau(int j, int taille);
};
