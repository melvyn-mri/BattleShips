/**
 * @file Partie.cpp
 * @brief Implementation de la classe Partie et lecture des saisies du joueur.
 */
#include "Partie.h"
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>

/// Tailles des bateaux de chaque flotte, dans l'ordre de placement.
static const int TAILLES[] = {5,4,3,3,2 };

/**
 * @brief Lit une case saisie au clavier, du type "B7" (ligne A-J, colonne 1-10).
 * @param[out] l Ligne lue (0 a Grille::N - 1).
 * @param[out] c Colonne lue (0 a Grille::N - 1).
 * @return false si la saisie n'est pas une case de la grille.
 * @note Quitte le programme si l'entree est fermee, pour ne pas boucler a l'infini.
 */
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
	catch (...) { return false; } // "B?" : pas un nombre
	return l >= 0 && l < Grille::N && c >= 0 && c < Grille::N;
}

void Partie::PlaceBateau(int j, int taille)
{
	for (;;) {
		grilles[j].Affiche(false);
		std::cout << "Bateau de taille " << taille << " - case de debut et de fin (ex: A1 A" << taille << ") : ";
		int l1, c1, l2, c2;
		bool ok1 = LireCase(l1, c1);
		bool ok2 = LireCase(l2, c2); // toujours lire les deux cases, meme si la premiere est fausse
		if (ok1 && ok2 && grilles[j].Ajoute(Batteau(l1, c1, l2, c2), taille))
			return;
		std::cout << "Placement invalide, recommencez.\n";
	}
}

void Partie::Start()
{
	for (int j = 0; j < 2; j++) {
		std::cout << "\n=== Joueur " << j + 1 << " : placez vos bateaux ===\n";
		for (int taille : TAILLES)
			PlaceBateau(j, taille);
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

	std::cout << "Joueur " << j + 1 << ", appuyez sur ENTREE pour passer a votre tour.\n";
	std::cin.ignore();
	std::cin.get(); // attend que le joueur appuie sur une touche pour passer à son tour

	// Un message par valeur de Grille::Resultat, dans le meme ordre que l'enum.
	static const char* const MESSAGES[] = {
		"Case invalide ou deja visee.\n", "A l'eau.\n", "Touche !\n", "Touche, coule !\n"
	};
	Affiche(j);
	Grille::Resultat r;
	do { // une case invalide ou deja visee : le joueur rejoue
		std::cout << "Joueur " << j + 1 << ", case a viser : ";
		int l, c;
		r = LireCase(l, c) ? grilles[1 - j].Play(l, c) : Grille::INVALIDE;

		if (r != Grille::INVALIDE) {	// cela ne saute pas des lignes si la case est invalide, pour que le joueur voie les possibilités
			std::cout << std::string(40, '\n');
		}
		std::cout << MESSAGES[r];
	} while (r == Grille::INVALIDE);
	if (grilles[1 - j].Finish())
		std::cout << "\n*** Le joueur " << j + 1 << " a gagne ! ***\n";
}

bool Partie::End() const
{
	return grilles[0].Finish() || grilles[1].Finish();
}
