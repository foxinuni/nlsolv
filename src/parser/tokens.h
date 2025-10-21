#pragma once

#include <string>
#include <vector>

namespace parser {
    enum class TokenType {
        PREDICATE,
        VARIABLE,
        LITERAL,
        LEFT_PAREN,
        RIGHT_PAREN,
        COMMA,
        NEGATION,
        QUERY_START, // ?
        END_OF_FILE
    };

    struct Token {
        TokenType type;
        std::string value;

        Token(TokenType type, const std::string& value) : type(type), value(value) {}
    };

    std::vector<Token> tokenize(const std::string& input);
};