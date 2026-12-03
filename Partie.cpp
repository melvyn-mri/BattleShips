#include "Partie.h"
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>

static const int TAILLES[] = { 5, 4, 3, 3, 2 };

// Lit une case du type "B7" (ligne A-J, colonne 1-10). Quitte si l'entree est fermee.
static bool LireCase(int& l, int& c)
{
	std::string s;
	if (!(std::cin >> s)) {
		std::cout << "\nEntree fermee, fin du programme.\n";
		std::exit(0);
	}
	if (s.size() < 2 || s.size() > 3)
		return false;
	l = std::toupper((unsigned char)s[0]) - 'A';
	try { c = std::stoi(s.substr(1)) - 1; }
	catch (...) { return false; }
	return l >= 0 && l < Grille::N && c >= 0 && c < Grille::N;
}

void Partie::Start()
{
	for (int j = 0; j < 2; j++) {
		std::cout << "\n=== Joueur " << j + 1 << " : placez vos bateaux ===\n";
		for (int taille : TAILLES) {
			for (;;) {
				grilles[j].Affiche(false);
				std::cout << "Bateau de taille " << taille << " - case de debut et de fin (ex: A1 A" << taille << ") : ";
				int l1, c1, l2, c2;
				bool ok1 = LireCase(l1, c1);
				bool ok2 = LireCase(l2, c2);
				if (ok1 && ok2 && grilles[j].Ajoute(Batteau(l1, c1, l2, c2), taille))
					break;
				std::cout << "Placement invalide, recommencez.\n";
			}
		}
		grilles[j].Affiche(false);
		std::cout << std::string(40, '\n'); // cache la grille avant que l'autre joueur arrive
	}
}

void Partie::Affiche(int j) const
{
	std::cout << "\n--- Votre grille (joueur " << j + 1 << ") ---\n";
	grilles[j].Affiche(false);
	std::cout << "--- Grille adverse ---\n";
	grilles[1 - j].Affiche(true);
}

void Partie::Tour(int j)
{
	Affiche(j);
	for (;;) {
		std::cout << "Joueur " << j + 1 << ", case a viser : ";
		int l, c;
		Grille::Resultat r = LireCase(l, c) ? grilles[1 - j].Play(l, c) : Grille::INVALIDE;
		switch (r) {
		case Grille::INVALIDE: std::cout << "Case invalide ou deja visee.\n"; continue;
		case Grille::A_L_EAU:  std::cout << "A l'eau.\n"; break;
		case Grille::TOUCHE_:  std::cout << "Touche !\n"; break;
		case Grille::COULE:    std::cout << "Touche, coule !\n"; break;
		}
		break;
	}
	if (grilles[1 - j].Finish())
		std::cout << "\n*** Le joueur " << j + 1 << " a gagne ! ***\n";
}

bool Partie::End() const
{
	return grilles[0].Finish() || grilles[1].Finish();
}
