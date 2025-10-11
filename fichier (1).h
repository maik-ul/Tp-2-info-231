#ifndef FICHIER_H
#define FICHIER_H

#define MAX_COMMANDE 100

typedef struct Pixel 
{
    int r, g ,b;
} Pixel;

typedef struct Image
{
    char version[10];
    char ligne[100];
    int largeur,hauteur;
    int max_color;
    int **r;
    int **g;
    int **b;
    Pixel *pixels;
} Image;
int clamp(int val, int min, int max);
int compareInt(const void *a, const void *b);
Image *loadImage( const char *nomFichier);
void saveImage(const char *jumanji, Image *img);
void freeImage(Image *img);
void foncerEclaircir(Image *img, char couleur, int val);
void sizeImage(const Image *img);
void filtreMedian(Image *img);
void convertirEnGris(Image *img) ;
Image *DecouperImage(Image *src, int x,int y, int largeur, int hauteur);
void negatifImage(Image *img);


#endif