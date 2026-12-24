#include <stdio.h>

int kelimeKarsilastir(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return a[i] - b[i];
        }
        i++;
    }
    return a[i] - b[i];
}

void kelimeKopyala(char hedef[], const char kaynak[]) {
    int i = 0;
    while (kaynak[i] != '\0') {
        hedef[i] = kaynak[i];
        i++;
    }
    hedef[i] = '\0';
}

int main() {
    char metin[155];
    char kelimeler[80][155];
    char benzersiz[80][155];
    int frekans[80];

    printf("Metin giriniz: ");
    fgets(metin, sizeof(metin), stdin);

    int toplamKelime = 0;
    int harfIdx = 0;

    for (int i = 0; metin[i] != '\0'; i++) {
        char c = metin[i];
        if (c == '\n') {
            break;
        }
        if (c >= 'A' && c <= 'Z') {
            c = c + ('a' - 'A');
        }

        if (c != ' ') {
            kelimeler[toplamKelime][harfIdx] = c;
            harfIdx++;
        } else if (harfIdx > 0) {
            kelimeler[toplamKelime][harfIdx] = '\0';
            toplamKelime++;
            harfIdx = 0;
        }
    }
    if (harfIdx > 0) {
        kelimeler[toplamKelime][harfIdx] = '\0';
        toplamKelime++;
    }

    int farkliSayisi = 0;
    for (int i = 0; i < toplamKelime; i++) {
        int indeks = -1;
        for (int j = 0; j < farkliSayisi; j++) {
            if (kelimeKarsilastir(kelimeler[i], benzersiz[j]) == 0) {
                indeks = j;
                break;
            }
        }

        if (indeks != -1) {
            frekans[indeks]++;
        } else {
            kelimeKopyala(benzersiz[farkliSayisi], kelimeler[i]);
            frekans[farkliSayisi] = 1;
            farkliSayisi++;
        }
    }

    for (int i = 0; i < farkliSayisi - 1; i++) {
        for (int j = 0; j < farkliSayisi - i - 1; j++) {
            if (kelimeKarsilastir(benzersiz[j], benzersiz[j + 1]) > 0) {
                char geciciKelime[155];
                kelimeKopyala(geciciKelime, benzersiz[j]);
                kelimeKopyala(benzersiz[j], benzersiz[j + 1]);
                kelimeKopyala(benzersiz[j + 1], geciciKelime);

                int geciciFrekans = frekans[j];
                frekans[j] = frekans[j + 1];
                frekans[j + 1] = geciciFrekans;
            }
        }
    }

    int maxFrekans = 0;
    int maxIdx = 0;
    if (farkliSayisi > 0) {
        maxFrekans = frekans[0];
        for (int i = 1; i < farkliSayisi; i++) {
            if (frekans[i] > maxFrekans) {
                maxFrekans = frekans[i];
                maxIdx = i;
            }
        }
    }

    printf("Toplam Kelime Sayisi    : %d\n", toplamKelime);
    printf("Farkli Kelime Sayisi    : %d\n", farkliSayisi);
    printf("Alfabetik Kelime Listesi:\n");
    for (int i = 0; i < farkliSayisi; i++) {
        printf("%-6s : %d\n", benzersiz[i], frekans[i]);
    }
    if (farkliSayisi > 0) {
        printf("En Sik Kullanilan Kelime: %s\n", benzersiz[maxIdx]);
        printf("Tekrar Sayisi           : %d\n", maxFrekans);
    }

    return 0;
}
