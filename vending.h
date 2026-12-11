#ifndef VENDING_H
#define VENDING_H

#define PRODUCT_COUNT 5

extern char *products[PRODUCT_COUNT];
extern int prices[PRODUCT_COUNT];
extern int stocks[PRODUCT_COUNT];
extern int sales[PRODUCT_COUNT];

extern int totalSales;
extern int balance;

void showProducts(void);
void insertMoney(void);
void purchase(void);
void refund(void);
void showSales(void);
void resetMachine(void);
void adminMenu(void);

#endif
