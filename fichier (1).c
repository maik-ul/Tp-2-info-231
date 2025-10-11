#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "fichier.h"

Image *loadImage( const char *nomFichier) {
    FILE *f = fopen("jumanji","r");
      if (!f)
    {
        printf("Erreur d'ouverture du fichier\n");
        return NULL;
    }

    char format[3];
    fscanf(f, "%2s", format);

     if(strcmp(format, "P3") != 0) {
      printf("Format non compatible(%s)\n", format);
      fclose(f);
      return NULL;
     }

     int c = fgetc(f);
     while (c == '#')
     {
        while (fgetc(f) != '\n'){
            c = fgetc(f);
        }
     }       
        ungetc(c, f);

        Image *img = malloc(sizeof(Image));
        fscanf(f, "%d %d", &img->largeur, &img->hauteur);
        fscanf(f, "%d", &img->max_color);

        img->r = malloc(img->hauteur * sizeof(int *));
        img->g = malloc(img->hauteur * sizeof(int *));
        img->b = malloc(img->hauteur * sizeof(int *));
       for (int i = 0; i < img->hauteur; i++)
       {
         img->r[i] = malloc(img->largeur * sizeof(int));
         img->g[i] = malloc(img->largeur * sizeof(int));
         img->b[i]= malloc(img->largeur * sizeof(int));
       }

       for (int i = 0; i < img->hauteur; i++)
       {
        for (int j = 0; j < img->largeur; j++)
        {
            fscanf(f, "%d %d %d", &img->r[i][j], &img->g[i][j], &img->b[i][j]);
        }
        
       }

       fclose(f);
       return img;
}   
        
void saveImage(const char *jumanji, Image *img){
    FILE *f;
    f = fopen("jumanji", "w");
    if(!f) {
        printf("Impossible de creer le fichier %s\n", jumanji);
        return;
    }

    fprintf(f, "P3\n");
    fprintf(f, "%d %d\n", img ->hauteur, img->largeur);
    fprintf(f, "%d\n", img->max_color);

      for (int i = 0; i < img->hauteur; i++)
       {
        for (int j = 0; j < img->hauteur; j++)
        {
            fprintf(f, "%d %d %d", img->r[i][j], img->g[i][j], img->b[i][j]);
        }
        fprintf(f, "\n");
        
       }
       fclose(f);
}

  void freeImage(Image *img) {
    if (!img) return;
    for (int i = 0; i < img->hauteur; i++)
    {
        free(img->r[i]);
        free(img->g[i]);
        free(img->b[i]);
    }
    free(img->r);
    free(img->b);
    free(img->g);
    free(img);

  }
     
  void sizeImage(const Image *img) {

    FILE *f = fopen("jumanji", "r");
    if(f == NULL) {
        printf("Aucune image.\n");
        return;
    }
    printf("Taille : %d %d\n", img->largeur, img->hauteur);
}

  int clamp(int val, int min, int max){
    if(val < min) return min;
    if(val > max) return max;
    return val;
  }

void foncerEclaircir(Image *img, char couleur, int val){
   for (int i = 0; i < img->hauteur; i++)
   {
    for (int j = 0; j < img->largeur; j++)
    {
       int r = img->r[i][j];
       int g = img->g[i][j];
       int b = img->b[i][j];

       char dom;
       if (r >= g && r >= b)dom = 'r';
       else if (g >= r && g >= b)dom = 'g';
       else dom = 'b';

       if (dom == couleur) {
        img ->r[i][j] = clamp(r + val, 0, img->max_color);
        img ->g[i][j] = clamp(g + val, 0, img->max_color);
        img ->b[i][j] = clamp(b + val, 0, img->max_color);
       
     }       
    } 
   }
   
}

   int compareInt(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
   }
 
 void filtreMedian(Image *img){
  int h = img->hauteur;
  int l = img->largeur;
   
  int **r2 = malloc(h * sizeof(int *));
  int **g2 = malloc(h * sizeof(int *));
  int **b2 = malloc(h * sizeof(int *));
    for (int i = 0; i < h; i++)
    {
      r2[i] = malloc(l* sizeof(int));
      g2[i] = malloc(l* sizeof(int));
      b2[i] = malloc(l* sizeof(int));
    }
     int voisin[9];
      for (int i = 1; i < h; i++)
      {
        for (int j = 1; j < l; j++)
        {
          int k = 0;
          for (int di = -1; di <= 1; di++)
          {
            for (int dj = -1; dj <= 1; dj++)
            {
              voisin[k++] = img->r[i + di][j = dj];
            }
            
          }
          qsort(voisin, 9, sizeof(int),compareInt);
          r2[i][j] = voisin[4];

          k = 0;
          for (int di = -1; di <= 1; di++)
          {
            for (int dj = -1; dj <= 1; dj++)
            {
              voisin[k++] = img->g[i + di][j = dj];
            }
            
          }
          qsort(voisin, 9, sizeof(int),compareInt);
          g2[i][j] = voisin[4];

          k = 0;
          for (int di = -1; di <= 1; di++)
          {
            for (int dj = -1; dj <= 1; dj++)
            {
              voisin[k++] = img->b[i + di][j = dj];
            }
            
          }
          qsort(voisin, 9, sizeof(int),compareInt);
          b2[i][j] = voisin[4];
          
        }
        
      }

      for (int i = 1; i < h - 1; i++)
      {
        for (int j = 1; i < l - 1; j++)
        {
          img->r[i][j] = r2[i][j];
           img->g[i][j] = g2[i][j];
            img->b[i][j] = b2[i][j];
        }
        
      }

      for (int i = 0; i < h; i++)
      {
        free(r2[i]); free(g2[i]); free(b2[i]);
      }
      free(r2); free(g2); free(b2);
      
      

 }

   void convertirEnGris(Image *img) {
    for (int i = 0; i < img->largeur * img->hauteur; i++) {
        Pixel *p = &img->pixels[i * 4];
        int r = p->r;
        int g = p->g;
        int b = p->b;
        int gris = (r + g + b) / 3;
        p->r = gris;
        p->g = gris;
        p->b = gris;
    }
}

Image *DecouperImage(Image *src, int x,int y, int largeur, int hauteur){
        Image *decoupe = malloc(sizeof(Image));
    if (x + largeur > src->largeur) largeur = src->largeur - x;
    if (y + hauteur > src->hauteur) hauteur = src->hauteur - y;
    
    decoupe->largeur = largeur;
    decoupe->hauteur = hauteur;
    decoupe->max_color = src->max_color;
    decoupe->pixels = malloc(3 * largeur * hauteur);
    for (int i = 0; i < hauteur; i++) {
        for (int j = 0; j < largeur; j++) {
            int srcIndex = ((y + i) * src->largeur + (x + j)) * 3;
            int dstIndex = (i * largeur + j) * 3;
            decoupe->pixels[dstIndex] = src->pixels[srcIndex];
            decoupe->pixels[dstIndex + 1] = src->pixels[srcIndex + 1];
            decoupe->pixels[dstIndex + 2] = src->pixels[srcIndex + 2];
        }
    }
    return decoupe;
  }
 
  void negatifImage(Image *img) {
    for (int i = 0; i < img->hauteur; i++)
   {
    for (int j = 0; j < img->largeur; j++)
    {
       img->r[i][j] = img->max_color - img->r[i][j];
        img->g[i][j] = img->max_color - img->g[i][j];
         img->b[i][j] = img->max_color - img->b[i][j];
  }
} 
  }