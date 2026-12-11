
#include <stdio.h>
#include <windows.h>
#define PRODUCT_COUNT 5

char *products[PRODUCT_COUNT] = {
    "콜라", "사이다", "아이스티", "생수", "오렌지주스"
};

int prices[PRODUCT_COUNT] = {1500, 1500, 1800, 1000, 2000};
int stocks[PRODUCT_COUNT] = {10, 10, 10, 10, 10};
int sales[PRODUCT_COUNT] = {0, 0, 0, 0, 0};

int totalSales = 0;
int balance = 0;

void showProducts(void) {
    int i;

    printf("\n========== 음료 목록 ==========\n");
    for (i = 0; i < PRODUCT_COUNT; i++) {
        printf("%d. %-15s 가격: %d원  재고: %d개\n",
               i + 1, products[i], prices[i], stocks[i]);
    }
    printf("===============================\n");
}
void insertMoney(void) {
    int money;

    printf("\n투입할 금액을 입력하세요: ");
    if (scanf("%d", &money) != 1) {
        printf("잘못된 입력입니다.\n");
        while (getchar() != '\n');
        return;
    }
    if (money <= 0) {
        printf("올바른 금액을 입력하세요.\n");
        return;
    }
    balance += money;

    printf("%d원이 투입되었습니다.\n", money);
    printf("현재 잔액: %d원\n", balance);
}
void purchase(void) {
    int choice;
    int index;

    showProducts();

    printf("구매할 음료 번호를 입력하세요: ");

    if (scanf("%d", &choice) != 1) {
        printf("잘못된 입력입니다.\n");
        while (getchar() != '\n');
        return;
    }
    index = choice - 1;

    if (index < 0 || index >= PRODUCT_COUNT) {
        printf("존재하지 않는 상품입니다.\n");
        return;
    }
    if (stocks[index] <= 0) {
        printf("죄송합니다. 재고가 부족합니다.\n");
        return;
    }
    if (balance < prices[index]) {
        printf("잔액이 부족합니다.\n");
        printf("부족한 금액: %d원\n",
               prices[index] - balance);
        return;
    }
    balance -= prices[index];
    stocks[index]--;
    sales[index]++;
    totalSales += prices[index];

    printf("\n%s 구매가 완료되었습니다!\n", products[index]);
    printf("남은 잔액: %d원\n", balance);
}
void refund(void) {
    if (balance == 0) {
        printf("\n반환할 금액이 없습니다.\n");
        return;
    }
    printf("\n%d원이 반환되었습니다.\n", balance);
    balance = 0;
}
void showSales(void) {
    int i;

    printf("\n========== 매출 현황 ==========\n");

    for (i = 0; i < PRODUCT_COUNT; i++) {
        printf("%-15s 판매량: %d개\n",
               products[i], sales[i]);
    }
    printf("-------------------------------\n");
    printf("총 매출액: %d원\n", totalSales);
    printf("===============================\n");
}
void resetMachine(void) {
    int i;
    int confirm;

    printf("\n자판기를 초기화하시겠습니까?\n");
    printf("1. 초기화 진행\n");
    printf("2. 취소\n");
    printf("선택: ");

    if (scanf("%d", &confirm) != 1) {
        printf("잘못된 입력입니다.\n");
        while (getchar() != '\n');
        return;
    }
    if (confirm == 1) {
        for (i = 0; i < PRODUCT_COUNT; i++) {
            stocks[i] = 10;
            sales[i] = 0;
        }

        totalSales = 0;
        balance = 0;

        printf("자판기가 초기화되었습니다.\n");
    } else {
        printf("초기화를 취소했습니다.\n");
    }
}
void adminMenu(void) {
    int choice;
    int product;
    int amount;
    int newPrice;

    printf("\n========== 관리자 메뉴 ==========\n");
    printf("1. 상품 재고 보충\n");
    printf("2. 상품 가격 변경\n");
    printf("0. 관리자 메뉴 종료\n");
    printf("선택: ");

    if (scanf("%d", &choice) != 1) {
        printf("잘못된 입력입니다.\n");
        while (getchar() != '\n');
        return;
    }
    switch (choice) {
        case 1:
            showProducts();

            printf("재고를 보충할 상품 번호: ");
            if (scanf("%d", &product) != 1) {
                printf("잘못된 입력입니다.\n");
                while (getchar() != '\n');
                return;
            }

            if (product < 1 || product > PRODUCT_COUNT) {
                printf("잘못된 상품 번호입니다.\n");
                return;
            }

            printf("보충할 수량: ");
            if (scanf("%d", &amount) != 1) {
                printf("잘못된 입력입니다.\n");
                while (getchar() != '\n');
                return;
            }

            if (amount <= 0) {
                printf("올바른 수량을 입력하세요.\n");
                return;
            }

            stocks[product - 1] += amount;
            printf("재고 보충이 완료되었습니다!\n");
            break;

        case 2:
            showProducts();

            printf("가격을 변경할 상품 번호: ");
            if (scanf("%d", &product) != 1) {
                printf("잘못된 입력입니다.\n");
                while (getchar() != '\n');
                return;
            }

            if (product < 1 || product > PRODUCT_COUNT) {
                printf("잘못된 상품 번호입니다.\n");
                return;
            }

            printf("새로운 가격: ");
            if (scanf("%d", &newPrice) != 1) {
                printf("잘못된 입력입니다.\n");
                while (getchar() != '\n');
                return;
            }

            if (newPrice <= 0) {
                printf("올바른 가격을 입력하세요.\n");
                return;
            }

            prices[product - 1] = newPrice;
            printf("상품 가격이 변경되었습니다!\n");
            break;

        case 0:
            printf("관리자 메뉴를 종료합니다.\n");
            break;

        default:
            printf("잘못된 선택입니다.\n");
    }
}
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
