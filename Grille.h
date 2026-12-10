/**
 * @file Grille.h
 * @brief Declaration de la classe Grille.
 */

#pragma once
#include <vector>
#include "Batteau.h"

 /**
  * @brief Plateau de jeu d'un joueur : sa flotte et l'etat de chaque case.
  *
  * Le joueur y place ses bateaux, puis l'adversaire tire dessus avec Play().
  */


using namespace std;
class Grille
{
public :
	static const int N = 10; ///< Cote de la grille (N x N).
	/// @brief Etat d'une case de la grille.

	enum Etat { EAU,	///< Case vide, pas encore visée.
		BATEAU,		 ///< Case occupée par un bateau, pas encore visée.
		RATE,			///< Tir sur une case vide.
		TOUCHE};		///<Tir sur un bateau.

	/// @brief Resultat d'un tir sur la grille.
	enum Resultat {
		INVALIDE, ///< Case deja visee ou hors de la grille.
		A_L_EAU,	///< Aucun bateau n'est touche.
		TOUCHE_,	///< Un bateau est touche mais pas encore coule.
		COULE		///< Le tir a coule un bateau.
	};	

	/**
	 * @brief Place un bateau sur la grille.
	 * @param b Bateau a placer.
	 * @param taille Taille que le bateau doit avoir.
	 * @return false si le bateau est invalide ou chevauche un autre bateau.
	 */
	bool Ajoute(const Batteau& b, int taille);

	/**
	 * @brief Tir de l'adversaire sur une case.
	 * @param l Ligne visee.
	 * @param c Colonne visee.
	 * @return Le resultat du tir.
	 */
	Resultat Play(int l, int c);

	/**
	 * @brief Indique si toute la flotte est coulee.
	 * @return true si la flotte n'est pas vide et que tous ses bateaux sont coules.
	 */
	bool Finish() const;

	/**
	 * @brief Affiche la grille dans la console.
	 * @param cacher true pour la vue de l'adversaire (bateaux non touches caches).
	 */
	void Affiche(bool cacher)const;

	/// @brief Cree une grille vide, sans bateaux.
	Grille();

private :
	vector<Batteau> flotte;///<Batteaux placés sur la grille.
	vector<vector<int>> mat;	///< Etat de chaque case de la grille (EAU, BATEAU, RATE, TOUCHE).

	/**
	 * @brief Cherche le bateau touche par un tir et lui compte le coup.
	 * @param l Ligne visee.
	 * @param c Colonne visee.
	 * @return L'indice du bateau touche dans flotte, ou -1 si aucun.
	 */
	int TestHit(int l, int c);

	/**
	 * @brief Indique si on peut tirer sur une case.
	 * @param l Ligne visee.
	 * @param c Colonne visee.
	 * @return true si la case est dans la grille et pas encore visee.
	 */
	bool CaseJouable(int l, int c) const;

	/**
	 * @brief Affiche une ligne de la grille.
	 * @param l Indice de la ligne.
	 * @param cacher true pour cacher les bateaux non touches.
	 */
	void AfficheLigne(int l, bool cacher) const;

};

