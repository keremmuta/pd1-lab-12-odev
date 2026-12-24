#include <stdio.h>

// String uzunlugunu bulan yardimci fonksiyon
int uzunlukBul(const char s[]) {
    int i = 0;
    while (s[i] != '\0' && s[i] != '\n') {
        i++;
    }
    return i;
}

int main() {
    char s1[105], s2[105];

    printf("Birinci String: ");
    fgets(s1, sizeof(s1), stdin);
    int len1 = uzunlukBul(s1);
    s1[len1] = '\0';

    printf("Ikinci String : ");
    fgets(s2, sizeof(s2), stdin);
    int len2 = uzunlukBul(s2);
    s2[len2] = '\0';

    // 1. Ayni indekslerdeki esit karakterleri say
    int minLen = (len1 < len2) ? len1 : len2;
    int maxLen = (len1 > len2) ? len1 : len2;
    int eslesen = 0;

    for (int i = 0; i < minLen; i++) {
        if (s1[i] == s2[i]) {
            eslesen++;
        }
    }

    // Iki string tamamen ayni mi kontrolu
    int ayniMi = 0;
    if (len1 == len2 && eslesen == len1) {
        ayniMi = 1;
    }

    // 2. Ikinci string birinci string icinde geciyor mu (alt string arama)
    int baslangicIndeksi = -1;
    if (len2 <= len1) {
        for (int i = 0; i <= len1 - len2; i++) {
            int eslesti = 1;
            for (int j = 0; j < len2; j++) {
                if (s1[i + j] != s2[j]) {
                    eslesti = 0;
                    break;
                }
            }
            // Ilk eslesmeyi buldugumuz anda donguden cikiyoruz
            if (eslesti == 1) {
                baslangicIndeksi = i;
                break;
            }
        }
    }

    // 3. Benzerlik oranini hesapla
    double benzerlik = 100.0;
    if (maxLen > 0) {
        benzerlik = ((double)eslesen / maxLen) * 100.0;
    }

    printf("Birinci String Uzunlugu : %d\n", len1);
    printf("Ikinci String Uzunlugu  : %d\n", len2);
    printf("Eslesen Karakter Sayisi : %d\n", eslesen);
    printf("Stringler Ayni Mi       : %s\n", ayniMi ? "Evet" : "Hayir");
    printf("Alt String Bulundu Mu   : %s\n", (baslangicIndeksi != -1) ? "Evet" : "Hayir");
    if (baslangicIndeksi != -1) {
        printf("Baslangic Indeksi       : %d\n", baslangicIndeksi);
    } else {
        printf("Baslangic Indeksi       : Yok\n");
    }
    printf("Benzerlik Orani         : %%%.2f\n", benzerlik);

    return 0;
}
