#pragma once
#include "Grille.h"


class Partie
{
public:
	void Start();
	void Tour(int j);
	void Affiche(int j) const;
	bool End() const;

private:
	Grille grilles[2];
};
