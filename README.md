# BattleShips

Bataille navale en console, en C++, pour deux joueurs sur le même ordinateur.
Projet du cours MEDEVRV (Git, UML, méthodes agiles, métriques et documentation du code).

## Le jeu

- Chaque joueur a une grille de 10 × 10 cases (lignes `A` à `J`, colonnes `1` à `10`).
- Chaque flotte compte 5 bateaux, de tailles 5, 4, 3, 3 et 2.
- **Placement** : pour chaque bateau, on tape la case de début et la case de fin, par exemple `A1 A5`.
  Le bateau doit être droit (horizontal ou vertical), avoir la bonne taille, et ne pas chevaucher un autre bateau.
- **Tour de jeu** : le joueur tape la case visée, par exemple `B7`. Le jeu répond « A l'eau », « Touche ! »
  ou « Touche, coule ! ». Une case invalide ou déjà visée fait rejouer le joueur.
- Le premier qui coule toute la flotte adverse gagne.

Symboles des grilles : `.` eau, `B` bateau, `o` tir à l'eau, `X` bateau touché.
La grille adverse ne montre que les tirs, jamais les bateaux.

## Compiler et lancer

Ouvrir `ConsoleApplication1.sln` avec Visual Studio 2022 ou 2026, puis **Ctrl+F5**.
Le projet utilise automatiquement les outils de compilation de la version de Visual Studio installée.

## Organisation du dépôt

| Emplacement | Contenu |
|---|---|
| `*.h`, `*.cpp` | Code source : `Partie` (déroulement), `Grille` (plateau d'un joueur), `Batteau` (un bateau), `Main.cpp` |
| `ConsoleApplication1.*` | Solution et projet Visual Studio |
| `documentation/uml/` | Diagrammes UML (`.drawio`) et leurs images |
| `documentation/doxygen/` | Configuration Doxygen et documentation HTML générée |
| `documentation/metriques/` | Commandes, projet et résultats SourceMonitor, captures d'écran |

## Diagrammes UML

Faits avec [draw.io](https://www.drawio.com) : ouvrir les fichiers `.drawio` de `documentation/uml/` pour les modifier.

### Diagramme de classes

![Diagramme de classes](documentation/uml/diagramme-de-classe.png)

### Diagramme de cas d'utilisation

![Diagramme de cas d'utilisation](documentation/uml/diagramme-cas-utilisation.png)

Pour régénérer les images après une modification (draw.io desktop installé) :

```powershell
cd documentation\uml
& "$env:LOCALAPPDATA\Programs\draw.io\draw.io.exe" -x -f png -s 2 -b 20 -o diagramme-de-classe.png "Diagramme de classe.drawio"
& "$env:LOCALAPPDATA\Programs\draw.io\draw.io.exe" -x -f png -s 2 -b 20 -o diagramme-cas-utilisation.png "diagramme cas d'utilisation.drawio"
```

## Documentation du code (Doxygen)

Chaque classe, méthode et attribut est documenté par un bloc Doxygen (`/** ... */` ou `///<`)
placé juste avant sa déclaration.

**Consulter** : ouvrir `documentation/doxygen/html/index.html` dans un navigateur.

**Régénérer** après une modification du code (avec [Doxygen](https://www.doxygen.nl) installé),
depuis la racine du dépôt :

```powershell
doxygen documentation\doxygen\Doxyfile
```

## Métriques du code (SourceMonitor)

Les métriques sont mesurées avec [SourceMonitor](https://www.derpaul.net/SourceMonitor/), l'outil présenté en cours.
Le projet SourceMonitor `documentation/metriques/BattleShips.smp` contient deux points de contrôle :

- **Avant** : le code avant l'application du cours (commit `0b10e6a`) ;
- **Apres** : le code actuel, après documentation et refactorisation.

### Résultats

![Points de contrôle dans SourceMonitor](documentation/metriques/sourcemonitor-checkpoints.png)

| Métrique | Avant | Après | Recommandation du cours |
|---|---:|---:|---|
| Lignes | 267 | 476 | — |
| Instructions | 169 | 178 | — |
| % branches | 23,1 % | 16,3 % | < 30 % |
| % commentaires | **0,7 %** | 39,3 % | entre 10 % et 50 % |
| Méthodes par classe | 5,33 | 6,67 | < 20 |
| Instructions par méthode (moyenne) | 5,8 | 4,6 | < 25 |
| Complexité maximale | 9 | 5 | < 10 |
| Profondeur maximale | **5** | 3 | < 3 (voir remarque) |
| Profondeur moyenne | 1,42 | 1,06 | < 1,8 |
| Complexité moyenne | 3,50 | 2,50 | — |

Graphique de Kiviat du point de contrôle « Apres » : chaque point rouge dans l'anneau vert est dans la plage
recommandée par SourceMonitor. Seul le % de commentaires (39,3 %) dépasse sa plage par défaut (15-25 %),
mais il reste dans la plage du cours (10-50 %).

![Graphique de Kiviat, point de contrôle Apres](documentation/metriques/sourcemonitor-kiviat-apres.png)

Ce qui a changé entre les deux points de contrôle :

- **Commentaires** : ajout de la documentation Doxygen sur tout le code (0,7 % → 39,3 %).
- **Profondeur** : les fonctions les plus imbriquées ont été découpées —
  `Partie::Start` (placement extrait dans `PlaceBateau`), `Grille::Affiche` (ligne extraite dans `AfficheLigne`),
  `Grille::Ajoute` (parcourt seulement les cases du bateau avec `Batteau::Case`).
- **Complexité** : `Grille::Play` utilise `CaseJouable` ; `Partie::Tour` choisit son message dans un tableau
  au lieu d'un `switch` dans une boucle (complexité 9 → 4).

*Remarque sur la profondeur* : SourceMonitor compte le corps d'une fonction comme le niveau 1.
Une boucle qui contient un `if` atteint donc déjà le niveau 3 (c'est le cas de `Grille::Ajoute`, `Grille::Finish`,
`Grille::TestHit`, `Grille::AfficheLigne`, `Partie::Start` et `Partie::PlaceBateau`). Aucune fonction ne dépasse ce niveau.

Les résultats détaillés sont dans `documentation/metriques/` :

- `resume.xml` : résumé du projet pour chaque point de contrôle ;
- `resultats.xml` : métriques par fichier et par méthode, pour chaque point de contrôle ;
- `resultats.csv` : métriques par fichier du point de contrôle « Apres ».

### Relancer les mesures

1. Installer SourceMonitor depuis <https://www.derpaul.net/SourceMonitor/>.
2. Depuis la racine du dépôt, lancer :

   ```powershell
   & "C:\Program Files (x86)\SourceMonitor\SourceMonitor.exe" /C documentation\metriques\sourcemonitor.xml
   ```

   Cette commande remplace le point de contrôle « Apres » par une mesure du code actuel
   et régénère `resume.xml`, `resultats.xml` et `resultats.csv`.
3. Pour voir les tableaux et graphiques, ouvrir `documentation/metriques/BattleShips.smp` dans SourceMonitor.
   Double-cliquer sur un point de contrôle affiche le détail par fichier ;
   le menu *View* donne les métriques par méthode et le graphique de Kiviat.
