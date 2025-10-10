
INF231 - TP Série 1
Traitement d’images PPM (Portable PixMap)
Université de Yaoundé I
Département d’Informatique – Licence 2
Année académique : 2025 – 2026


 ##Présentation du projet

Ce projet a pour but de réaliser en langage C une application capable de lire, manipuler et enregistrer des images au format PPM (version P3).
Une image PPM est constituée d’une entête (format, largeur, hauteur, valeur maximale des couleurs) suivie de la liste des pixels.
Chaque pixel est défini par trois valeurs : Rouge (R), Vert (G) et Bleu (B), comprises entre 0 et 255.

Le programme permet d’effectuer plusieurs opérations de traitement d’image à partir d’une interface en ligne de commande.


##Fonctionnalités implémentées

L’application propose les commandes suivantes :

Commande					Description

size fichier.ppm					Affiche la taille (largeur × hauteur) de l’image
gris fichier.ppm					Convertit l’image en niveaux de gris
neg fichier.ppm fichier_resultat.ppm			Crée le négatif de l’image
cut fichier.ppm l1 l2 c1 c2 fichier_resultat.ppm		Découpe une partie de l’image et l’enregistre dans un nouveau fichier
fil fichier.ppm                                     remplace chacune des couleurs d’un pixel par la valeur médiande de l’ensemble des couleurs dela même nature des pixels de son voisinnage (8 voisins).
dom fichier.ppm                                     foncer ou eclaircir une image selon la dominante de son fichier
quit						Quitte l’application


##Structure du projet

ppmviewer/
├── main.c          → point d’entrée du programme (menu principal)
├── fichier.c           → fonctions de lecture, écriture et traitement d’image
├── fichier.h           → définitions, structures et prototypes de fonctions
└── README.md       → documentation du projet



##Exemple d’utilisation

c:\> ppmviewer.exe
Application de traitement d’images PPM réalisée par le groupe XXX
ppmviewer> size image1.ppm
100 x 205
ppmviewer> cut image1.ppm 10 100 20 150 image2.ppm
opération effectuée
ppmviewer> gris image2.ppm
opération effectuée ; image2_gris.ppm créé
ppmviewer> neg image2.ppm image3.ppm
opération effectuée
ppmviewer> fil image2.ppm image3.ppm
opération effectuée
ppmviewer> dom image2.ppm image3.ppm
opération effectuée
ppmviewer> quit


## Répartition des tâches dans le groupe

Nom complet				Tâche réalisée

NGUIAMBA MIFOUNDI Jacques Prince		Développement de la fonction de découpage de l’image (cut)
TCHEUSSA TADDAH joyce			Lecture et écriture du fichier PPM
AKAMBA VOUNDI THERESE			Fonction de conversion en niveaux de gris
NOUBISSI NOUCHOM MARC AUREL		Fonction de création du négatif
TCHEUSSA TADDAH joyce			Interface principale (menu et gestion des commandes)
ABOUI MAÎK ULRICH                      Fonction du filtre medaian
TCHEUSSA TADAAH joyce                  Fonction pour Foncer ou eclaircir l'image



##Compilation et exécution

#Compilation

Depuis un terminal 

gcc -Wall *.c -o out

▶Exécution

./out

# Remarques

Le format utilisé est uniquement P3 (texte).

Les fichiers doivent respecter la structure standard des images PPM.

Les valeurs de l1, l2, c1, c2 pour la découpe doivent être valides (dans la taille de l’image).

Le programme affiche une erreur si le fichier n’existe pas.



