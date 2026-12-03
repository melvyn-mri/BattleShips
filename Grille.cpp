#include "Grille.h"
#include <iostream>

using namespace std;

Grille::Grille() : mat(N, vector<int>(N, EAU)) {}

bool Grille::Ajoute(const Batteau& b, int taille) {
	if (!b.TestValid(taille, N)) {
		return false;
	}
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


bool Grille::Finish() const{
	for (const Batteau& b : flotte) {
		if (!b.TestFinish()) {
			return false;
		}
	}
	return !flotte.empty();
}

void Grille::Affiche(bool cacher)const {
	const char symb[] = { '.','B','o','X' };
	cout << "  ";
	for (int c = 0; c < N; c++) {
		cout << (c+1) %10<<' ';
	}
	cout << '\n';

	for (int l = 0; l < N; l++) {
		cout << ' ' << char('A'+l) << ' ';
		for (int c = 0; c < N; c++) {
			int etat = mat[l][c];
			if (cacher && etat == BATEAU) {
				etat = EAU;
			}
			cout << symb[etat] << ' ';
		}
		cout << '\n';
	}

}