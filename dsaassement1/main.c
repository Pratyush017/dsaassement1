#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX]; int top = -1;
int stI[MAX]; int topI = -1;

void push(char c) {
    stack[++top] = c;
}

void pop(char *result) {
    if (top == -1) {
        *result = '\0';
    } else {
        *result = stack[top--];
    }
}

void pushI(int v) {
    stI[++topI] = v;
}

void popI(int *result) {
    if (topI == -1) {
        *result = 0;
    } else {
        *result = stI[topI--];
    }
}

void infixToPost(char *in, char *out) {
    top = -1;
    int k = 0;
    int len = strlen(in);

    for (int i = 0; i < len; i++) {
        char c = in[i];
        if (c == ' ') continue;

        if (isdigit(c)) {
            out[k++] = c;
        }
        else if (c == '(') {
            push(c);
        }
        else if (c == ')') {
            char popped;
            while (top != -1 && stack[top] != '(') {
                pop(&popped);
                out[k++] = popped;
            }
            if (top != -1) pop(&popped);
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            int prec_c, prec_top;
            prec_c = (c == '+' || c == '-') ? 1 : 2;

            while (top != -1 && stack[top] != '(') {
                prec_top = (stack[top] == '+' || stack[top] == '-') ? 1 : 2;
                if (prec_top < prec_c) break;
                pop(&out[k++]);
            }
            push(c);
        }
    }

    char popped;
    while (top != -1) {
        pop(&popped);
        out[k++] = popped;
    }
    out[k] = '\0';
}

void reverseAndSwap(char *in, char *out) {
    int len = strlen(in);
    for (int i = 0; i < len; i++) {
        char c = in[len - i - 1];
        if (c == '(') out[i] = ')';
        else if (c == ')') out[i] = '(';
        else out[i] = c;
    }
    out[len] = '\0';
}

void infixToPre(char *in, char *out) {
    char reversed[MAX];
    reverseAndSwap(in, reversed);
    infixToPost(reversed, out);

    int len = strlen(out);
    for (int i = 0; i < len / 2; i++) {
        char temp = out[i];
        out[i] = out[len - i - 1];
        out[len - i - 1] = temp;
    }
}

void evalPost(char *ex) {
    topI = -1;
    int len = strlen(ex);

    for (int i = 0; i < len; i++) {
        if (ex[i] == ' ') continue;

        if (isdigit(ex[i])) {
            pushI(ex[i] - '0');
        }
        else {
            int b, a;
            popI(&b);
            popI(&a);

            int result;
            switch (ex[i]) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/':
                    if (b == 0) {
                        printf("Error: Division by zero\n");
                        return;
                    }
                    result = a / b;
                    break;
                default:
                    printf("Unknown operator: '%c'\n", ex[i]);
                    return;
            }
            pushI(result);
        }
    }

    if (topI != 0) {
        printf("Error: Invalid expression\n");
        return;
    }

    int final;
    popI(&final);
    printf("%d\n", final);
}

void evalPre(char *ex) {
    topI = -1;
    int len = strlen(ex);

    for (int i = len - 1; i >= 0; i--) {
        if (ex[i] == ' ') continue;

        if (isdigit(ex[i])) {
            pushI(ex[i] - '0');
        }
        else {
            int a, b;
            popI(&a);
            popI(&b);

            int result;
            switch (ex[i]) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/':
                    if (b == 0) {
                        printf("Error: Division by zero\n");
                        return;
                    }
                    result = a / b;
                    break;
                default:
                    printf("Unknown operator: '%c'\n", ex[i]);
                    return;
            }
            pushI(result);
        }
    }

    if (topI != 0) {
        printf("Error: Invalid expression\n");
        return;
    }

    int final;
    popI(&final);
    printf("%d\n", final);
}

int main(void) {
    char in[100], post[100], pre[100];
    int choice;

    while (1) {
        printf("\n--- Expression Converter & Evaluator ---\n");
        printf("1. Infix to Postfix + Evaluate\n");
        printf("2. Infix to Prefix + Evaluate\n");
        printf("3. Convert to Both Postfix and Prefix\n");
        printf("4. Evaluate existing Postfix expression\n");
        printf("5. Evaluate existing Prefix expression\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();

        if (choice == 6) {
            printf("Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter infix expression (single digits): ");
                fgets(in, 100, stdin);
                in[strcspn(in, "\n")] = 0;
                infixToPost(in, post);
                printf("Postfix: %s\n", post);
                printf("Evaluation: ");
                evalPost(post);
                break;

            case 2:
                printf("Enter infix expression (single digits): ");
                fgets(in, 100, stdin);
                in[strcspn(in, "\n")] = 0;
                infixToPre(in, pre);
                printf("Prefix: %s\n", pre);
                printf("Evaluation: ");
                evalPre(pre);
                break;

            case 3:
                printf("Enter infix expression (single digits): ");
                fgets(in, 100, stdin);
                in[strcspn(in, "\n")] = 0;
                infixToPost(in, post);
                infixToPre(in, pre);
                printf("Postfix: %s\n", post);
                printf("Prefix: %s\n", pre);
                printf("Postfix Eval: ");
                evalPost(post);
                printf("Prefix Eval: ");
                evalPre(pre);
                break;

            case 4:
                printf("Enter postfix expression: ");
                fgets(post, 100, stdin);
                post[strcspn(post, "\n")] = 0;
                printf("Evaluation: ");
                evalPost(post);
                break;

            case 5:
                printf("Enter prefix expression: ");
                fgets(pre, 100, stdin);
                pre[strcspn(pre, "\n")] = 0;
                printf("Evaluation: ");
                evalPre(pre);
                break;

            default:
                printf("Invalid choice!.\n");
        }
    }

    return 0;
}
