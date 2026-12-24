#include <stdio.h>

int main() {
    char giris[205];
    char temiz[205];
    char ters[205];
    char cozulen[205];

    printf("Sifreli metin giriniz: ");
    fgets(giris, sizeof(giris), stdin);

    // 1. Adim: Rakamlari ve ozel karakterleri sil, sadece harfleri al
    int temizLen = 0;
    for (int i = 0; giris[i] != '\0'; i++) {
        char c = giris[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            temiz[temizLen] = c;
            temizLen++;
        }
    }
    temiz[temizLen] = '\0';

    // 2. Adim: Kalan harfleri sondan basa dogru ters cevir
    for (int i = 0; i < temizLen; i++) {
        ters[i] = temiz[temizLen - 1 - i];
    }
    ters[temizLen] = '\0';

    // 3. Adim: Her harfi alfabede bir onceki harfe donustur
    for (int i = 0; i < temizLen; i++) {
        char c = ters[i];
        if (c == 'a') {
            cozulen[i] = 'z';
        } else if (c == 'A') {
            cozulen[i] = 'Z';
        } else {
            cozulen[i] = c - 1;
        }
    }
    cozulen[temizLen] = '\0';

    printf("Temiz Metin   : %s\n", temiz);
    printf("Ters Metin    : %s\n", ters);
    printf("Cozulen Mesaj : %s\n", cozulen);

    return 0;
}
