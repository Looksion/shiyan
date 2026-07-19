#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LEN 512   // 扩大缓冲区以容纳字符串

FILE* fp;
char current_char;
int line_no = 1;
int prev_type = -1;

#define KEYWORD    1
#define IDENTIFIER 2
#define CONSTANT   3
#define OPERATOR   4
#define DELIMITER  5

const char* keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof",
    "static", "struct", "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while", "main"
};
#define KEY_COUNT (sizeof(keywords)/sizeof(keywords[0]))

void next_char(void);
void unget_char(void);
void skip_whitespace(void);
int skip_comment(void);
int is_operator_or_delim(char c);
int get_keyword_code(char* word);
void output_token(int type, const char* value);
void read_identifier(char first);
void read_number(char first);
void read_operator_or_delim(char first);
void read_string(char delimiter);   // 新增：读取字符串或字符常量
void lex_analyze(void);
int peek_char(void);

// 安全字符分类
int safe_isalpha(char c) { return (c != EOF && isalpha((unsigned char)c)); }
int safe_isdigit(char c) { return (c != EOF && isdigit((unsigned char)c)); }
int safe_isspace(char c) { return (c != EOF && isspace((unsigned char)c)); }
int safe_isalnum(char c) { return (c != EOF && isalnum((unsigned char)c)); }

void next_char() {
    current_char = fgetc(fp);
    if (current_char == '\n') line_no++;
}

void unget_char() {
    if (current_char != EOF) {
        ungetc(current_char, fp);
        if (current_char == '\n') line_no--;
        current_char = ' ';
    }
}

void skip_whitespace() {
    while (safe_isspace(current_char)) next_char();
}

int skip_comment() {
    if (current_char != '/') return 0;
    next_char();
    if (current_char == '/') {
        while (current_char != '\n' && current_char != EOF) next_char();
        skip_whitespace();
        return 1;
    }
    else if (current_char == '*') {
        next_char();
        while (1) {
            if (current_char == '*' && (fgetc(fp) == '/')) {
                next_char(); next_char();
                break;
            }
            if (current_char == EOF) {
                printf("Error: unclosed comment at line %d\n", line_no);
                exit(1);
            }
            next_char();
        }
        skip_whitespace();
        return 1;
    }
    else {
        unget_char();
        current_char = '/';
        return 0;
    }
}

// 修改：添加 '.' 支持
int is_operator_or_delim(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' ||
        c == '=' || c == '<' || c == '>' || c == '!' || c == '&' ||
        c == '|' || c == '^' || c == '~' || c == '?' || c == ':' ||
        c == ',' || c == ';' || c == '(' || c == ')' || c == '[' ||
        c == ']' || c == '{' || c == '}' || c == '#' || c == '.');
}

int get_keyword_code(char* word) {
    for (int i = 0; i < KEY_COUNT; i++)
        if (strcmp(keywords[i], word) == 0) return i + 1;
    return 0;
}

void output_token(int type, const char* value) {
    switch (type) {
    case KEYWORD:   printf("(\"%s\", %d, %d)\n", value, type, line_no); break;
    case IDENTIFIER:printf("(\"%s\", %d)\n", value, type); break;
    case CONSTANT:  printf("(\"%s\", %d)\n", value, type); break;
    case OPERATOR:  printf("(\"%s\", %d)\n", value, type); break;
    case DELIMITER: printf("(\"%s\", %d)\n", value, type); break;
    }
}

// 标识符/关键字
void read_identifier(char first) {
    char buf[MAX_TOKEN_LEN];
    int len = 0;
    buf[len++] = first;
    next_char();
    while (safe_isalnum(current_char) || current_char == '_') {
        if (len < MAX_TOKEN_LEN - 1) buf[len++] = current_char;
        next_char();
    }
    buf[len] = '\0';
    int code = get_keyword_code(buf);
    if (code) {
        output_token(KEYWORD, buf);
        prev_type = KEYWORD;
    }
    else {
        output_token(IDENTIFIER, buf);
        prev_type = IDENTIFIER;
    }
}

// 数值常数（整数、小数、科学计数法）
void read_number(char first) {
    char buf[MAX_TOKEN_LEN];
    int len = 0;
    int has_dot = 0, has_exp = 0, has_digit = 0;
    buf[len++] = first;
    if (first == '.') has_dot = 1;
    if (safe_isdigit(first)) has_digit = 1;
    next_char();
    while (1) {
        if (safe_isdigit(current_char)) {
            buf[len++] = current_char;
            has_digit = 1;
            next_char();
        }
        else if (current_char == '.' && !has_dot && !has_exp) {
            buf[len++] = current_char;
            has_dot = 1;
            next_char();
        }
        else if ((current_char == 'e' || current_char == 'E') && !has_exp && has_digit) {
            buf[len++] = current_char;
            has_exp = 1;
            next_char();
            if (current_char == '+' || current_char == '-') {
                buf[len++] = current_char;
                next_char();
            }
            if (!safe_isdigit(current_char)) {
                printf("Scientific notation error at line %d\n", line_no);
                exit(1);
            }
            while (safe_isdigit(current_char)) {
                buf[len++] = current_char;
                next_char();
            }
            break;
        }
        else break;
    }
    buf[len] = '\0';
    if (!has_digit) {
        printf("Invalid number at line %d\n", line_no);
        exit(1);
    }
    output_token(CONSTANT, buf);
    prev_type = CONSTANT;
}

// 运算符和分隔符（支持多字符）
void read_operator_or_delim(char first) {
    char token[4] = { first, 0 };
    int len = 1;
    next_char();
    char second = current_char;
    const char* multi[] = { "++","--","+=","-=","*=","/=","%=","&=","|=","^=",
                           "<<",">>","<<=",">>=","==","!=","<=",">=","&&","||","..." };
    int found = 0;
    for (int i = 0; i < sizeof(multi) / sizeof(multi[0]); i++) {
        if (multi[i][0] == first && multi[i][1] == second) {
            if (strlen(multi[i]) == 3) {
                char third = fgetc(fp);
                if (third == multi[i][2]) {
                    token[len++] = second;
                    token[len++] = third;
                    found = 1;
                    next_char();
                    break;
                }
                else ungetc(third, fp);
            }
            if (!found) {
                token[len++] = second;
                found = 1;
                next_char();
                break;
            }
        }
    }
    if (!found) {
        unget_char();
        token[1] = '\0';
    }
    if (len == 1 && (first == ',' || first == ';' || first == '(' || first == ')' ||
        first == '[' || first == ']' || first == '{' || first == '}' ||
        first == '#' || first == '?' || first == ':')) {
        output_token(DELIMITER, token);
        prev_type = DELIMITER;
    }
    else {
        output_token(OPERATOR, token);
        prev_type = OPERATOR;
    }
}

// 新增：读取字符串常量 "..." 或字符常量 '...'
void read_string(char delimiter) {
    char buf[MAX_TOKEN_LEN];
    int len = 0;
    // 保存起始引号（可选，这里不保存引号，只保存内容，也可保存完整字面量）
    // 为清晰，我们将整个字面量（包括引号）作为常数输出，也可以只输出内容
    // 这里选择输出内容（不含引号），以便与数值常数一致。若实验要求包含引号，可调整。
    next_char();  // 跳过开头的 " 或 '
    while (current_char != delimiter && current_char != EOF && current_char != '\n') {
        if (len < MAX_TOKEN_LEN - 1) {
            buf[len++] = current_char;
        }
        // 处理转义字符：如果遇到反斜杠，保留反斜杠和下一个字符（简单处理）
        if (current_char == '\\') {
            next_char();
            if (len < MAX_TOKEN_LEN - 1) buf[len++] = current_char;
        }
        next_char();
    }
    if (current_char != delimiter) {
        printf("Unclosed string/char constant at line %d\n", line_no);
        exit(1);
    }
    buf[len] = '\0';
    next_char();  // 跳过结束的 " 或 '
    output_token(CONSTANT, buf);
    prev_type = CONSTANT;
}

int peek_char() {
    int c = fgetc(fp);
    ungetc(c, fp);
    return c;
}

void lex_analyze() {
    while (current_char != EOF) {
        skip_whitespace();
        if (current_char == EOF) break;
        if (current_char == '/') {
            if (skip_comment()) continue;
        }

        // 字符串常量处理
        if (current_char == '"') {
            read_string('"');
            continue;
        }
        // 字符常量处理
        if (current_char == '\'') {
            read_string('\'');
            continue;
        }

        // 正负号处理
        if ((current_char == '-' || current_char == '+') &&
            (prev_type == -1 || prev_type == OPERATOR || prev_type == DELIMITER)) {
            char sign = current_char;
            next_char();
            if (safe_isdigit(current_char) || current_char == '.') {
                char buf[MAX_TOKEN_LEN];
                buf[0] = sign;
                int i = 1;
                if (current_char == '.') {
                    buf[i++] = current_char;
                    next_char();
                    if (!safe_isdigit(current_char)) {
                        printf("Missing digit after decimal point at line %d\n", line_no);
                        exit(1);
                    }
                    while (safe_isdigit(current_char)) {
                        buf[i++] = current_char;
                        next_char();
                    }
                }
                else {
                    while (safe_isdigit(current_char)) {
                        buf[i++] = current_char;
                        next_char();
                    }
                    if (current_char == '.') {
                        buf[i++] = current_char;
                        next_char();
                        while (safe_isdigit(current_char)) {
                            buf[i++] = current_char;
                            next_char();
                        }
                    }
                }
                if (current_char == 'e' || current_char == 'E') {
                    buf[i++] = current_char;
                    next_char();
                    if (current_char == '+' || current_char == '-') {
                        buf[i++] = current_char;
                        next_char();
                    }
                    while (safe_isdigit(current_char)) {
                        buf[i++] = current_char;
                        next_char();
                    }
                }
                buf[i] = '\0';
                output_token(CONSTANT, buf);
                prev_type = CONSTANT;
                continue;
            }
            else {
                unget_char();
                current_char = sign;
            }
        }

        // 分类处理
        if (safe_isalpha(current_char) || current_char == '_') {
            read_identifier(current_char);
        }
        else if (safe_isdigit(current_char) || (current_char == '.' && safe_isdigit(peek_char()))) {
            read_number(current_char);
        }
        else if (is_operator_or_delim(current_char)) {
            read_operator_or_delim(current_char);
        }
        else {
            if (current_char != EOF) {
                printf("Unrecognized character '%c' at line %d\n", current_char, line_no);
                next_char();
            }
            else {
                break;
            }
        }
    }
}

int main(int argc, char* argv[]) {
    const char* filename = "test.c";
    if (argc > 1) filename = argv[1];
    fp = fopen(filename, "r");
    if (!fp) {
        printf("Cannot open file %s\n", filename);
        return 1;
    }
    next_char();
    lex_analyze();
    fclose(fp);
    return 0;
}