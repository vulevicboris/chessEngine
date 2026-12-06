#pragma once

bool postojiFigura(char tabla[8][8], int pred, int pkolona);
bool istaBoja(char tabla[8][8], int pred, int pkolona, int kred, int kkolona);
bool ispravanIgrac(char tabla[8][8], int pred, int pkolona, bool potez);
bool ispravanPotezP(char tabla[8][8], int pred, int pkolona, int kred, int kkolona);
bool ispravanPotezN(char tabla[8][8], int pred, int pkolona, int kred, int kkolona);
bool ispravanPotezR(char tabla[8][8], int pred, int pkolona, int kred, int kkolona);
bool ispravanPotezB(char tabla[8][8], int pred, int pkolona, int kred, int kkolona);
bool ispravanPotezQ(char tabla[8][8], int pred, int pkolona, int kred, int kkolona);
bool ispravanPotezK(char tabla[8][8], int pred, int pkolona, int kred, int kkolona);
bool jeSah(char tabla[8][8], bool potez);
bool ispravanPotez(char tabla[8][8], int pred, int pkolona, int kred, int kkolona, bool potez);
bool imaLegalnihPoteza(char tabla[8][8], bool potez, int epRed, int epKolona, bool bkp, bool ckp, bool bt1p, bool bt2p, bool ct1p, bool ct2p);
bool jeSahMat(char tabla[8][8], bool potez, int epRed, int epKolona, bool bkp, bool ckp, bool bt1p, bool bt2p, bool ct1p, bool ct2p);
bool jePat(char tabla[8][8], bool potez, int epRed, int epKolona, bool bkp, bool ckp, bool bt1p, bool bt2p, bool ct1p, bool ct2p);
bool rokada(char tabla[8][8], int pred, int pkolona, int kred, int kkolona, bool bkp, bool ckp, bool bt1p, bool bt2p, bool ct1p, bool ct2p);