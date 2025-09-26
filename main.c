#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

typedef struct {
    char *name;
    uint64_t priceCents;
    uint64_t pageCount;
    char *language;
    double weight;
    uint16_t publishYear;
} Book;

typedef struct BookLL BookLL;
struct BookLL {
    BookLL *next;
    Book value;
};

BookLL *mkBookLL(Book value) {
    BookLL *bll = calloc(1, sizeof(BookLL));
    bll->value = value;
    return bll;
}

BookLL freeBookLL(BookLL *ll) {
    if(ll->next) freeBookLL(ll->next);
    free(ll);
}

BookLL *getBookLL(BookLL *ll, int n) {
    if(n <= 0) return ll;
    if(!ll->next) return NULL;
    return getBookLL(ll->next, n - 1);
}

BookLL *appendBookLL(BookLL *ll, Book value) {
    if(ll->next) return appendBookLL(ll->next, value);
    BookLL *next = mkBookLL(value);
    ll->next = next;
    return next;
}

void walkBookLL(BookLL *ll, void fn(Book)) {
    if(!ll) return;
    fn(ll->value);
    walkBookLL(ll->next, fn);
}

void printBook(Book book) {
    printf("================================\n");
    printf("TITLE: %s\n", book.name);
    printf("PRICE: $%d.%.2d\n", book.priceCents / 100, book.priceCents % 100);
    printf("PAGE COUNT: %d\n", book.pageCount);
    printf("LANGUAGE: %s\n", book.language);
    printf("WEIGHT: %.2fkg\n", book.weight);
    printf("PUBLISHED IN %d\n", book.publishYear);
    printf("================================\n");
}

int main(void) {
    BookLL *list = mkBookLL((Book){
        .name = "Harry Potter and the Philosopher's Stone",
        .priceCents = 6000,
        .pageCount = 223,
        .language = "English",
        .weight = 0.3,
        .publishYear = 1997,
    });

    appendBookLL(list, (Book){
        .name = "Harry Potter and the Chamber of Secrets",
        .priceCents = 6000,
        .pageCount = 251,
        .language = "English",
        .weight = 0.3,
        .publishYear = 1998,
    });

    appendBookLL(list, (Book){
        .name = "Harry Potter and the Prisoner of Azkaban",
        .priceCents = 6000,
        .pageCount = 317,
        .language = "English",
        .weight = 0.3,
        .publishYear = 1999,
    });

    appendBookLL(list, (Book){
        .name = "Harry Potter and the Goblet of Fire",
        .priceCents = 6000,
        .pageCount = 636,
        .language = "English",
        .weight = 0.3,
        .publishYear = 2000,
    });

    appendBookLL(list, (Book){
        .name = "Harry Potter and the Order of the Phoenix",
        .priceCents = 6000,
        .pageCount = 766,
        .language = "English",
        .weight = 0.3,
        .publishYear = 2003,
    });

    appendBookLL(list, (Book){
        .name = "Harry Potter and the Half-Blood Prince",
        .priceCents = 6000,
        .pageCount = 607,
        .language = "English",
        .weight = 0.3,
        .publishYear = 2005,
    });

    appendBookLL(list, (Book){
        .name = "Harry Potter and the Deathly Hallows",
        .priceCents = 6000,
        .pageCount = 607,
        .language = "English",
        .weight = 0.3,
        .publishYear = 2007,
    });

    walkBookLL(list, printBook);
    return 0;
}
