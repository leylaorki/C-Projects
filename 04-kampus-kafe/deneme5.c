#include <stdio.h>
#include <string.h>

int main () {

    char gunler[5][15]={"Pazartesi","Sali","Carsamba","Persembe","Cuma"};
    char urunler[3][30]={"cay","kahve","tost"};
    int  fiyatlar[3]={20,45,60};
    int  stoklar[3]={300,250,200};
    int  sepet[3]={0};
    int  satismatrisi[5][3]={0};
    int  gunlukciro[5]={0};
    int  kasabakiyesi=2000;
    int  fisnumarasi=1;

    int secim;
    int gun;

    while (1) {

        printf("\n****** KAMPUS KAFE MENU ******\n");
        printf("\n1-Siparis Olustur");
        printf("\n2-Gecmis Satis Gir veya Duzelt");
        printf("\n3-Satis Tablosu");
        printf("\n4-Haftalik Rapor");
        printf("\n5-Stok Durumu ");
        printf("\n6-Urun adına gore arama");
        printf("\n7-Gun Sonu Ozeti");
        printf("\n8-Kasa Durumu");
        printf("\n0-Cikis\n\n");

        while (1) {
            printf("Islem seciniz: ");

            if (scanf("%d",&secim) !=1) {
                printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                while (getchar() != '\n'); // Hatalı girişi tampondan temizle, yoksa sonsuz döngüye girer.
            } else if (secim<0 || secim>8) {
                printf("Gecersiz Secim! Tekrar deneyiniz.\n");
            } else {
                break;
            }
        }
        if (secim == 1) {

            printf("\n*** Siparis Menusu ***\n");

            while (1) {
                printf("Gun seciniz: ");

                if (scanf("%d",&gun) !=1) {
                    printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                    while (getchar() != '\n');
                } else if (gun<1 || gun>5) {
                    printf("Gecersiz Gun! Tekrar deneyiniz.\n");
                } else {
                    break;
                }
            }
            int gunNo = gun-1;
            for (int i = 0; i < 3; i++) {
                sepet[i] = 0; // buradaki amaç her yeni müşteride sepeti sıfırlamak
            }
            while (1) {

                int siparissecim;
                int urunsecim;
                int adet;
                int urunNo;

                while (1) {

                    printf("**** Siparis Olusturma Menusu ****\n");
                    printf("1-Sepete Ekle\n");
                    printf("2-Sepetten Cikar\n");
                    printf("3-Odeme Al\n");
                    printf("4-Iptal Et\n");
                    printf("Islem seciniz: ");

                    if (scanf("%d",&siparissecim) !=1) {
                        printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                        while (getchar() != '\n');
                    } else if (siparissecim<1 || siparissecim>4) {
                        printf("Gecersiz Secim! Tekrar deneyiniz.\n");
                    } else {
                        break;
                    }
                }
                if (siparissecim==1) {
                    for (int i=0; i<=2; i++) {
                        printf("%d - %s (%d TL)\n", i + 1, urunler[i], fiyatlar[i]);
                    } while (1) {
                        printf("Urunu sepete ekle: ");
                        if (scanf("%d",&urunsecim) !=1) {
                            printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                            while (getchar() != '\n');
                        } else if (urunsecim<1 || urunsecim>3) {
                            printf("Gecersiz Secim! Tekrar deneyiniz.\n");
                        } else {
                            break;
                        }
                    }
                    urunNo = urunsecim - 1;
                    while (1) {
                        printf("Adet giriniz: ");
                        if (scanf("%d",&adet) !=1) {
                            printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                            while (getchar() != '\n');
                        } else if (adet<=0) {
                            printf("Gecersiz Adet! Tekrar deneyiniz.\n");
                        } else if (adet>0) {
                            break;
                        }
                    }
                    int toplamSatilan = 0;
                    for (int i = 0; i < 5; i++) {
                        toplamSatilan += satismatrisi[i][urunNo];
                    }
                    int kalanStok = stoklar[urunNo] - toplamSatilan - sepet[urunNo];
                    if (adet > kalanStok) {
                        printf("Yetersiz stok! Kalan stok: %d adet.\n", kalanStok);
                    } else {
                        sepet[urunNo] += adet;
                        printf("Sepete eklendi.\n");
                    }
                }
                else if (siparissecim==2) {
                    if (sepet[0] + sepet[1] + sepet[2] == 0) {
                        printf("Sepetiniz bos.\n");
                    } else {
                        for (int i=0; i<=2; i++) {
                            printf("%d - %s (Sepette: %d adet)\n", i + 1, urunler[i], sepet[i]);
                        } while (1) {
                            printf("Cikarilacak urunu seciniz: ");
                            if (scanf("%d",&urunsecim) !=1) {
                                printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                                while (getchar() != '\n');
                            } else if (urunsecim<1 || urunsecim>3) {
                                printf("Gecersiz Secim! Tekrar deneyiniz.\n");
                            } else {
                                urunNo = urunsecim - 1;
                                if (sepet[urunNo] == 0) {
                                    printf("Bu urunden sepetinizde yok!\n");
                                } else if (sepet[urunNo] > 0) {
                                    break;
                                }
                            }
                        }
                        while (1) {
                            printf("Cikarilacak adedi giriniz: ");
                            if (scanf("%d",&adet) !=1) {
                                printf("Gecersiz Sayı Girisi! Tekrar deneyiniz.\n");
                                while (getchar() != '\n');
                            } else if (adet<=0) {
                                printf("Gecersiz adet! Pozitif bir sayi giriniz.\n");
                            } else if (adet > sepet[urunNo]) {
                                printf("Sepetteki adedi astiniz! En fazla %d adet cikarabilirsiniz.\n",sepet[urunNo]);
                            } else {
                                break;
                            }
                            }
                            sepet[urunNo] -= adet;
                            printf("Sepetten cikarildi.\n");
                    }
                }
                else if (siparissecim==3) {
                    if (sepet[0] + sepet[1] + sepet[2] == 0) {
                        printf("Sepetiniz bos.\n");
                    } else {
                        int toplamTutar=0;
                        for (int i=0;i<=2;i++) {
                            if (sepet[i]>0) {
                                int satirTutari = sepet[i] * fiyatlar[i];
                                toplamTutar += satirTutari;
                                printf("%s - %d adet x %d TL = %d TL\n", urunler[i], sepet[i], fiyatlar[i], satirTutari);
                            }
                        }
                        int odenen;
                        while (1) {
                            printf("Tutari Giriniz: ");
                            if (scanf("%d",&odenen) !=1) {
                                printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                                while (getchar() != '\n');
                            } else if (odenen<toplamTutar) {
                                printf("Yetersiz tutar! Lutfen en az %d TL giriniz.\n",toplamTutar);
                            } else if (odenen >= toplamTutar) {
                                break;
                            }
                        }
                        int paraUstu = odenen - toplamTutar;
                        for (int i = 0; i < 3; i++) {
                            satismatrisi[gunNo][i] += sepet[i];
                        }
                        gunlukciro[gunNo] += toplamTutar;
                        kasabakiyesi += toplamTutar;
                        printf("Fis No: %03d\n", fisnumarasi);
                        printf("Gun: %s\n", gunler[gunNo]);
                        printf("Toplam Tutar: %d TL\n", toplamTutar);
                        printf("Odenen: %d TL\n", odenen);
                        printf("Para Ustu: %d TL\n", paraUstu);
                        fisnumarasi++;
                        break; }

                } else if (siparissecim==4) {
                    printf("Siparis iptal edildi.\n");
                    break;
                }
            }
        }
        else if (secim==2) {
            while (1) {
                printf("Gun seciniz: ");

                if (scanf("%d",&gun) !=1) {
                    printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                    while (getchar() != '\n');
                } else if (gun<1 || gun>5) {
                    printf("Gecersiz Gun! Tekrar deneyiniz.\n");
                } else {
                    break;
                }
            }
            int gunNo = gun-1;
            for (int i = 0; i < 3; i++) {
                printf("%d - %s (Mevcut Satis: %d adet)\n", i + 1, urunler[i], satismatrisi[gunNo][i]);
            }
            int adet;
            int urunNo;
            int urunsecim;
            while (1) {
                printf("Guncellenecek urunu seciniz (1-3): ");
                if (scanf("%d", &urunsecim) != 1) {
                    printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                    while (getchar() != '\n');
                } else if (urunsecim < 1 || urunsecim > 3) {
                    printf("Gecersiz Secim! Tekrar deneyiniz.\n");
                } else {
                    break;
                }
            }
            urunNo = urunsecim - 1;
            while (1) {
                printf("Adeti giriniz: ");
                if (scanf("%d",&adet) !=1) {
                    printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                    while (getchar() != '\n');
                } else if (adet<0) {
                    printf("Gecersiz Adet! Tekrar deneyiniz.\n");
                } else {
                    break;
                }
            }
            int eskiAdet = satismatrisi[gunNo][urunNo];
            satismatrisi[gunNo][urunNo] = adet;

            int fark = adet - eskiAdet;
            int tutarFarki = fark * fiyatlar[urunNo];

            gunlukciro[gunNo] += tutarFarki;
            kasabakiyesi += tutarFarki;

            printf("Satis basariyla guncellendi.\n");
        }
        else if (secim==3) {
            printf("\n***** SATIS TABLOSU *****\n");
            printf("%-12s %-10s %-10s %-10s %-12s\n", "Gun", urunler[0], urunler[1], urunler[2], "Gunluk Ciro");
            for (int i=0;i<=4;i++) {
                printf("%-12s ", gunler[i]);
                for (int j=0;j<=2;j++) {
                    printf("%-10d ", satismatrisi[i][j]);
                }
                printf("%d TL\n", gunlukciro[i]);
            }
        }
        else if (secim==4) {
            printf("\n****** HAFTALIK RAPOR ******\n");
            int haftalikToplamCiro = 0;
            for (int i = 0; i < 5; i++) {
                haftalikToplamCiro += gunlukciro[i];
            }
            int enCokGunIndeks = 0;
            int maxCiro = gunlukciro[0];
            for (int i = 1; i < 5; i++) {
                if (gunlukciro[i] > maxCiro) {
                    maxCiro = gunlukciro[i];
                    enCokGunIndeks = i;
                }
            }
            printf("\nUrun Bazinda Haftalik Satis:\n");
            for (int j = 0; j < 3; j++) { // Dış döngü: Ürünler
                int urunToplam = 0;
                for (int i = 0; i < 5; i++) { // İç döngü: Günler
                    urunToplam += satismatrisi[i][j];
                }
                printf("%s: %d adet (%d TL)\n", urunler[j], urunToplam, urunToplam * fiyatlar[j]);
            }
            printf("\nHaftalik Toplam Ciro: %d TL\n", haftalikToplamCiro);
            if (maxCiro == 0) {
                printf("Henuz hic satis yapilmadi.\n");
            } else {
                printf("En Cok Ciro Yapilan Gun: %s (%d TL)\n", gunler[enCokGunIndeks], maxCiro);
            }
        }
        else if (secim==5) {
            printf("\n****** STOK DURUMU ******\n");
            for (int j = 0; j < 3; j++) {
                int toplamsatilan = 0;
                for (int i = 0; i < 5; i++) {
                    toplamsatilan += satismatrisi[i][j];
                }
                int kalanStok = stoklar[j] - toplamsatilan;
                printf("%s -> Baslangic: %d | Satilan: %d | Kalan: %d",
                    urunler[j], stoklar[j], toplamsatilan, kalanStok);
                if (kalanStok <= 0) {
                    printf(" [STOK BITTI!]\n");
                } else if (kalanStok <= 5) {
                    printf(" [KRITIK STOK!]\n");
                } else {
                    printf("\n"); // Uyarı yoksa sadece alt satıra geç
                }
            }
        }
        else if (secim==6) {
            char arama[20];
            printf("Aradiginiz Urunu Giriniz: ");
            scanf("%s", arama);
            int bulundu = -1;
            for (int i=0;i<3;i++) {
                if (strcmp(arama, urunler[i]) == 0) {
                    bulundu = i;
                    break;
                }
            }
            if (bulundu == -1) {
                printf("Aranan urun bulunamadi!\n");
            } else {
                printf("\nUrun: %s | Birim Fiyat: %d TL\n", urunler[bulundu], fiyatlar[bulundu]);

                int toplamAdet = 0;
                for (int i = 0; i < 5; i++) {
                    printf("%s: %d adet\n", gunler[i], satismatrisi[i][bulundu]);
                    toplamAdet += satismatrisi[i][bulundu];
                }
                printf("Haftalik Toplam Satis: %d adet (%d TL)\n", toplamAdet, toplamAdet * fiyatlar[bulundu]);
            }
        }
        else if (secim==7) {
            while (1) {
                printf("Gun seciniz: ");

                if (scanf("%d",&gun) !=1) {
                    printf("Gecersiz Karakter Girisi! Tekrar deneyiniz.\n");
                    while (getchar() != '\n');
                } else if (gun<1 || gun>5) {
                    printf("Gecersiz Gun! Tekrar deneyiniz.\n");
                } else {
                    break;
                }
            }
            int gunNo = gun-1;
            printf("\n***** %s GUN SONU OZETI *****\n", gunler[gunNo]);
            for (int j=0;j<3;j++) {
                int adet = satismatrisi[gunNo][j];
                int tutar = adet * fiyatlar[j];
                printf("%s: %d adet (%d TL)\n", urunler[j], adet, tutar);
            }
            printf("\nGünlük Toplam Ciro: %d TL\n", gunlukciro[gunNo]);
            if (gunlukciro[gunNo] == 0) {
                printf("Bu gun hic satis yapilmadi.\n");
            }
        }
        else if (secim==8) {
            printf("\n***** KASA DURUMU *****\n");
            printf("Toplam Kasa Bakiyesi: %d TL\n", kasabakiyesi);
        }
        else if (secim==0) {
            printf("\nProgramdan cikiliyor. Iyi gunler!\n");
            break;
        }
        }
    return 0;
}