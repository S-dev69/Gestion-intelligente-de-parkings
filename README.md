# PROJET POTE 4

## Nom du Projet
Gestion Intelligente de Parkings

## Description
Ce projet a été réalisé dans le cadre de l'UE POTE 4.

## Auteurs
- BOURZIK-OUFLI Mohamed (p2304025)
- GANA NAHEL (p2306697)
- TAGHIAOUI Soufiane (p2308245)

## Présentation du Projet
Le projet "Gestion Intelligente de Parkings" a pour but de modéliser l'interaction entre les voitures automatiques et les choses qui les entourent, et particulièrement les parkings. 

Ce projet propose donc une méthode distribuée pour l'affectation des places de stationnement à des véhicules intelligents.
Le système permet une interaction efficace entre les véhicules et les parkings permettant de négocier dynamiquement les tarifs de stationnement en fonction de divers paramètres tels que la durée du stationnement, le profil de l’usager ou encore, le taux d’occupation du parking.

## Organisation du Dossier
- **dossier src** : Contient tous les fichiers `.h` et `.cpp` nécessaires aux différentes classes et structure créées :
  - *Position* : Modélise une position dans un espace bidimensionnel.
  - *Route* : Modélise une route
  - *Place* : Modélise une place.
  - *Parking* : Modélise un parking contenant des places.
  - *Voiture* : Modélise une voiture et ses différentes fonctionnalités.
  - *Affichage* : Gère et affiche la modélisation dans une interface graphique via SFML.
  - *MainResultats* : Affiche les statistiques de négociations entre les voitures et les parkings.
  - *Main* : Exécute la modélisation.
  - *MainTEST* : Exécute les tests de régression pour vérifier le bon fonctionnement.

- **dossier bin** : Contient les fichiers exécutables.
- **dossier doc** : Contient la documentation du projet.
- **dossier obj** : Contient les fichiers objets du projet.
- **dossier data** : Contient les données du projet.
- **fichier README** : Explique le fonctionnement global du projet.
- **fichier Makefile** : Regroupe les commandes de compilation pour exécuter le projet.

## Installation
Pour observer la modélisation, commencez par récupérer le dossier avec la commande suivante :
```sh
git clone https://forge.univ-lyon1.fr/SNM-CODE/PROJET-LIFAPCD.git  # Linux ou Windows
```

### Sur Linux
1. Installez la librairie SFML pour observer l'interface graphique : 
```sh
sudo apt-get install libsfml-dev
```

2. Dans le dossier du projet, exécutez :
```sh
1) make
2)
  a) ./bin/MainRésultats  # Pour analyser les statistiques
  b) ./bin/Main  # Pour observer la modélisation
```

### Sur Windows
1. Installez WSL en suivant les instructions ici : [https://learn.microsoft.com/en-us/windows/wsl/install](https://learn.microsoft.com/en-us/windows/wsl/install)
2. Installez la librairie SFML : 
```sh
sudo apt-get install libsfml-dev
```

3. Dans le dossier du projet, exécutez :
```sh
1) make
2)
  a) ./bin/MainRésultats  # Pour analyser les statistiques
  b) ./bin/Main  # Pour observer la modélisation
```