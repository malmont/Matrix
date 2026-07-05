#include <iostream>
#include <string>
#include <vector>

// 1. Les types de tokens que notre langage connaît
enum class TokenType {
    NOMBRE,
    PLUS, MOINS, FOIS, DIVISE,
    PAREN_G, PAREN_D,
    FIN,MODULO,MOT
};

// 2. Un token = un type + le texte brut qui l'a produit
struct Token {
    TokenType type;
    std::string texte;
};

// ===== 2. TYPES DU PARSER (l'AST) =====   ← NOUVEAU, ici
enum class TypeNoeud { NOMBRE, OPERATION };
struct Noeud {
    TypeNoeud type;
    double valeur;
    char operateur;
    Noeud* gauche;
    Noeud* droite;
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
        case TokenType::MOT:     return "MOT";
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
        
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
            std::string mot;
            while (i<source.size() && ((source[i]>='a' && source[i]<='z') || (source[i]>='A' && source[i]<='Z') ||  (source[i] >= '0' && source[i] <= '9'))){
                mot += source[i];
                i++;
            }
            tokens.push_back({TokenType::MOT, mot});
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

// ===== 4. LE PARSER =====   ← NOUVEAU, ici
std::vector<Token> tokens;   // état du parser
size_t pos = 0;

//  facteur : le niveau le plus bas — pour l'instant, juste un nombre
Noeud* facteur() {
    Token t = tokens[pos];           // on regarde le TOKEN courant
    pos++;                           // on le consomme : on avance le curseur

    Noeud* n = new Noeud;            // on CRÉE un nœud en mémoire, on récupère son adresse
    n->type = TypeNoeud::NOMBRE;     // ce nœud est un nombre
    n->valeur = std::stod(t.texte);  // on convertit le texte "3" en valeur 3.0
    return n;                        // on renvoie le pointeur vers ce nœud
}

Noeud* terme() {
    Noeud* gauche = facteur();              // 1er opérande (ex. le 2)

    while (tokens[pos].type == TokenType::FOIS
        || tokens[pos].type == TokenType::DIVISE
        || tokens[pos].type == TokenType::MODULO) {

        char op = tokens[pos].texte[0];     // a. mémorise l'opérateur (* / %)
        pos++;                              //    consomme-le

        Noeud* droite = facteur();          // b. opérande suivant (un FACTEUR, pas un terme)

        Noeud* n = new Noeud;               // c. un NOUVEAU nœud opération à chaque tour
        n->type = TypeNoeud::OPERATION;
        n->operateur = op;
        n->gauche = gauche;                 //    l'ancien gauche se branche à gauche
        n->droite = droite;                 //    le nouvel opérande à droite

        gauche = n;                         // d. ce nœud DEVIENT le gauche du prochain tour
    }

    return gauche;                          // si aucun opérateur : on renvoie juste le facteur
}

 Noeud* expression() {
    // 1) Commencer par un terme
    Noeud* gauche = terme();   // 1er terme (ex: 2*3)

    // 2) Boucler tant qu'on voit + ou -
    while (tokens[pos].type == TokenType::PLUS
        || tokens[pos].type == TokenType::MOINS) {

        char op = tokens[pos].texte[0];  // mémoriser l'opérateur
        pos++;

        Noeud* droite = terme();     // 2e terme (ex: 4*5)

        // 3) Envelopper avec un NOUVEAU nœud d'opération
        Noeud* n = new Noeud;
        n->type = TypeNoeud::OPERATION;
        n->operateur = op;
        n->gauche = gauche;
        n->droite = droite;

        gauche = n;  // ce nœud devient le nouveau gauche pour le prochain tour
    }

    // 4) Si aucun +/-, on renvoie le dernier terme calculé
    return gauche;
}
// Affiche l'arbre couché : la racine à gauche, les feuilles à droite
void afficherArbre(Noeud* n, int profondeur = 0) {
    if (n == nullptr) return;
    afficherArbre(n->droite, profondeur + 1);           // branche droite en haut
    for (int i = 0; i < profondeur; i++) std::cout << "    ";
    if (n->type == TypeNoeud::NOMBRE) std::cout << n->valeur << "\n";
    else                              std::cout << n->operateur << "\n";
    afficherArbre(n->gauche, profondeur + 1);           // branche gauche en bas
}

int main() {
    std::string ligne;
    std::cout << "> ";
    std::getline(std::cin, ligne);

    tokens = lexer(ligne);   // ← remplit la GLOBALE (plus de "std::vector<Token>" devant)
    pos = 0;                 // ← curseur au début, pour le parser
    Noeud* arbre = expression();   // le parser construit l'arbre
    afficherArbre(arbre); 

    // for (const Token& t : tokens) {
    //     std::cout << nomType(t.type);
    //     if (!t.texte.empty()) std::cout << "(" << t.texte << ")";
    //     std::cout << "\n";
    // }
    return 0;
}