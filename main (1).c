#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fichier.h"

int main(int argc, char *argv[]) {
    Image *img = NULL;
    char commande[20];

    printf("=== Application de Traitement d'image PPM réalisé par Notre groupe===\n");

         while (1) {
        printf("ppmviewer> ");
        scanf("%s", commande);


        if (strcmp(commande, "quit") == 0) {
            printf("Au revoir 👋\n");
            break;
        }
        else if (strcmp(commande, "size") == 0) {
            char nomFichier[100];
            scanf("%s", nomFichier);
            Image *img = loadImage(nomFichier);
            if (img) {
                sizeImage(img);
                freeImage(img);
            }
        }
      
      else if(strcmp(commande, "gris") == 0) {
        char nomFichier[100];
        scanf("%s", nomFichier);

    Image *img = loadImage(nomFichier);
    if (!img) return 1;

    printf("Image chargée : %d x %d pixels\n", img->largeur, img->hauteur);

    convertirEnGris(img);
    char nomSortie[200];
    strcpy(nomSortie, nomFichier);
    strcat(nomSortie, "_gris.ppm");

    saveImage(nomSortie, img);
    printf("Image en niveaux de gris enregistrée sous : %s\n", nomSortie);

    free(img->pixels);
    free(img);
      }  

      else if(strcmp(commande, "neg") == 0) {
        char nomIn[100], nomOut [100];
        scanf("%s %s", nomIn, nomOut);
        Image *img = loadImage(nomIn);
        if(img) {
            negatifImage(img);
            saveImage(nomOut, img);
            printf("Operation effectuée; %s crée\n", nomOut);
            freeImage(img);
        }
      }
       
     else if (strcmp(commande, "dom") == 0)
     {
        char couleur;
        int val;

        scanf("%s %d ", &couleur, &val);
        Image *img = loadImage("jumanji");
        if (!img) continue;
        
        foncerEclaircir(img, couleur, val);

        char out[120];
        sprintf(out, "%s_dom.ppm", "jumanji");
        saveImage(out, img);
        printf("Operation effectuée; %s crée\n", out);
        freeImage(img);
        
     }
      else if(strcmp(commande, "fil") == 0) {
        char nomIn[100], nomOut[100];
        scanf("%s %s", nomIn, nomOut);

        Image *img = loadImage(nomIn);
        if(!img) continue;

        filtreMedian(img);
        saveImage(nomOut, img);
        printf("Operation effectuée ; %s crée\n", nomOut);

        freeImage(img);
      }

      else if (strcmp(commande, "cut") == 0){
        int x, y;
        int hauteur, largeur;
        char nomSortie[20];

    printf("Coordonnées x y: ");
    scanf("%d %d", &x, &y);
    printf("Largeur hauteur: ");
    scanf("%d %d", &largeur, &hauteur);
    printf("Nom du fichier de sortie: ");
    scanf("%s", nomSortie);
    Image *partie = DecouperImage(img, x, y, largeur, hauteur);
    saveImage(nomSortie, partie);
    freeImage(img);
    printf("Découpage terminé\n");
    return 0;
      }

      else {
        printf("Commande inconnue : %s\n", commande);
        printf("Commandes disponibles : size, gris, neg, dom, cut, fil, quit\n");
      }

    } 
}
      