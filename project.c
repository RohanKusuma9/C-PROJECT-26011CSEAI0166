#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LEN 100
#define TAX_RATE 0.10

struct Date {
    int day;
    int month;
    int year;
};

struct Customer {
    char name[MAX_NAME_LEN];
    char phone[25];
    char address[MAX_NAME_LEN];
};

struct LineItem {
    char item_name[MAX_NAME_LEN];
    int quantity;
    double unit_price;
    double line_total;
};

struct Order {
    int order_id;
    struct Date order_date;
    struct Customer customer;
    struct LineItem items[MAX_ITEMS];
    int item_count;
    double subtotal;
    double tax;
    double grand_total;
};

void trimNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void inputOrder(struct Order *order) {
    printf("=== Enter Order Details ===\n");
    printf("Order ID: ");
    scanf("%d", &order->order_id);

    printf("Order Date (DD MM YYYY): ");
    scanf("%d %d %d", &order->order_date.day, &order->order_date.month, &order->order_date.year);
    clearInputBuffer();

    printf("Customer Name: ");
    fgets(order->customer.name, MAX_NAME_LEN, stdin);
    trimNewline(order->customer.name);

    printf("Customer Phone: ");
    fgets(order->customer.phone, sizeof(order->customer.phone), stdin);
    trimNewline(order->customer.phone);

    printf("Customer Address: ");
    fgets(order->customer.address, MAX_NAME_LEN, stdin);
    trimNewline(order->customer.address);

    printf("Number of line items (1-%d): ", MAX_ITEMS);
    scanf("%d", &order->item_count);
    if (order->item_count < 1) {
        order->item_count = 1;
    } else if (order->item_count > MAX_ITEMS) {
        order->item_count = MAX_ITEMS;
    }
    clearInputBuffer();

    for (int i = 0; i < order->item_count; i++) {
        struct LineItem *item = &order->items[i];
        printf("\n--- Item %d ---\n", i + 1);
        printf("Item Name: ");
        fgets(item->item_name, MAX_NAME_LEN, stdin);
        trimNewline(item->item_name);

        printf("Quantity: ");
        scanf("%d", &item->quantity);

        printf("Unit Price: ");
        scanf("%lf", &item->unit_price);
        clearInputBuffer();
    }
}

void computeTotals(struct Order *order) {
    order->subtotal = 0.0;

    for (int i = 0; i < order->item_count; i++) {
        struct LineItem *item = &order->items[i];
        item->line_total = item->quantity * item->unit_price;
        order->subtotal += item->line_total;
    }

    order->tax = order->subtotal * TAX_RATE;
    order->grand_total = order->subtotal + order->tax;
}

void writeInvoice(const struct Order *order, FILE *out) {
    fprintf(out, "============================================================\n");
    fprintf(out, "                         INVOICE                            \n");
    fprintf(out, "============================================================\n");
    fprintf(out, "Order ID   : %d\n", order->order_id);
    fprintf(out, "Order Date : %02d/%02d/%04d\n",
            order->order_date.day, order->order_date.month, order->order_date.year);
    fprintf(out, "------------------------------------------------------------\n");
    fprintf(out, "Customer   : %s\n", order->customer.name);
    fprintf(out, "Phone      : %s\n", order->customer.phone);
    fprintf(out, "Address    : %s\n", order->customer.address);
    fprintf(out, "------------------------------------------------------------\n");
    fprintf(out, "%-25s %8s %12s %12s\n", "Item Name", "Qty", "Unit Price", "Line Total");
    fprintf(out, "------------------------------------------------------------\n");

    for (int i = 0; i < order->item_count; i++) {
        const struct LineItem *item = &order->items[i];
        fprintf(out, "%-25s %8d %12.2f %12.2f\n",
                item->item_name, item->quantity, item->unit_price, item->line_total);
    }

    fprintf(out, "------------------------------------------------------------\n");
    fprintf(out, "%47s %12.2f\n", "Subtotal:", order->subtotal);
    fprintf(out, "%47s %12.2f\n", "Tax (10%):", order->tax);
    fprintf(out, "%47s %12.2f\n", "Grand Total:", order->grand_total);
    fprintf(out, "============================================================\n");
}

int exportInvoiceToFile(const struct Order *order, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return 0;
    }

    writeInvoice(order, fp);
    fclose(fp);
    return 1;
}

int main(void) {
    struct Order order;
    const char *filename = "invoice.txt";

    inputOrder(&order);
    computeTotals(&order);

    printf("\n");
    writeInvoice(&order, stdout);

    if (exportInvoiceToFile(&order, filename)) {
        printf("\nInvoice successfully exported to '%s'.\n", filename);
    } else {
        fprintf(stderr, "\nFailed to export invoice.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}