#include <stdio.h>
#include <windows.h>
#include "vending.h"

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int menu;

    printf("================================\n");
    printf("     스마트 음료 자판기\n");
    printf("================================\n");

    while (1) {
        printf("\n현재 잔액: %d원\n", balance);

        printf("\n1. 상품 목록 확인\n");
        printf("2. 금액 투입\n");
        printf("3. 음료 구매\n");
        printf("4. 잔액 반환 / 구매 취소\n");
        printf("5. 매출 확인\n");
        printf("6. 자판기 초기화\n");
        printf("7. 관리자 메뉴\n");
        printf("0. 프로그램 종료\n");

        printf("\n메뉴를 선택하세요: ");

        if (scanf("%d", &menu) != 1) {
            printf("숫자를 입력해주세요.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (menu) {
            case 1:
                showProducts();
                break;

            case 2:
                insertMoney();
                break;

            case 3:
                purchase();
                break;

            case 4:
                refund();
                break;

            case 5:
                showSales();
                break;

            case 6:
                resetMachine();
                break;

            case 7:
                adminMenu();
                break;

            case 0:
                printf("\n자판기 프로그램을 종료합니다.\n");
                return 0;

            default:
                printf("잘못된 메뉴 선택입니다.\n");
        }
    }
}
