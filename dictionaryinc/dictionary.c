#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define CYAN "\033[36m"
#define BOLD "\033[1m"

struct node {
  char word[50];
  char meaning[250];
  struct node *left;
  struct node *right;
};

struct node *createdictionary(struct node *node);
struct node *addnode(char word[], char meaning[]);
struct node *insertnode(char word[], char meaning[], struct node *node);
void search(struct node *node, char *word);
void printtree(struct node *node);
void printdictionary(struct node *node);
void freetree(struct node *node);
struct node *insertintodictionary(char **filearrayptr, struct node *node, int low, int high);
void sortarray(char **filearrayptr, int n);
char **createfilearray(int n, FILE *fp);
int numberoflines(FILE *fp);

struct node *createdictionary(struct node *node) {
  const char *filename = "dict.txt";
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    printf(RED "Error opening file for reading!\n" RESET);
    return NULL;
  }

  int n = numberoflines(fp);
  if (n == 0) {
    fclose(fp);
    return NULL;
  }

  rewind(fp);
  char **filearrayptr = createfilearray(n, fp);
  fclose(fp);

  sortarray(filearrayptr, n);
  node = insertintodictionary(filearrayptr, node, 0, n - 1);

  for (int i = 0; i < n; i++) {
    free(filearrayptr[i]);
  }
  free(filearrayptr);

  return node;
}

int main() {
  struct node *node = NULL;
  node = createdictionary(node);

  printf(GREEN "                                        _______________________________________________________\n\n" RESET);
  printf(BOLD GREEN "                                                       WELCOME TO THE C DICTIONARY\n" RESET);
  printf(GREEN "                                        _______________________________________________________\n" RESET);

  while (1) {
    printf(CYAN "\n                                        _______________________________________________________\n\n");
    printf("                                                       DICTIONARY PROGRAM MENU:\n\n");
    printf("                                                        Enter 1 to search word.\n");
    printf("                                                        Enter 2 to exit.\n");
    printf("                                                        Enter 3 to print the tree.\n");
    printf("                                                        Enter 4 to print the whole dictionary.\n\n");
    printf("                                                        Enter your choice: " RESET);

    int n;
    if (scanf("%d", &n) != 1) {
      break;
    }

    printf(CYAN "                                        _______________________________________________________\n\n" RESET);

    switch (n) {
      case 1: {
        char word[50];
        printf(CYAN "                                        _______________________________________________________\n\n");
        printf("                                                    Enter the word you wish to search: " RESET);
        scanf("%49s", word);
        printf("\n");
        printf(CYAN "                                                    Path: " RESET);
        search(node, word);
        printf(CYAN "                                        _______________________________________________________\n" RESET);
        break;
      }
      case 2:
        freetree(node);
        return 0;
      case 3:
        printtree(node);
        break;
      case 4:
        if (node == NULL) {
          printf(BOLD RED "                                                         ERROR : DICTIONARY IS EMPTY!\n" RESET);
        } else {
          printdictionary(node);
        }
        break;
    }
  }

  freetree(node);
  return 0;
}

struct node *addnode(char word[], char meaning[]) {
  struct node *newnode = (struct node *)malloc(sizeof(struct node));
  strncpy(newnode->word, word, sizeof(newnode->word) - 1);
  newnode->word[sizeof(newnode->word) - 1] = '\0';
  strncpy(newnode->meaning, meaning, sizeof(newnode->meaning) - 1);
  newnode->meaning[sizeof(newnode->meaning) - 1] = '\0';
  newnode->left = NULL;
  newnode->right = NULL;
  return newnode;
}

struct node *insertnode(char word[], char meaning[], struct node *node) {
  if (node == NULL) {
    return addnode(word, meaning);
  }

  int cmp = strcmp(node->word, word);
  if (cmp > 0) {
    node->left = insertnode(word, meaning, node->left);
  } else if (cmp < 0) {
    node->right = insertnode(word, meaning, node->right);
  }

  return node;
}

void search(struct node *node, char *word) {
  if (node == NULL) {
    printf(BOLD RED "NULL\n\n                                                         ERROR : WORD NOT FOUND!\n" RESET);
    return;
  }

  int cmp = strcmp(node->word, word);
  if (cmp == 0) {
    printf(GREEN "%s (Found)\n\n" RESET, node->word);
    printf(YELLOW "                                                   %s: %s\n" RESET, node->word, node->meaning);
  } else if (cmp > 0) {
    printf(CYAN "%s --(left)--> " RESET, node->word);
    search(node->left, word);
  } else {
    printf(CYAN "%s --(right)--> " RESET, node->word);
    search(node->right, word);
  }
}

void printtree(struct node *node) {
  if (node == NULL) {
    return;
  }
  printtree(node->left);
  printf("%s ->\n", node->word);
  printtree(node->right);
}

void printdictionary(struct node *node) {
  if (node == NULL) {
    return;
  }
  printdictionary(node->left);
  printf(YELLOW "                                                   %s: %s\n" RESET, node->word, node->meaning);
  printdictionary(node->right);
}

void freetree(struct node *node) {
  if (node == NULL) {
    return;
  }
  freetree(node->left);
  freetree(node->right);
  free(node);
}

int numberoflines(FILE *fp) {
  char line[1024];
  int count = 0;
  while (fgets(line, sizeof(line), fp)) {
    count++;
  }
  return count;
}

char **createfilearray(int n, FILE *fp) {
  char **dictarray = malloc(n * sizeof(char *));
  for (int i = 0; i < n; i++) {
    dictarray[i] = malloc(300 * sizeof(char));
  }

  char line[300];
  int i = 0;
  while (i < n && fgets(line, sizeof(line), fp)) {
    line[strcspn(line, "\r\n")] = '\0';
    strcpy(dictarray[i], line);
    i++;
  }
  return dictarray;
}

void sortarray(char **filearrayptr, int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = i + 1; j < n; j++) {
      if (strcmp(filearrayptr[i], filearrayptr[j]) > 0) {
        char *temp = filearrayptr[i];
        filearrayptr[i] = filearrayptr[j];
        filearrayptr[j] = temp;
      }
    }
  }
}

struct node *insertintodictionary(char **filearrayptr, struct node *node, int low, int high) {
  if (low > high) {
    return node;
  }

  int mid = (low + high) / 2;
  char line[300];
  strcpy(line, filearrayptr[mid]);

  char *word_token = strtok(line, ":");
  char *meaning_token = strtok(NULL, "");

  if (word_token != NULL && meaning_token != NULL) {
    node = insertnode(word_token, meaning_token, node);
  }

  node = insertintodictionary(filearrayptr, node, low, mid - 1);
  node = insertintodictionary(filearrayptr, node, mid + 1, high);

  return node;
}
