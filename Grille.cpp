/**
 * @file Grille.cpp
 * @brief Implementation de la classe Grille.
 */

#include "Grille.h"
#include <iostream>

using namespace std;

Grille::Grille() : mat(N, vector<int>(N, EAU)) {}

bool Grille::Ajoute(const Batteau& b, int taille) {
	if (!b.TestValid(taille, N)) {
		return false;
	}
	// V2RIFIE TOUTES LES CASES AVANT D EN MODIFIER UNE SEULE.
	for (int l = 0; l < N; l++) {
		for (int c = 0; c < N; c++) {
			if (b.Contient(l, c) && mat[l][c]!= EAU) {
				return false;
			}
		}
	}
	for (int l = 0; l < N; l++) {
		for (int c = 0; c < N; c++) {
			if (b.Contient(l, c)) {
				mat[l][c]= BATEAU;
			}
		}
	}

	flotte.push_back(b);
	return true;

}

bool Grille::CaseJouable(int l, int c) const {
	bool dansGrille = l >= 0 && l < N && c >= 0 && c < N;
	return dansGrille && (mat[l][c] == EAU || mat[l][c] == BATEAU);
}

Grille::Resultat Grille::Play(int l, int c) {
	if (l < 0 || l >= N || c < 0 || c >= N || mat[l][c]==RATE || mat[l][c]==TOUCHE) {
		return INVALIDE;
	}

	int i = TestHit(l, c);
	if (i < 0) {
		mat[l][c] = RATE;
		return A_L_EAU;
	}
	mat[l][c] = TOUCHE;

	return flotte[i].TestFinish() ? COULE : TOUCHE_;
}

int Grille::TestHit(int l, int c) {
	for (size_t i = 0; i < flotte.size(); i++) {
		if (flotte[i].TestHit(l, c)) {
			return (int)i;
		}
	}
	return -1;
}

void Grille::AfficheLigne(int l, bool cacher) const {
	const char symb[] = { '.','B','o','X' };	// symboles pour EAU, BATEAU, RATE, TOUCHE
	cout << ' ' << char('A' + l) << ' ';
	for (int c = 0; c < N; c++) {
		int etat = mat[l][c];
		if (cacher && etat == BATEAU) {
			etat = EAU;
		}
		cout << symb[etat] << ' ';
	}
	cout << '\n';
}


bool Grille::Finish() const{
	for (const Batteau& b : flotte) {
		if (!b.TestFinish()) {
			return false;
		}
	}
	// Une grille sans bateaux n'est pas "perdue", la partie n'a pas encore commencé.
	return !flotte.empty();
}

void Grille::Affiche(bool cacher)const {
	
	cout << "  ";
	for (int c = 0; c < N; c++) {
		cout << (c+1) %10<<' '; // Pour l'allignement, cela affiche 0 au lieu de 10.
	}
	cout << '\n';

	for (int l = 0; l < N; l++) {
		AfficheLigne(l, cacher);
	}

}