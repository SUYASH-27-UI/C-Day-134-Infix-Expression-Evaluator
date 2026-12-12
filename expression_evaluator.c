
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 200

int precedence(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

int applyOperation(int a, int b, char op, int *error) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;

        case '/':
            if (b == 0) {
                *error = 1;
                return 0;
            }
            return a / b;
    }

    *error = 1;
    return 0;
}

int evaluate(char expression[], int *error) {
    int values[MAX];
    char operators[MAX];

    int vTop = -1;
    int oTop = -1;
    int i = 0;

    while (expression[i] != '\0') {

        if (isspace((unsigned char)expression[i])) {
            i++;
            continue;
        }

        if (isdigit((unsigned char)expression[i])) {
            int number = 0;

            while (isdigit((unsigned char)expression[i])) {
                number = number * 10 + (expression[i] - '0');
                i++;
            }

            values[++vTop] = number;
            continue;
        }

        if (expression[i] == '(') {
            operators[++oTop] = expression[i];
        }

        else if (expression[i] == ')') {
            while (oTop >= 0 && operators[oTop] != '(') {
                if (vTop < 1) {
                    *error = 1;
                    return 0;
                }

                int b = values[vTop--];
                int a = values[vTop--];
                char op = operators[oTop--];

                values[++vTop] = applyOperation(a, b, op, error);

                if (*error) return 0;
            }

            if (oTop < 0) {
                *error = 1;
                return 0;
            }

            oTop--;
        }

        else if (strchr("+-*/", expression[i])) {

            while (oTop >= 0 &&
                   operators[oTop] != '(' &&
                   precedence(operators[oTop]) >=
                   precedence(expression[i])) {

                if (vTop < 1) {
                    *error = 1;
                    return 0;
                }

                int b = values[vTop--];
                int a = values[vTop--];
                char op = operators[oTop--];

                values[++vTop] = applyOperation(a, b, op, error);

                if (*error) return 0;
            }

            operators[++oTop] = expression[i];
        }

        else {
            *error = 1;
            return 0;
        }

        i++;
    }

    while (oTop >= 0) {
        if (operators[oTop] == '(' || vTop < 1) {
            *error = 1;
            return 0;
        }

        int b = values[vTop--];
        int a = values[vTop--];
        char op = operators[oTop--];

        values[++vTop] = applyOperation(a, b, op, error);

        if (*error) return 0;
    }

    if (vTop != 0) {
        *error = 1;
        return 0;
    }

    return values[vTop];
}

int main() {
    char expression[MAX];
    int error = 0;

    printf("===== INFIX EXPRESSION EVALUATOR =====\n");
    printf("Enter expression: ");

    if (!fgets(expression, sizeof(expression), stdin)) {
        printf("Input error.\n");
        return 1;
    }

    int result = evaluate(expression, &error);

    if (error) {
        printf("Invalid expression or division by zero.\n");
    } else {
        printf("Result: %d\n", result);
    }

    return 0;
}
