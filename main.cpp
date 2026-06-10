#include <iostream>
#include <string>
#include <vector>

// 1. Les types de tokens que notre langage connaît
enum class TokenType {
    NOMBRE,
    PLUS, MOINS, FOIS, DIVISE,
    PAREN_G, PAREN_D,
    FIN,MODULO
};

// 2. Un token = un type + le texte brut qui l'a produit
struct Token {
    TokenType type;
    std::string texte;
};

// Pour afficher le nom d'un type (utile pour debugger)
std::string nomType(TokenType t) {
    switch (t) {
        case TokenType::NOMBRE:  return "NOMBRE";
        case TokenType::PLUS:    return "PLUS";
        case TokenType::MOINS:   return "MOINS";
        case TokenType::FOIS:    return "FOIS";
        case TokenType::DIVISE:  return "DIVISE";
        case TokenType::PAREN_G: return "PAREN_G";
        case TokenType::PAREN_D: return "PAREN_D";
        case TokenType::FIN:     return "FIN";
        case TokenType::MODULO:  return "MODULO";
    }
    return "?";
}

// 3. Le lexer : une chaîne en entrée, une liste de tokens en sortie
std::vector<Token> lexer(const std::string& source) {
    std::vector<Token> tokens;
    size_t i = 0;

    while (i < source.size()) {
        char c = source[i];

        if (c == ' ' || c == '\t') {   // on ignore les espaces
            i++;
            continue;
        }

        if (c >= '0' && c <= '9') {    // un nombre : on avance tant que ce sont des chiffres
            std::string nombre;
            while (i < source.size() && source[i] >= '0' && source[i] <= '9') {
                nombre += source[i];
                i++;
            }
            tokens.push_back({TokenType::NOMBRE, nombre});
            continue;
        }

        switch (c) {                   // les symboles à un seul caractère
            case '+': tokens.push_back({TokenType::PLUS,    "+"}); break;
            case '-': tokens.push_back({TokenType::MOINS,   "-"}); break;
            case '*': tokens.push_back({TokenType::FOIS,    "*"}); break;
            case '/': tokens.push_back({TokenType::DIVISE,  "/"}); break;
            case '(': tokens.push_back({TokenType::PAREN_G, "("}); break;
            case ')': tokens.push_back({TokenType::PAREN_D, ")"}); break;
            case '%': tokens.push_back({TokenType::MODULO,  "%"}); break;
            default:
                std::cerr << "Caractere inconnu : " << c << "\n";
        }
        i++;
    }

    tokens.push_back({TokenType::FIN, ""});   // marqueur de fin de saisie
    return tokens;
}

int main() {
    std::string ligne;
    std::cout << "> ";
    std::getline(std::cin, ligne);

    std::vector<Token> tokens = lexer(ligne);
    for (const Token& t : tokens) {
        std::cout << nomType(t.type);
        if (!t.texte.empty()) std::cout << "(" << t.texte << ")";
        std::cout << "\n";
    }
    return 0;
}