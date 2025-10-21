#include "parser/tokens.h"

#include <cctype>
#include <stdexcept>

namespace parser {
    std::vector<Token> tokenize(const std::string& input) {
        std::vector<Token> tokens;
        size_t i = 0;

        while (i < input.length()) {
            char current = input[i];
            if (isspace(current)) {
                ++i;
                continue;
            }

            if (isalpha(current)) {
                std::string value;
                while (i < input.length() && (isalnum(input[i]) || input[i] == '_')) {
                    value += input[i++];
                }

                if (!islower(value[0])) {
                    if (value.length() == 1) {
                        tokens.emplace_back(TokenType::VARIABLE, value);
                    } else {
                        tokens.emplace_back(TokenType::LITERAL, value);
                    }
                } else {
                    tokens.emplace_back(TokenType::PREDICATE, value);
                }
                
                continue;
            }

            switch (current) {
                case '(': tokens.emplace_back(TokenType::LEFT_PAREN, "("); break;
                case ')': tokens.emplace_back(TokenType::RIGHT_PAREN, ")"); break;
                case ',': tokens.emplace_back(TokenType::COMMA, ","); break;
                case '~': tokens.emplace_back(TokenType::NEGATION, "~"); break;
                case '?': tokens.emplace_back(TokenType::QUERY_START, "?"); break;
                default:
                    throw std::runtime_error(std::string("Unexpected character: ") + current);
            }
            ++i;
        }

        tokens.emplace_back(TokenType::END_OF_FILE, "");
        return tokens;
    }
}