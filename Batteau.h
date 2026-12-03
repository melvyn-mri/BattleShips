#pragma once

// Un bateau occupe une ligne droite de cases, de (l1,c1) a (l2,c2) inclus.
class Batteau
{
public:
	Batteau(int l1, int c1, int l2, int c2);

	int Taille() const;
	bool TestValid(int taille, int n) const; // droit, bonne taille, dans une grille n x n
	bool Contient(int l, int c) const;
	bool TestHit(int l, int c);              // compte le coup si la case est sur le bateau
	bool TestFinish() const;                 // coule ?

private:
	int l1, c1, l2, c2;
	int hits = 0;
};

