#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <unordered_map>
using namespace std;

// Token types
enum TokenType {
    KEYWORD, IDENTIFIER, NUMBER, SYMBOL, STRING, COMMENT, END_OF_FILE, UNKNOWN
};

// Token structure
struct Token {
    TokenType type;
    string value;
};

// List of keywords in Scacchiera
unordered_map<string, string> keywords = {
    {"opening", "OPENING"},
    {"strategy", "STRATEGY"},
    {"pawn", "PAWN"},
    {"rook", "ROOK"},
    {"queen", "QUEEN"},
    {"bishop", "BISHOP"},
    {"castle", "CASTLE"},
    {"fork", "FORK"},
    {"counter", "COUNTER"},
    {"promote", "PROMOTE"},
    {"tempo", "TEMPO"},
    {"checkmate", "CHECKMATE"},
    {"waitmove", "WAITMOVE"},
    {"check", "CHECK"},
    {"stalemate", "STALEMATE"},
    {"#import", "IMPORT"},
    {"namespace", "NAMESPACE"}
};

// Get next token from input
Token getToken(ifstream& fin) {
    char ch;
    string value;

    // Skip whitespace
    while (fin.get(ch)) {
        if (!isspace(ch)) break;
    }

    if (fin.eof()) return { END_OF_FILE, "EOF" };

    // Identifiers or keywords
    if (isalpha(ch) || ch == '#') {
        value += ch;
        while (fin.get(ch) && (isalnum(ch) || ch == '_' || ch == '#'))
            value += ch;
        fin.unget();

        if (keywords.count(value))
            return { KEYWORD, value };
        return { IDENTIFIER, value };
    }

    // Numbers
    if (isdigit(ch)) {
        value += ch;
        while (fin.get(ch) && isdigit(ch))
            value += ch;
        fin.unget();
        return { NUMBER, value };
    }

    // String literals
    if (ch == '"') {
        while (fin.get(ch) && ch != '"') {
            value += ch;
        }
        return { STRING, value };
    }

    // Comments: starts with // or /* */
    if (ch == '/') {
        char next = fin.peek();
        if (next == '/') {
            getline(fin, value);
            return { COMMENT, "//" + value };
        }
        if (next == '*') {
            fin.get(); // skip *
            char prev = 0;
            while (fin.get(ch)) {
                if (prev == '*' && ch == '/') break;
                prev = ch;
                value += ch;
            }
            return { COMMENT, "/*" + value + "*/" };
        }
    }

    // Single symbols
    if (ispunct(ch)) {
        value += ch;
        return { SYMBOL, value };
    }

    return { UNKNOWN, string(1, ch) };
}

int main() {
    ifstream fin("program.adhd");
    if (!fin.is_open()) {
        cerr << "Cannot open file.\n";
        return 1;
    }

    Token token;
    do {
        token = getToken(fin);
        cout << "Token: " << token.value << "  =>  ";
        switch (token.type) {
        case KEYWORD: cout << "KEYWORD"; break;
        case IDENTIFIER: cout << "IDENTIFIER"; break;
        case NUMBER: cout << "NUMBER"; break;
        case STRING: cout << "STRING"; break;
        case COMMENT: cout << "COMMENT"; break;
        case SYMBOL: cout << "SYMBOL"; break;
        case END_OF_FILE: cout << "EOF"; break;
        default: cout << "UNKNOWN"; break;
        }
        cout << "\n";
    } while (token.type != END_OF_FILE);

    return 0;
}
