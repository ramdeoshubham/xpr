/**
 * xpr.c - String manipulation utility (version 0.3)
 * Author: Shubham Ramdeo (ramdeoshubham.com)
 * License: MIT License
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define XPR_VERSION "0.3"
#define XPR_AUTHOR "Shubham Ramdeo (ramdeoshubham.com)"

/* Replace all occurrences of 'rep' in 'orig' with 'with' */
char *str_replace(const char *orig, const char *rep, const char *with) {
    if (!orig || !rep) return NULL;

    size_t len_rep = strlen(rep);
    if (len_rep == 0) return NULL;  // Avoid infinite loop
    if (!with) with = "";
    size_t len_with = strlen(with);

    const char *ins = orig;
    int count = 0;
    while ((ins = strstr(ins, rep))) {
        count++;
        ins += len_rep;
    }

    char *result = malloc(strlen(orig) + (len_with - len_rep) * count + 1);
    if (!result) return NULL;

    char *tmp = result;
    while (*orig) {
        const char *p = strstr(orig, rep);
        if (!p) {
            strcpy(tmp, orig);
            break;
        }
        size_t len_front = p - orig;
        strncpy(tmp, orig, len_front);
        tmp += len_front;
        strcpy(tmp, with);
        tmp += len_with;
        orig = p + len_rep;
    }
    return result;
}

/* Display usage instructions */
void Usage() {
    printf("xpr version %s - by %s\n", XPR_VERSION, XPR_AUTHOR);
    printf("Usage: xpr [file] [option] [arguments...]\n");
    printf("Try '-h' or '--help' for more information.\n");
}

/* Output file contents with line numbers */
int output(const char *fname) {
    FILE *fp = fopen(fname, "r");
    if (!fp) return -1;

    char c;
    int ln = 1;
    printf("%3d. ", ln);
    while ((c = fgetc(fp)) != EOF) {
        putchar(c);
        if (c == '\n') {
            ln++;
            printf("%3d. ", ln);
        }
    }
    putchar('\n');
    fclose(fp);
    return 0;
}

/* Search for string in file and display matches with line/col */
int Search_in_File(const char *fname, const char *str) {
    FILE *fp = fopen(fname, "r");
    if (!fp) return -1;

    char temp[512];
    int line_num = 1;
    int find_result = 0;

    while (fgets(temp, sizeof(temp), fp)) {
        char *x = temp;
        while ((x = strstr(x, str))) {
            printf("Match found at line %d, col %ld:\n%s", line_num, x - temp + 1, temp);
            for (int i = 0; i < (x - temp); i++) printf(" ");
            printf("^\n");
            find_result++;
            x++;
        }
        line_num++;
    }

    if (!find_result) printf("\nNo match found.\n");
    fclose(fp);
    return 0;
}

/* Replace string in file and save to output file */
int replaceinfile(const char *fname, const char *what, const char *with, const char *outf) {
    if (strcmp(fname, outf) == 0) {
        puts("Cannot write output to input file");
        return -1;
    }

    FILE *fp = fopen(fname, "r");
    if (!fp) return -1;

    FILE *tf = fopen(outf, "w");
    if (!tf) { fclose(fp); return -1; }

    char temp[512];
    while (fgets(temp, sizeof(temp), fp)) {
        char *x = str_replace(temp, what, with);
        if (!x) x = strdup(temp);
        fprintf(tf, "%s", x);
        free(x);
    }

    fclose(fp);
    fclose(tf);
    return 0;
}

/* Append string to end of file */
int append(const char *fname, const char *str) {
    FILE *fptr = fopen(fname, "a");
    if (!fptr) return -1;

    fprintf(fptr, "%s\n", str);
    fclose(fptr);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) { Usage(); return 1; }

    /* Handle help flags */
    if (!strcmp(argv[1], "--help") || !strcmp(argv[1], "-h")) {
        Usage();
        printf("\nOptions:\n");
        printf("  -o file             Show file contents with line numbers\n");
        printf("  -a file str         Append string to file\n");
        printf("  -s file str         Search string in file\n");
        printf("  -r file old new out Replace 'old' with 'new' in file and save to 'out'\n");
        printf("  --version, -v       Show version\n");
        return 0;
    }

    /* Handle version flags */
    if (!strcmp(argv[1], "--version") || !strcmp(argv[1], "-v")) {
        printf("xpr version %s - by %s\n", XPR_VERSION, XPR_AUTHOR);
        return 0;
    }

    if (argc < 3) { Usage(); return 1; }

    int result = -1;
    if (argv[2][0] == '-') {
        switch (argv[2][1]) {
            case 'o':
                result = output(argv[1]);
                break;
            case 'a':
                if (argc < 4) { Usage(); return 1; }
                result = append(argv[1], argv[3]);
                break;
            case 's':
                if (argc < 4) { Usage(); return 1; }
                result = Search_in_File(argv[1], argv[3]);
                break;
            case 'r':
                if (argc < 6) { Usage(); return 1; }
                result = replaceinfile(argv[1], argv[3], argv[4], argv[5]);
                break;
            default:
                Usage();
                return 1;
        }
    } else {
        Usage();
    }

    if (result == -1) {
        perror("Error");
        return 1;
    }

    return 0;
}

