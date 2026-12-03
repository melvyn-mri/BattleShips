#include "Partie.h"

int main()
{
	Partie partie;
	partie.Start();
	for (int j = 0; !partie.End(); j = 1 - j)
		partie.Tour(j);
}
