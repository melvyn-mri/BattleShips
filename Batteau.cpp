/**
 * @file Batteau.cpp
 * @brief Implementation de la classe Batteau.
 */
#include "Batteau.h"

#include <algorithm>

 // Les coordonnees sont triees pour que (l1,c1) soit toujours la premiere case.
Batteau::Batteau(int a, int b, int c, int d)
	: l1(std::min(a, c)), c1(std::min(b, d)), l2(std::max(a, c)), c2(std::max(b, d))
{
}

int Batteau::Taille() const
{
	return (l2 - l1) + (c2 - c1) + 1;
}

void Batteau::Case(int i, int& l, int& c) const
{
	// Bateau horizontal : on avance en colonne, sinon en ligne.
	bool horizontal = l1 == l2;
	l = horizontal ? l1 : l1 + i;
	c = horizontal ? c1 + i : c1;
}

bool Batteau::TestValid(int taille, int n) const
{
	bool droit = l1 == l2 || c1 == c2;
	return droit && Taille() == taille && l1 >= 0 && c1 >= 0 && l2 < n && c2 < n;
}

bool Batteau::Contient(int l, int c) const
{
	return l >= l1 && l <= l2 && c >= c1 && c <= c2;
}

bool Batteau::TestHit(int l, int c)
{
	if (!Contient(l, c))
		return false;
	hits++;
	return true;
}

bool Batteau::TestFinish() const
{
	return hits >= Taille();
}