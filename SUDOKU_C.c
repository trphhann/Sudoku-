#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <mmsystem.h>
#include <time.h>

void textColor(int color) {
    int final_color = 240;

    switch(color) {
        case 12: 
            final_color = 244; 
            break;
            
        case 11: 
            final_color = 241; 
            break;
            
        case 10: 
            final_color = 242; 
            break;
            
        case 14:
            final_color = 245; 
            break;
            
        case 15: 
            final_color = 240; 
            break;
            
        case 8:  
            final_color = 240; 
            break;
            
        case 175: 
            final_color = 31; 
            break;
            
        default:
            final_color = 240 + (color % 16);
            break;
    }
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), final_color);
}

int KiemTra(int a[9][9], int r, int c, int k) {
    int i, j;
    int r_box, c_box;

    for (i = 0; i < 9; i++) {
        if (a[r][i] == k) return 0;
    }

    for (i = 0; i < 9; i++) {
        if (a[i][c] == k) return 0;
    }

    r_box = r - r % 3;
    c_box = c - c % 3;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (a[i + r_box][j + c_box] == k) return 0;
        }
    }

    return 1;
}

int KiemTraChienThang(int a[9][9]) {
    int i, j;

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (a[i][j] == 0) return 0;
        }
    }

    return 1;
}

int GiaiSudoku(int a[9][9], int r, int c) {
    int k;

    if (r == 8 && c == 9) return 1;

    if (c == 9) {
        r++;
        c = 0;
    }

    if (a[r][c] != 0) return GiaiSudoku(a, r, c + 1);

    for (k = 1; k <= 9; k++) {
        if (KiemTra(a, r, c, k)) {
            a[r][c] = k;

            if (GiaiSudoku(a, r, c + 1)) return 1;

            a[r][c] = 0;
        }
    }

    return 0;
}

void TronMang(int arr[], int n) {
    int i, j, temp;

    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int GiaiSudokuRandom(int a[9][9], int r, int c) {
    int nums[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int i, k;

    if (r == 8 && c == 9) return 1;

    if (c == 9) {
        r++;
        c = 0;
    }

    if (a[r][c] != 0) return GiaiSudokuRandom(a, r, c + 1);

    TronMang(nums, 9);

    for (i = 0; i < 9; i++) {
        k = nums[i];

        if (KiemTra(a, r, c, k)) {
            a[r][c] = k;

            if (GiaiSudokuRandom(a, r, c + 1)) return 1;

            a[r][c] = 0;
        }
    }

    return 0;
}

void TaoDe(int a[9][9], int soOTrong) {
    int i, j;
    int count;
    int r, c;

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            a[i][j] = 0;
        }
    }

    GiaiSudokuRandom(a, 0, 0);

    count = soOTrong;
    while (count > 0) {
        r = rand() % 9;
        c = rand() % 9;

        if (a[r][c] != 0) {
            a[r][c] = 0;
            count--;
        }
    }
}

void InBang(int a[9][9]) {
    int i, j;

    printf("\n");

    for (i = 0; i < 9; i++) {
        if (i % 3 == 0 && i != 0) printf("  -----------------------\n");

        printf("  ");

        for (j = 0; j < 9; j++) {
            if (j % 3 == 0 && j != 0) printf("| ");

            if (a[i][j] == 0) printf(". ");
            else printf("%d ", a[i][j]);
        }

        printf("\n");
    }

    printf("\n");
}

void HienThiChienThang() {
    system("cls");
    textColor(10);
    printf("\n\n");
    printf("  __   __  ____  _  _    _    _  ____  __ _  _  _  _ \n");
    printf("  \\ \\ / / /  _ \\| | | |  \\ \\  / /|  _ \\|  \\| || \\| || |\n");
    printf("   \\ V /  | | | | | | |   \\ \\/ / | | | | . ` || . ` || |\n");
    printf("    | |   | |_| | |_| |    \\  /  | |_| | |\\  || |\\  ||_|\n");
    printf("    |_|   \\____/ \\___/      \\/   |____/|_| \\_||_| \\_|(_)\n");
    printf("\n");

    textColor(14);
    printf("    =========================================================\n");
    printf("    |   CHUC MUNG! BAN DA GIAI THANH CONG BANG SUDOKU NAY!  |\n");
    printf("    =========================================================\n\n");

    textColor(15);
    printf("            (Bam phim bat ky de quay ve MENU chinh...)\n");
    _getch();
}

void ChoiGame(int bang[9][9], int bang_goc[9][9], int *cur_r, int *cur_c, int *co_game_do, int *so_goi_y) {
    int i, j;
    int phim;
    int val;
    int temp_bang[9][9];

    while (1) {
        system("cls");
        textColor(10);
        printf("\n   ==================================\n");
        printf("   |        DANG CHOI SUDOKU        |\n");
        printf("   ==================================\n\n");

        for (i = 0; i < 9; i++) {
            if (i % 3 == 0 && i != 0) {
                textColor(0);
                printf("  -----------------------------------\n");
            }

            printf("  ");

            for (j = 0; j < 9; j++) {
                if (j % 3 == 0 && j != 0) {
                    textColor(0);
                    printf("| ");
                }

                if (i == *cur_r && j == *cur_c) {
                    textColor(175);
                } else if (bang_goc[i][j] != 0) {
                    textColor(12);
                } else if (bang[i][j] != 0) {
                    textColor(1);
                } else {
                    textColor(8);
                }

                if (bang[i][j] == 0) printf(" . ");
                else printf(" %d ", bang[i][j]);

                textColor(0);
            }

            printf("\n");
        }

        printf("\n");
        textColor(0);
        printf(" [Mui Ten] Di chuyen   [1-9] Dien so   [0/Del] Xoa   [G] Goi y (%d)   [ESC] Menu\n", *so_goi_y);

        phim = _getch();

        if (phim == 27) {
            break;
        } else if (phim == 'G' || phim == 'g') {
            if (bang_goc[*cur_r][*cur_c] != 0 || bang[*cur_r][*cur_c] != 0) {
                textColor(12);
                printf("  O nay da co so, khong the goi y!");
                _getch();
            } else if (*so_goi_y <= 0) {
                textColor(12);
                printf("  Ban da het luot goi y roi!");
                _getch();
            } else {
                for (i = 0; i < 9; i++) {
                    for (j = 0; j < 9; j++) {
                        temp_bang[i][j] = bang[i][j];
                    }
                }

                if (GiaiSudoku(temp_bang, 0, 0) == 1) {
                    bang[*cur_r][*cur_c] = temp_bang[*cur_r][*cur_c];
                    (*so_goi_y)--;

                    if (KiemTraChienThang(bang) == 1) {
                        InBang(bang);
                        *co_game_do = 0;
                        Sleep(1000);
                        HienThiChienThang();
                        break;
                    }
                } else {
                    textColor(12);
                    printf("  Bang dang bi sai logic o dau do, may khong the goi y!");
                    _getch();
                }
            }
        } else if (phim >= '1' && phim <= '9') {
            val = phim - '0';

            if (bang_goc[*cur_r][*cur_c] == 0) {
                if (KiemTra(bang, *cur_r, *cur_c, val)) {
                    bang[*cur_r][*cur_c] = val;

                    if (KiemTraChienThang(bang) == 1) {
                        InBang(bang);
                        *co_game_do = 0;
                        Sleep(1000);
                        HienThiChienThang();
                        break;
                    }
                } else {
                    textColor(12);
                    printf("  Sai luat! Khong the dien so nay.");
                    _getch();
                }
            } else {
                textColor(12);
                printf("  O nay la cua de bai, khong the sua!");
                _getch();
            }
        } else if (phim == '0' || phim == 8) {
            if (bang_goc[*cur_r][*cur_c] == 0) {
                bang[*cur_r][*cur_c] = 0;
            }
        } else if (phim == 224 || phim == -32 || phim == 0) {
            phim = _getch();

            if (phim == 72) {
                (*cur_r)--;
                if (*cur_r < 0) *cur_r = 8;
            } else if (phim == 80) {
                (*cur_r)++;
                if (*cur_r > 8) *cur_r = 0;
            } else if (phim == 75) {
                (*cur_c)--;
                if (*cur_c < 0) *cur_c = 8;
            } else if (phim == 77) {
                (*cur_c)++;
                if (*cur_c > 8) *cur_c = 0;
            }
        }
    }
}

int main() {
    char *menu[] = {"1. NEW GAME", "2. CONTINUE", "3. EXIT"};
    int tong_so_muc = 3;
    int vi_tri_chon = 0;
    int phim_bam;
    int bang[9][9];
    int bang_goc[9][9];
    int cur_r = 0, cur_c = 0;
    int co_game_do = 0;
    int so_goi_y = 3;
    int i, j;
    char muc_do;
    int soOTrong;

    waveOutSetVolume(0, 0x19991999);
    PlaySound(TEXT("Oregairu.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
    srand(time(NULL));
	system("color F0");
	
    while (1) {
        while (1) {
            system("cls");

            textColor(12);
            printf("\n   ___ _   _ ____   ___  _  __ _   _\n");
            printf("  / __| | | |  _ \\ / _ \\| |/ /| | | |\n");
            printf("  \\__ \\ |_| | | | | (_) |   < | |_| |\n");
            printf("  |___/\\__,_|_| |_|\\___/|_|\\_\\\\___/ \n\n");

            for (i = 0; i < tong_so_muc; i++) {
                if (i == vi_tri_chon) {
                    textColor(14);
                    printf("        >> %s <<\n", menu[i]);
                } else {
                    textColor(15);
                    printf("           %s\n", menu[i]);
                }
            }

            textColor(8);
            printf("\n\n  Dung phim Mui Ten (Len/Xuong) de di chuyen.\n  Nhan ENTER de chon.");

            phim_bam = _getch();

            if (phim_bam == 224 || phim_bam == -32 || phim_bam == 0) {
                phim_bam = _getch();

                if (phim_bam == 72) {
                    vi_tri_chon--;
                    if (vi_tri_chon < 0) vi_tri_chon = tong_so_muc - 1;
                } else if (phim_bam == 80) {
                    vi_tri_chon++;
                    if (vi_tri_chon >= tong_so_muc) vi_tri_chon = 0;
                }
            } else if (phim_bam == 13) {
                break;
            }
        }

        switch (vi_tri_chon) {
            case 0:
                system("cls");
                textColor(14);
                printf("\n   ==================================\n");
                printf("   |        CHON MUC DO KHO         |\n");
                printf("   ==================================\n\n");
                textColor(15);
                printf("   1. DE (Easy) - Xoa 30 o\n");
                printf("   2. TRUNG BINH (Medium) - Xoa 45 o\n");
                printf("   3. KHO (Hard) - Xoa 55 o\n");
                printf("\n   Lua chon cua ban (1-3): ");

                muc_do = _getch();
                soOTrong = 30;

                if (muc_do == '2') soOTrong = 45;
                else if (muc_do == '3') soOTrong = 55;

                TaoDe(bang, soOTrong);

                for (i = 0; i < 9; i++) {
                    for (j = 0; j < 9; j++) {
                        bang_goc[i][j] = bang[i][j];
                    }
                }

                cur_r = 0;
                cur_c = 0;
                co_game_do = 1;
                so_goi_y = 3;

                ChoiGame(bang, bang_goc, &cur_r, &cur_c, &co_game_do, &so_goi_y);
                break;

            case 1:
                if (co_game_do == 1) {
                    ChoiGame(bang, bang_goc, &cur_r, &cur_c, &co_game_do, &so_goi_y);
                } else {
                    system("cls");
                    textColor(12);
                    printf("\n  Khong co tran dau nao dang do! Vui long chon NEW GAME.\n");
                    printf("  Bam phim bat ky de quay lai...");
                    _getch();
                }
                break;

            case 2:
                system("cls");
                textColor(15);
                printf("Cam on ban da choi game! Tam biet.\n");
                return 0;
        }
    }

    return 0;
}
