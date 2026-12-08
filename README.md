# Programmation graphique : Introduction à l'API OpenGL

**Auteurs :** Dominique Sobczyk et Farès Belhadj  
**Année de rédaction :** 2009–2010  

## À propos de ce support
Ce dépôt contient l'intégralité des sources LaTeX, des schémas et des exemples de code C (avec GLUT et SDL) d'un support de cours de 163 pages rédigé initialement pour l'Institut d'Enseignement à Distance (IED) de l'Université Paris 8.

**Note contextuelle :** Ce document constitue une archive pédagogique. Il aborde les fondements mathématiques et algorithmiques de la synthèse d'images 3D à travers le **pipeline fixe d'OpenGL (versions 1.x / 2.x)** : rappels d'algèbre linéaire, projections, modèles d'éclairage, texturage, *Vertex Buffer Objects* (VBO) et *stencil buffer*. Bien que l'API ait depuis évolué vers des approches entièrement programmables (shaders), cet ouvrage reste une introduction progressive aux concepts fondamentaux du rendu graphique.

## Architecture du dépôt
* `support.tex` : Fichier maître LaTeX
* `parts/` : Chapitres, annexes et exemples de code inclus dans le document
* `images/` : Figures et schémas (`schemas/`, `terrains/`, `urbains/`, `applications/`)
* `styles/` : Feuilles de style personnalisées
* `newcommand.tex` & `support.bib` : Macros personnalisées et bibliographie
* `Makefile` : Automatisation de la compilation
* Le document compilé au format PDF est également accessible en archive ouverte sur [HAL](https://hal.science) *(TODO je dois compléter après dépôt)*.

## Compilation
Une distribution TeX (ex. `texlive-full` ou `texlive-lang-french`) et `make` sont nécessaires pour compiler le document :

```bash
make
```

*(Note : la `Makefile` crée temporairement un lien symbolique dans `~/texmf/tex/thesestyles` vers le dossier `styles/` ; la commande `make clean` nettoie les fichiers auxiliaires ainsi que ce lien).*

## Licence
Copyright © 2009, 2010 Dominique Sobczyk & Farès Belhadj.

Ce document et ses sources sont distribués sous les termes de la **GNU Free Documentation License (GFDL), Version 1.3** ou ultérieure, publiée par la Free Software Foundation (sans sections invariantes, ni textes de première ou quatrième de couverture). Le texte intégral de la licence est inclus dans le dépôt (`parts/fdl-1.3.tex`) et à la fin du document.
