#pragma once
#include <vector>
#include "Batteau.h"

using namespace std;
class Grille
{
public :
	static const int N = 10;
	enum Etat { EAU,BATEAU,RATE,TOUCHE};
	enum Resultat { INVALIDE, A_L_EAU, TOUCHE_, COULE };


	bool Ajoute(const Batteau& b, int taille);
	Resultat Play(int l, int c);
	bool Finish() const;
	void Affiche(bool cacher)const;

	Grille();

private :
	vector<Batteau> flotte;
	vector<vector<int>> mat;
	int TestHit(int l, int c);

};

