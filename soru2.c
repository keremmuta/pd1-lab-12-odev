#include <stdio.h>

int main() {
    char str[105];
    char sikistirilmis[305];

    printf("String giriniz: ");
    fgets(str, sizeof(str), stdin);

    int uzunluk = 0;
    while (str[uzunluk] != '\0') {
        if (str[uzunluk] == '\n') {
            str[uzunluk] = '\0';
            break;
        }
        uzunluk++;
    }

    char benzersiz[105];
    int frekans[105];
    int farkliSayisi = 0;

    for (int i = 0; i < uzunluk; i++) {
        int indeks = -1;
        for (int j = 0; j < farkliSayisi; j++) {
            if (benzersiz[j] == str[i]) {
                indeks = j;
                break;
            }
        }

        if (indeks != -1) {
            frekans[indeks]++;
        } else {
            benzersiz[farkliSayisi] = str[i];
            frekans[farkliSayisi] = 1;
            farkliSayisi++;
        }
    }

    char enCokKarakter = '\0';
    int enCokTekrar = 0;
    if (farkliSayisi > 0) {
        enCokKarakter = benzersiz[0];
        enCokTekrar = frekans[0];
        for (int i = 1; i < farkliSayisi; i++) {
            if (frekans[i] > enCokTekrar) {
                enCokTekrar = frekans[i];
                enCokKarakter = benzersiz[i];
            }
        }
    }

    int sIdx = 0;
    int i = 0;
    while (i < uzunluk) {
        char mevcut = str[i];
        int sayac = 1;

        while (i + sayac < uzunluk && str[i + sayac] == mevcut) {
            sayac++;
        }

        sikistirilmis[sIdx] = mevcut;
        sIdx++;

        char basamaklar[12];
        int bSayisi = 0;
        int gecici = sayac;
        while (gecici > 0) {
            basamaklar[bSayisi] = (gecici % 10) + '0';
            bSayisi++;
            gecici /= 10;
        }
        for (int b = bSayisi - 1; b >= 0; b--) {
            sikistirilmis[sIdx] = basamaklar[b];
            sIdx++;
        }

        i += sayac;
    }
    sikistirilmis[sIdx] = '\0';

    printf("Karakter Frekanslari:\n");
    for (int k = 0; k < farkliSayisi; k++) {
        printf("%c: %d\n", benzersiz[k], frekans[k]);
    }
    printf("En Fazla Tekrar Eden: %c\n", enCokKarakter);
    printf("Tekrar Sayisi       : %d\n", enCokTekrar);
    printf("Sikistirilmis Metin : %s\n", sikistirilmis);
    printf("Orijinal Uzunluk    : %d\n", uzunluk);
    printf("Yeni Uzunluk        : %d\n", sIdx);

    return 0;
}
