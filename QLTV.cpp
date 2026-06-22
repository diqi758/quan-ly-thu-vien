#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX 100
#define PHAT_MOI_NGAY 5000  

typedef struct {
    char maSach[20];
    char tenSach[50];
    char tacGia[50];
    char theLoai[30];
    int soLuong;
    char tinhTrang[20]; 
} Sach;

typedef struct {
    char maBD[20]; 
    char tenBD[50];
    char loaiBD[20];    
} BanDoc;

typedef struct {
    char maSach[20];
    char maBD[20]; 
    int ngayMuon;        
    int hanTra;           
    int ngayTraThucTe;    
    int trangThai;       
} MuonTra;

Sach dsSach[MAX];
BanDoc dsBanDoc[MAX];
MuonTra dsMuonTra[MAX];

int nSach = 0;
int nBanDoc = 0;
int nMuonTra = 0;

int ngayHienTai = 0; 


int timViTriSach(char ma[]) {
    for (int i = 0; i < nSach; i++) {
        if (strcmp(ma, dsSach[i].maSach) == 0)
            return i;
    }
    return -1;
}

int timViTriBanDoc(char ma[]) {
    for (int i = 0; i < nBanDoc; i++) {
        if (strcmp(ma, dsBanDoc[i].maBD) == 0) 
            return i;
    }
    return -1;
}

void docFileSach() {
    FILE *f = fopen("sach.txt", "r");
    if (f == NULL) return;

    while (nSach < MAX && fscanf(f, "%[^|]|%[^|]|%[^|]|%[^|]|%d\n",
            dsSach[nSach].maSach, dsSach[nSach].tenSach,
            dsSach[nSach].tacGia, dsSach[nSach].theLoai,
            &dsSach[nSach].soLuong) == 5) {

        strcpy(dsSach[nSach].tinhTrang,
               dsSach[nSach].soLuong == 0 ? "Het sach" : "Con sach");
        nSach++;
    }
    fclose(f);
}

void luuFileSach() {
    FILE *f = fopen("sach.txt", "w");
    for (int i = 0; i < nSach; i++) {
        fprintf(f, "%s|%s|%s|%s|%d\n",
                dsSach[i].maSach, dsSach[i].tenSach,
                dsSach[i].tacGia, dsSach[i].theLoai, dsSach[i].soLuong);
    }
    fclose(f);
}

void docFileBanDoc() {
    FILE *f = fopen("bandoc.txt", "r");
    if (f == NULL) return;

    while (nBanDoc < MAX && fscanf(f, "%[^|]|%[^|]|%[^\n]\n",
            dsBanDoc[nBanDoc].maBD, dsBanDoc[nBanDoc].tenBD, 
            dsBanDoc[nBanDoc].loaiBD) == 3) {
        nBanDoc++;
    }
    fclose(f);
}

void luuFileBanDoc() {
    FILE *f = fopen("bandoc.txt", "w");
    for (int i = 0; i < nBanDoc; i++) {
        fprintf(f, "%s|%s|%s\n",
                dsBanDoc[i].maBD, dsBanDoc[i].tenBD, dsBanDoc[i].loaiBD); 
    }
    fclose(f);
}

void docFileMuonTra() {
    FILE *f = fopen("muontra.txt", "r");
    if (f == NULL) return;

    while (nMuonTra < MAX && fscanf(f, "%[^|]|%[^|]|%d|%d|%d|%d\n",
            dsMuonTra[nMuonTra].maSach, dsMuonTra[nMuonTra].maBD, 
            &dsMuonTra[nMuonTra].ngayMuon, &dsMuonTra[nMuonTra].hanTra,
            &dsMuonTra[nMuonTra].ngayTraThucTe,
            &dsMuonTra[nMuonTra].trangThai) == 6) {
        nMuonTra++;
    }
    fclose(f);
}

void luuFileMuonTra() {
    FILE *f = fopen("muontra.txt", "w");
    for (int i = 0; i < nMuonTra; i++) {
        fprintf(f, "%s|%s|%d|%d|%d|%d\n",
                dsMuonTra[i].maSach, dsMuonTra[i].maBD, 
                dsMuonTra[i].ngayMuon, dsMuonTra[i].hanTra,
                dsMuonTra[i].ngayTraThucTe, dsMuonTra[i].trangThai);
    }
    fclose(f);
}

void themSach() {
    printf("\n===== THEM SACH =====\n");

    char ma[20];
    printf("Ma sach: ");
    scanf("%s", ma);

    if (timViTriSach(ma) != -1) {
        printf("Ma sach da ton tai!\n");
        return;
    }

    strcpy(dsSach[nSach].maSach, ma);
    getchar();

    printf("Ten sach: ");
    fgets(dsSach[nSach].tenSach, 50, stdin);
    dsSach[nSach].tenSach[strcspn(dsSach[nSach].tenSach, "\n")] = 0;

    printf("Tac gia: ");
    fgets(dsSach[nSach].tacGia, 50, stdin);
    dsSach[nSach].tacGia[strcspn(dsSach[nSach].tacGia, "\n")] = 0;

    printf("The loai: ");
    fgets(dsSach[nSach].theLoai, 30, stdin);
    dsSach[nSach].theLoai[strcspn(dsSach[nSach].theLoai, "\n")] = 0;

    printf("So luong: ");
    scanf("%d", &dsSach[nSach].soLuong);

    strcpy(dsSach[nSach].tinhTrang,
           dsSach[nSach].soLuong == 0 ? "Het sach" : "Con sach");

    nSach++;
    printf("Them thanh cong!\n");
}

void hienThiSach() {
    printf("\n===== DANH SACH SACH =====\n");

    if (nSach == 0) {
        printf("Khong co sach!\n");
        return;
    }

    for (int i = 0; i < nSach; i++) {
        printf("\nSach: %s-%s (SL: %d)\n",
               dsSach[i].maSach,
               dsSach[i].tenSach,
               dsSach[i].soLuong);

        printf("The loai: %s\n",
               dsSach[i].theLoai);

        printf("Tac gia: %s\n",
               dsSach[i].tacGia);
    }
}

void timKiemSach() {
    int chon;
    printf("\n===== TIM KIEM SACH =====\n");
    printf("1. Theo ma sach\n2. Theo ten sach\nChon: ");
    scanf("%d", &chon);

    int dem = 0;

    if (chon == 1) {
        char ma[20];
        printf("Nhap ma sach: ");
        scanf("%s", ma);

        int vt = timViTriSach(ma);
        if (vt != -1) {
            printf("Ten: %s - Tac gia: %s - SL: %d\n",
                    dsSach[vt].tenSach, dsSach[vt].tacGia, dsSach[vt].soLuong);
            dem++;
        }

    } else if (chon == 2) {
        char ten[50];
        getchar();
        printf("Nhap ten sach (hoac mot phan ten): ");
        fgets(ten, 50, stdin);
        ten[strcspn(ten, "\n")] = 0;

        for (int i = 0; i < nSach; i++) {
            if (strstr(dsSach[i].tenSach, ten) != NULL) {
                printf("%s - %s - %s\n",
                        dsSach[i].maSach, dsSach[i].tenSach, dsSach[i].tacGia);
                dem++;
            }
        }
    }

    if (dem == 0) printf("Khong tim thay!\n");
}

void suaSach() {
    char ma[20];
    printf("Nhap ma sach can sua: ");
    scanf("%s", ma);

    int vt = timViTriSach(ma);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }

    getchar();

    printf("Ten moi: ");
    fgets(dsSach[vt].tenSach, 50, stdin);
    dsSach[vt].tenSach[strcspn(dsSach[vt].tenSach, "\n")] = 0;

    printf("Tac gia moi: ");
    fgets(dsSach[vt].tacGia, 50, stdin);
    dsSach[vt].tacGia[strcspn(dsSach[vt].tacGia, "\n")] = 0;

    printf("So luong moi: ");
    scanf("%d", &dsSach[vt].soLuong);

    strcpy(dsSach[vt].tinhTrang,
           dsSach[vt].soLuong == 0 ? "Het sach" : "Con sach");

    printf("Cap nhat thanh cong!\n");
}

void xoaSach() {
    char ma[20];
    printf("Nhap ma sach can xoa: ");
    scanf("%s", ma);

    int vt = timViTriSach(ma);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }

    for (int i = vt; i < nSach - 1; i++)
        dsSach[i] = dsSach[i + 1];

    nSach--;
    printf("Xoa thanh cong!\n");
}

void themBanDoc() {
    printf("\n===== THEM BAN DOC =====\n");

    char ma[20];
    printf("Ma ban doc: ");
    scanf("%s", ma);

    if (timViTriBanDoc(ma) != -1) {
        printf("Ma ban doc da ton tai!\n");
        return;
    }

    strcpy(dsBanDoc[nBanDoc].maBD, ma); 
    getchar();

    printf("Ten ban doc: ");
    fgets(dsBanDoc[nBanDoc].tenBD, 50, stdin);
    dsBanDoc[nBanDoc].tenBD[strcspn(dsBanDoc[nBanDoc].tenBD, "\n")] = 0;

    printf("Loai ban doc (SinhVien/GiangVien): ");
    fgets(dsBanDoc[nBanDoc].loaiBD, 20, stdin);
    dsBanDoc[nBanDoc].loaiBD[strcspn(dsBanDoc[nBanDoc].loaiBD, "\n")] = 0;

    nBanDoc++;
    printf("Them thanh cong!\n");
}

void hienThiBanDoc() {
    printf("\n===== DANH SACH BAN DOC =====\n");
    if (nBanDoc == 0) {
        printf("Khong co ban doc!\n");
        return;
    }

    for (int i = 0; i < nBanDoc; i++) {
        printf("%s - %s - %s\n",
               dsBanDoc[i].maBD, 
               dsBanDoc[i].tenBD,
               dsBanDoc[i].loaiBD);
    }
}

int coNoQuaHan(char maBD[]) { 
    for (int i = 0; i < nMuonTra; i++) {
        if (strcmp(maBD, dsMuonTra[i].maBD) == 0 && 
            dsMuonTra[i].trangThai == 1 &&
            ngayHienTai > dsMuonTra[i].hanTra) {
            return 1;
        }
    }
    return 0;
}

int demSachDangMuon(char maBD[]) { 
    int dem = 0;
    for (int i = 0; i < nMuonTra; i++) {
        if (strcmp(maBD, dsMuonTra[i].maBD) == 0 && dsMuonTra[i].trangThai == 1) 
            dem++;
    }
    return dem;
}

void muonSach() {
    printf("\n===== MUON SACH =====\n");

    char maSach[20], maBD[20]; 
    printf("Nhap ma sach: ");
    scanf("%s", maSach);
    printf("Nhap ma ban doc: ");
    scanf("%s", maBD); 

    int vtSach = timViTriSach(maSach);
    if (vtSach == -1) {
        printf("Khong ton tai sach!\n");
        return;
    }
    if (dsSach[vtSach].soLuong == 0) {
        printf("Sach da het!\n");
        return;
    }

    int vtBD = timViTriBanDoc(maBD); 
    if (vtBD == -1) {
        printf("Khong ton tai ban doc!\n");
        return;
    }

    if (coNoQuaHan(maBD)) { 
        printf("Ban doc dang no sach qua han, khong duoc muon them!\n");
        return;
    }

    int dangMuon = demSachDangMuon(maBD); 
    int hanMuc = (strcmp(dsBanDoc[vtBD].loaiBD, "GiangVien") == 0) ? 5 : 3;

    if (dangMuon >= hanMuc) {
        printf("Da dat han muc muon toi da (%d sach)!\n", hanMuc);
        return;
    }

    strcpy(dsMuonTra[nMuonTra].maSach, maSach);
    strcpy(dsMuonTra[nMuonTra].maBD, maBD); 

    printf("Ngay muon (so ngay): ");
    scanf("%d", &dsMuonTra[nMuonTra].ngayMuon);

    printf("So ngay duoc muon toi da (vd 7, 14...): ");
    int soNgayMuon;
    scanf("%d", &soNgayMuon);
    dsMuonTra[nMuonTra].hanTra = dsMuonTra[nMuonTra].ngayMuon + soNgayMuon;

    dsMuonTra[nMuonTra].ngayTraThucTe = 0;
    dsMuonTra[nMuonTra].trangThai = 1;
    nMuonTra++;

    dsSach[vtSach].soLuong--;
    if (dsSach[vtSach].soLuong == 0)
        strcpy(dsSach[vtSach].tinhTrang, "Het sach");

    printf("Muon sach thanh cong! Han tra: ngay %d\n", dsMuonTra[nMuonTra - 1].hanTra);
}

void traSach() {
    printf("\n===== TRA SACH =====\n");

    char maSach[20], maBD[20]; 
    printf("Nhap ma sach: ");
    scanf("%s", maSach);
    printf("Nhap ma ban doc: ");
    scanf("%s", maBD); 

    for (int i = 0; i < nMuonTra; i++) {
        if (strcmp(maSach, dsMuonTra[i].maSach) == 0 &&
            strcmp(maBD, dsMuonTra[i].maBD) == 0 && 
            dsMuonTra[i].trangThai == 1) {

            int ngayTra;
            printf("Ngay tra thuc te (so ngay): ");
            scanf("%d", &ngayTra);

            if (ngayTra < dsMuonTra[i].ngayMuon) {
                printf("Ngay tra khong hop le (truoc ngay muon)!\n");
                return;
            }

            dsMuonTra[i].ngayTraThucTe = ngayTra;
            dsMuonTra[i].trangThai = 0;

            int vtSach = timViTriSach(maSach);
            if (vtSach != -1) {
                dsSach[vtSach].soLuong++;
                strcpy(dsSach[vtSach].tinhTrang, "Con sach");
            }

            if (ngayTra > dsMuonTra[i].hanTra) {
                int quaHan = ngayTra - dsMuonTra[i].hanTra;
                int tienPhat = quaHan * PHAT_MOI_NGAY;
                printf("Tra tre %d ngay. Tien phat: %d VND\n", quaHan, tienPhat);
            } else {
                printf("Tra dung han!\n");
            }
            return;
        }
    }

    printf("Khong tim thay phieu muon phu hop (sai ma hoac da tra)!\n");
}

void dsDangMuon() {
    printf("\n===== SACH DANG DUOC MUON =====\n");
    int dem = 0;

    for (int i = 0; i < nMuonTra; i++) {
        if (dsMuonTra[i].trangThai == 1) {
            printf("Ma sach: %-10s Ma ban doc: %-10s Ngay muon: %-5d Han tra: %d\n",
                    dsMuonTra[i].maSach, dsMuonTra[i].maBD,
                    dsMuonTra[i].ngayMuon, dsMuonTra[i].hanTra);
            dem++;
        }
    }

    if (dem == 0) printf("Khong co sach nao dang duoc muon!\n");
}

void dsQuaHan() {
    printf("\n===== SACH QUA HAN (tinh theo ngay hien tai = %d) =====\n", ngayHienTai);
    int dem = 0;

    for (int i = 0; i < nMuonTra; i++) {
        if (dsMuonTra[i].trangThai == 1 && ngayHienTai > dsMuonTra[i].hanTra) {
            printf("Ma sach: %-10s Ma ban doc: %-10s Han tra: %-5d Tre: %d ngay\n",
                    dsMuonTra[i].maSach, dsMuonTra[i].maBD,
                    dsMuonTra[i].hanTra, ngayHienTai - dsMuonTra[i].hanTra);
            dem++;
        }
    }

    if (dem == 0) printf("Khong co sach nao qua han!\n");
}

void top5SachMuonNhieu() {
    printf("\n===== TOP 5 SACH DUOC MUON NHIEU NHAT =====\n");

    if (nMuonTra == 0) {
        printf("Chua co luot muon nao!\n");
        return;
    }

    char maTam[MAX][20];
    int soLuot[MAX];
    int soLoai = 0;

    for (int i = 0; i < nMuonTra; i++) {
        int vt = -1;
        for (int j = 0; j < soLoai; j++) {
            if (strcmp(dsMuonTra[i].maSach, maTam[j]) == 0) {
                vt = j;
                break;
            }
        }

        if (vt == -1) {
            strcpy(maTam[soLoai], dsMuonTra[i].maSach);
            soLuot[soLoai] = 1;
            soLoai++;
        } else {
            soLuot[vt]++;
        }
    }

    for (int i = 0; i < soLoai - 1; i++) {
        int max = i;
        for (int j = i + 1; j < soLoai; j++)
            if (soLuot[j] > soLuot[max]) max = j;

        if (max != i) {
            int t = soLuot[i]; soLuot[i] = soLuot[max]; soLuot[max] = t;
            char tm[20];
            strcpy(tm, maTam[i]); strcpy(maTam[i], maTam[max]); strcpy(maTam[max], tm);
        }
    }

    int n = soLoai < 5 ? soLoai : 5;
    for (int i = 0; i < n; i++) {
        int vtSach = timViTriSach(maTam[i]);
        printf("%d. %s - %s - So luot muon: %d\n", i + 1, maTam[i],
                vtSach != -1 ? dsSach[vtSach].tenSach : "?", soLuot[i]);
    }
}

int main() {
    system("color F0");
    docFileSach();
    docFileBanDoc();
    docFileMuonTra();
    ngayHienTai = 30;
    int chon;

    do {
        printf("\n========== QUAN LY THU VIEN ==========\n");
        printf("1. Them sach\n");
        printf("2. Hien thi danh sach sach\n");
        printf("3. Tim kiem sach\n");
        printf("4. Sua thong tin sach\n");
        printf("5. Xoa sach\n");
        printf("6. Them ban doc\n");
        printf("7. Hien thi danh sach ban doc\n");
        printf("8. Muon sach\n");
        printf("9. Tra sach\n");
        printf("10. Danh sach sach dang duoc muon\n");
        printf("11. Danh sach sach qua han\n");
        printf("12. Top 5 sach muon nhieu nhat\n");
        printf("0. Thoat (luu du lieu)\n");
        printf("Nhap lua chon: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1: themSach(); break;
            case 2: hienThiSach(); break;
            case 3: timKiemSach(); break;
            case 4: suaSach(); break;
            case 5: xoaSach(); break;
            case 6: themBanDoc(); break;
            case 7: hienThiBanDoc(); break;
            case 8: muonSach(); break;
            case 9: traSach(); break;
            case 10: dsDangMuon(); break;
            case 11: dsQuaHan(); break;
            case 12: top5SachMuonNhieu(); break;
            case 0:
                luuFileSach();
                luuFileBanDoc();
                luuFileMuonTra();
                printf("Da luu du lieu. Tam biet!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (chon != 0);

    return 0;
}