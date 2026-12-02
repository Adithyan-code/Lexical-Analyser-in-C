#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "lexical.h"

static const char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default",
    "do", "double", "else", "enum", "extern", "float", "for", "goto",
    "if", "inline", "int", "long", "register", "restrict", "return",
    "short", "signed", "sizeof", "static", "struct", "switch", "typedef",
    "union", "unsigned", "void", "volatile", "while",
    "_Alignas", "_Alignof", "_Atomic", "_Bool", "_Complex", "_Generic",
    "_Imaginary", "_Noreturn", "_Static_assert", "_Thread_local"};

#define KEYWORD_COUNT (sizeof(keywords) / sizeof(keywords[0]))

int command_validation(int argc, char *argv[])
{
    if (argc != 2 || argv[1] == NULL)
        return FAILURE;

    size_t len = strlen(argv[1]);

    if (len < 5 || strcmp(argv[1] + len - 4, ".txt") != 0)
        return FAILURE;

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL)
        return FAILURE;

    fclose(fp);
    return SUCCESS;
}

static int is_operator(int ch)
{
    return strchr("+-*/%=<>!&|^~", ch) != NULL;
}

static int is_numerical_cons(int ch)
{
    return isdigit((unsigned char)ch);
}

static int multi_char(char ch, char next)
{
    if ((ch == '=' && next == '=') ||
        (ch == '!' && next == '=') ||
        (ch == '<' && (next == '=' || next == '<')) ||
        (ch == '>' && (next == '=' || next == '>')) ||
        (ch == '+' && (next == '+' || next == '=')) ||
        (ch == '-' && (next == '-' || next == '=' || next == '>')) ||
        (ch == '*' && next == '=') ||
        (ch == '%' && next == '=') ||
        (ch == '&' && (next == '&' || next == '=')) ||
        (ch == '|' && (next == '|' || next == '=')) ||
        (ch == '^' && next == '='))
    {
        printf("%c%c - Multi-character operator\n", ch, next);
        return SUCCESS;
    }

    return FAILURE;
}

static int is_keyword(const char *word)
{
    for (size_t i = 0; i < KEYWORD_COUNT; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }

    return 0;
}

int lexical_analysis(FILE *input_fptr)
{
    int ch;

    while ((ch = getc(input_fptr)) != EOF)
    {
        if (isspace((unsigned char)ch))
            continue;

        if (ch == '#')
        {
            putchar('#');

            while ((ch = getc(input_fptr)) != EOF && ch != '\n')
                putchar(ch);

            printf(" - Preprocessor directive\n");
            continue;
        }

        if (ch == '/')
        {
            int next = getc(input_fptr);

            if (next == '/')
            {
                printf("// - Comment\n");

                while ((ch = getc(input_fptr)) != EOF && ch != '\n')
                    ;

                continue;
            }

            if (next == '*')
            {
                printf("/* - Comment\n");

                int previous = 0;

                while ((ch = getc(input_fptr)) != EOF)
                {
                    if (previous == '*' && ch == '/')
                        break;

                    previous = ch;
                }

                continue;
            }

            if (next == '=')
            {
                printf("/= - Multi-character operator\n");
                continue;
            }

            if (next != EOF)
                ungetc(next, input_fptr);

            printf("/ - Operator\n");
            continue;
        }

        if (strchr("=!<>+-&|*%^", ch) != NULL)
        {
            int next = getc(input_fptr);

            if (next != EOF &&
                multi_char((char)ch, (char)next) == SUCCESS)
                continue;

            if (next != EOF)
                ungetc(next, input_fptr);
        }

        if (is_numerical_cons(ch))
        {
            printf("%c", ch);

            while ((ch = getc(input_fptr)) != EOF &&
                   is_numerical_cons(ch))
            {
                putchar(ch);
            }

            if (ch != EOF)
                ungetc(ch, input_fptr);

            printf(" - Numeric constant\n");
            continue;
        }

        if (isalpha((unsigned char)ch) || ch == '_')
        {
            char word[256];
            size_t length = 0;

            word[length++] = (char)ch;

            while ((ch = getc(input_fptr)) != EOF &&
                   (isalnum((unsigned char)ch) || ch == '_'))
            {
                if (length < sizeof(word) - 1)
                    word[length++] = (char)ch;
            }

            if (ch != EOF)
                ungetc(ch, input_fptr);

            word[length] = '\0';

            if (is_keyword(word))
                printf("%s - Keyword\n", word);
            else
                printf("%s - Identifier\n", word);

            continue;
        }

        if (ch == '(')
        {
            printf("( - Opening parenthesis\n");
            continue;
        }

        if (ch == ')')
        {
            printf(") - Closing parenthesis\n");
            continue;
        }

        if (ch == '"' || ch == '\'')
        {
            int quote = ch;
            int closed = 0;

            putchar(ch);

            while ((ch = getc(input_fptr)) != EOF)
            {
                putchar(ch);

                if (ch == '\\')
                {
                    ch = getc(input_fptr);
                    if (ch == EOF)
                        break;

                    putchar(ch);
                }
                else if (ch == quote)
                {
                    closed = 1;
                    break;
                }
            }

            printf(" - %s%s\n",
                   quote == '"' ? "String literal" : "Character constant",
                   closed ? "" : " (unterminated)");
            continue;
        }

        if (strchr("{}[];,.:?", ch) != NULL)
        {
            printf("%c - Punctuation/separator\n", ch);
            continue;
        }

        if (is_operator(ch))
        {
            printf("%c - Operator\n", ch);
            continue;
        }

        printf("%c - Unrecognized character\n", ch);
    }

    return SUCCESS;
}
