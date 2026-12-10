/**
 * @file Batteau.h
 * @brief Declaration de la classe Batteau.
 */
#pragma once

 /**
  * @brief Un bateau occupe une ligne droite de cases, de (l1,c1) a (l2,c2) inclus.
  *
  * Les coordonnees sont des indices a partir de 0 (ligne A = 0, colonne 1 = 0).
  * Le bateau compte les coups recus pour savoir s'il est coule.
  */
class Batteau
{
public:
	/**
	 * @brief Cree un bateau entre deux cases, dans n'importe quel ordre.
	 * @param l1 Ligne de la premiere case.
	 * @param c1 Colonne de la premiere case.
	 * @param l2 Ligne de la derniere case.
	 * @param c2 Colonne de la derniere case.
	 */
	Batteau(int l1, int c1, int l2, int c2);

	/**
	 * @brief Nombre de cases occupees par le bateau.
	 * @return La taille du bateau.
	 */
	int Taille() const;

	/**
	 * @brief Donne la i-eme case du bateau, en partant de sa premiere case.
	 * @param i Indice de la case, de 0 a Taille() - 1.
	 * @param[out] l Ligne de la case.
	 * @param[out] c Colonne de la case.
	 */
	void Case(int i, int& l, int& c) const;

	/**
	 * @brief Verifie que le bateau est droit, de la bonne taille et dans la grille.
	 * @param taille Taille attendue.
	 * @param n Cote de la grille (n x n).
	 * @return true si le placement est valide.
	 */
	bool TestValid(int taille, int n) const;

	/**
	 * @brief Indique si une case fait partie du bateau.
	 * @param l Ligne de la case.
	 * @param c Colonne de la case.
	 * @return true si la case est sur le bateau.
	 */
	bool Contient(int l, int c) const;

	/**
	 * @brief Enregistre un tir : compte un coup si la case est sur le bateau.
	 * @param l Ligne visee.
	 * @param c Colonne visee.
	 * @return true si le bateau est touche.
	 */
	bool TestHit(int l, int c);

	/**
	 * @brief Indique si le bateau est coule.
	 * @return true si toutes ses cases ont ete touchees.
	 */
	bool TestFinish() const;

private:
	int l1; ///< Ligne de la premiere case (la plus petite).
	int c1; ///< Colonne de la premiere case (la plus petite).
	int l2; ///< Ligne de la derniere case.
	int c2; ///< Colonne de la derniere case.
	int hits = 0; ///< Nombre de coups recus.
};