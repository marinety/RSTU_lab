#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

bool isVowel(unsigned char c) {
    char vowels[] = "aeiouyAEIOUY";
    for (int i = 0; vowels[i] != '\0'; i++) {
        if (c == (unsigned char)vowels[i]) {
            return true;
        }
    }
    return false;
}

int main() {
    const int MAXLINE = 255;
    FILE *in, *out;
    
    in = fopen("F1.txt", "r");   
    out = fopen("F2.txt", "w");
    

    char buf[MAXLINE];
    char copy[MAXLINE];
    char first_f2_line[MAXLINE] = ""; 
    bool first_line_saved = false;

    while (fgets(buf, MAXLINE, in) != NULL) {
        strcpy(copy, buf);
        
        char words[50][50];
        int word_count = 0;
        char *word = strtok(copy, " \t\n\r.,!?:;-");
        while (word != NULL && word_count < 50) {
            for (int i = 0; word[i] != '\0'; i++) {
                words[word_count][i] = tolower((unsigned char)word[i]);
            }
            words[word_count][strlen(word)] = '\0';
            word_count++;
            word = strtok(NULL, " \t\n\r.,!?:;-");
        }
        bool has_repeat = false;
        for (int i = 0; i < word_count; i++) {
            for (int j = i + 1; j < word_count; j++) {
                if (strcmp(words[i], words[j]) == 0) {
                    has_repeat = true;
                    break;
                }
            }
            if (has_repeat) break;
        }

        if (!has_repeat && word_count > 0) {
            fputs(buf, out);
            if (!first_line_saved) {
                strcpy(first_f2_line, buf);
                first_line_saved = true;
            }
        }
    }

    fclose(in);
    fclose(out);

    if (first_line_saved) {
        int vowel_count = 0;
        for (int i = 0; first_f2_line[i] != '\0'; i++) {
            if (isVowel((unsigned char)first_f2_line[i])) {
                vowel_count++;
            }
        }
        cout << "Первая строка файла F2: " << first_f2_line;
        cout << "Количество гласных букв в ней = " << vowel_count << "\n";
    }
    return 0;
}