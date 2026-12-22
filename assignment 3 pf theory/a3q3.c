#include <stdio.h>
#include <stdlib.h>

struct Book {
    int id;
    char title[100];
    float price;
    int quantity;
};

// 1. Dynamically allocate memory for n books
struct Book *allocateBooks(int n) {
    struct Book *books = (struct Book *)malloc(n * sizeof(struct Book));
    return books; // Returns NULL automatically if malloc fails
}

// 2. Input details for all n books
void inputBooks(struct Book *books, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nBook %d:\n", i + 1);
        printf("ID: ");
        scanf("%d", &books[i].id);

        printf("Title: ");
        getchar();
        fgets(books[i].title,sizeof(books[i].title),stdin);
        books[i].title[strcspn(books[i].title,"\n")] ='\0'; // Leading space clears leftover newline; reads spaces

        printf("Price: ");
        scanf("%f", &books[i].price);

        printf("Quantity: ");
        scanf("%d", &books[i].quantity);
    }
}

// 3. Display all books in a formatted table
void displayBooks(struct Book *books, int n) {
    printf("\n%-8s %-25s %-12s %-6s\n", "ID", "Title", "Price", "Qty");
    for (int i = 0; i < n; i++) {
        printf("%-8d %-25s %-12.2f %-6d\n",
               books[i].id, books[i].title, books[i].price, books[i].quantity);
    }
}

// 4. Calculate total inventory value (sum of price * quantity)
float calculateTotalValue(struct Book *books, int n) {
    float total = 0.0f;
    for (int i = 0; i < n; i++) {
        total += books[i].price * books[i].quantity;
    }
    return total;
}

// 5. Find and return the index of the most expensive book
int findMostExpensive(struct Book *books, int n) {
    int maxIdx = 0;
    for (int i = 1; i < n; i++) {
        if (books[i].price > books[maxIdx].price) {
            maxIdx = i;
        }
    }
    return maxIdx;
}

// 6. Calculate median price using a temporary sorted float array
float calculateMedianPrice(struct Book *books, int n) {
    float *tempPrices = (float *)malloc(n * sizeof(float));
    if (tempPrices == NULL) {
        printf("Memory allocation failed for median calculation.\n");
        exit(EXIT_FAILURE);
    }

    // Copy prices without altering original books array
    for (int i = 0; i < n; i++) {
        tempPrices[i] = books[i].price;
    }

    // Sort temporary prices in ascending order (Bubble Sort)
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (tempPrices[j] > tempPrices[j + 1]) {
                float swap = tempPrices[j];
                tempPrices[j] = tempPrices[j + 1];
                tempPrices[j + 1] = swap;
            }
        }
    }

    float median;
    if (n % 2 == 1) {
        median = tempPrices[n / 2];
    } else {
        median = (tempPrices[(n / 2) - 1] + tempPrices[n / 2]) / 2.0f;
    }

    free(tempPrices); // Release temporary memory before returning
    return median;
}

// 7. Print reorder lines, update *reorderCount, and return total reorder cost
float calculateReorderCost(struct Book *books, int n, int *reorderCount) {
    *reorderCount = 0;
    float totalReorderCost = 0.0f;

    printf("\nReorder report (stock below 5, restock to 10):\n");
    for (int i = 0; i < n; i++) {
        if (books[i].quantity < 5) {
            int copiesToOrder = 10 - books[i].quantity;
            float orderCost = copiesToOrder * (books[i].price * 0.80f);

            printf("%s - order %d copies - Rs. %.2f\n",
                   books[i].title, copiesToOrder, orderCost);

            (*reorderCount)++;
            totalReorderCost += orderCost;
        }
    }

    return totalReorderCost;
}

// 8. Main execution flow
int main() {
    int n;

    // Validate number of books (> 0)
    do {
        printf("Number of books: ");
        scanf("%d", &n);
        if (n <= 0) {
            printf("Invalid input. Number of books must be greater than zero.\n");
        }
    } while (n <= 0);

    // Allocate memory and verify success
    struct Book *books = allocateBooks(n);
    if (books == NULL) {
        printf("Error: Could not allocate memory for %d books.\n", n);
        return EXIT_FAILURE;
    }

    // Input and display inventory
    inputBooks(books, n);
    displayBooks(books, n);

    // Inventory analysis
    float totalValue = calculateTotalValue(books, n);
    int maxIdx = findMostExpensive(books, n);
    float medianPrice = calculateMedianPrice(books, n);

    printf("\nTotal inventory value: Rs. %.2f\n", totalValue);
    printf("Most expensive book: %s (Rs. %.2f)\n",
           books[maxIdx].title, books[maxIdx].price);
    printf("Median price: Rs. %.2f\n", medianPrice);

    // Reorder report
    int reorderCount = 0;
    float totalReorderCost = calculateReorderCost(books, n, &reorderCount);

    if (reorderCount == 0) {
        printf("No books need to be reordered.\n");
    } else {
        printf("Books to reorder: %d\n", reorderCount);
        printf("Total reorder cost: Rs. %.2f\n", totalReorderCost);
    }

    // Release allocated memory
    free(books);
    books = NULL;

    return EXIT_SUCCESS;
}
