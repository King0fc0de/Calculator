#include <bits/stdc++.h>
using namespace std;

// Simple C++ calculator: reads expressions from stdin (one per line) and prints result.
// Supports + - * / ^, parentheses, unary plus/minus, and real numbers.

enum TokenType {NUMBER, OP, LPAREN, RPAREN};

struct Token {
    TokenType type;
    double value; // for NUMBER
    char op;      // for OP
};

int precedence(char op) {
    switch(op) {
        case '+': case '-': return 1;
        case '*': case '/': return 2;
        case '^': return 3;
    }
    return 0;
}

bool is_right_associative(char op) {
    return op == '^';
}

vector<Token> tokenize(const string &s) {
    vector<Token> out;
    int n = s.size();
    for (int i = 0; i < n;) {
        char c = s[i];
        if (isspace((unsigned char)c)) { ++i; continue; }
        if (c == '(') { out.push_back({LPAREN, 0, 0}); ++i; continue; }
        if (c == ')') { out.push_back({RPAREN, 0, 0}); ++i; continue; }
        if (c=='+'||c=='-'||c=='*'||c=='/'||c=='^') {
            out.push_back({OP, 0, c}); ++i; continue;
        }
        // number (integer or float)
        if (isdigit((unsigned char)c) || c=='.') {
            size_t j = i;
            while (j < s.size() && (isdigit((unsigned char)s[j]) || s[j]=='.')) ++j;
            string tok = s.substr(i, j-i);
            double val = strtod(tok.c_str(), nullptr);
            out.push_back({NUMBER, val, 0});
            i = (int)j;
            continue;
        }
        // unknown char
        throw runtime_error(string("Unexpected character: ") + c);
    }
    return out;
}

vector<Token> to_rpn(const vector<Token> &tokens) {
    vector<Token> out;
    vector<Token> ops; // operator stack (stores OP and LPAREN)
    for (size_t i = 0; i < tokens.size(); ++i) {
        const Token &t = tokens[i];
        if (t.type == NUMBER) { out.push_back(t); }
        else if (t.type == OP) {
            char op = t.op;
            // handle unary +/-. Determine if unary: if at start or after another op or after '('
            bool unary = false;
            if (op=='+'||op=='-') {
                if (i==0) unary = true;
                else {
                    TokenType prev = tokens[i-1].type;
                    if (prev == OP || prev == LPAREN) unary = true;
                }
            }
            if (unary) {
                // convert unary minus to a (0 <op> x) by pushing a 0 number before
                if (op == '+') {
                    // unary plus: ignore
                    continue;
                } else if (op == '-') {
                    out.push_back({NUMBER, 0, 0});
                    // treat as binary minus now
                }
            }
            while (!ops.empty() && ops.back().type==OP) {
                char top = ops.back().op;
                int p1 = precedence(top);
                int p2 = precedence(op);
                if ((is_right_associative(op) && p2 < p1) || (!is_right_associative(op) && p2 <= p1)) {
                    out.push_back(ops.back()); ops.pop_back();
                } else break;
            }
            ops.push_back(t);
        }
        else if (t.type == LPAREN) { ops.push_back(t); }
        else if (t.type == RPAREN) {
            while (!ops.empty() && ops.back().type != LPAREN) { out.push_back(ops.back()); ops.pop_back(); }
            if (ops.empty()) throw runtime_error("Mismatched parentheses");
            // pop the '('
            ops.pop_back();
        }
    }
    while (!ops.empty()) {
        if (ops.back().type == LPAREN || ops.back().type == RPAREN) throw runtime_error("Mismatched parentheses");
        out.push_back(ops.back()); ops.pop_back();
    }
    return out;
}

double apply_op(double a, double b, char op) {
    switch(op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': if (b==0) throw runtime_error("Division by zero"); return a / b;
        case '^': return pow(a, b);
    }
    throw runtime_error(string("Unknown operator: ") + op);
}

double eval_rpn(const vector<Token> &rpn) {
    vector<double> st;
    for (auto &t : rpn) {
        if (t.type == NUMBER) st.push_back(t.value);
        else if (t.type == OP) {
            if (st.size() < 2) throw runtime_error("Invalid expression (too few operands)");
            double b = st.back(); st.pop_back();
            double a = st.back(); st.pop_back();
            double r = apply_op(a,b,t.op);
            st.push_back(r);
        }
    }
    if (st.size() != 1) throw runtime_error("Invalid expression (too many values)");
    return st.back();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "C++ Calculator. Enter expressions (empty line to quit).\n";
    string line;
    while (true) {
        cout << "> ";
        if (!std::getline(cin, line)) break;
        if (line.empty()) break;
        try {
            auto tokens = tokenize(line);
            auto rpn = to_rpn(tokens);
            double res = eval_rpn(rpn);
            // print with reasonable precision, remove trailing zeros
            std::ostringstream oss; oss << std::setprecision(12) << res;
            string out = oss.str();
            cout << out << "\n";
        } catch (const exception &e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
    cout << "Bye.\n";
    return 0;
}
