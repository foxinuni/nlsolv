#pragma once

#include "engine/types.h"
#include "parser/tokens.h"

#include <vector>
#include <stdexcept>

namespace parser {
    class Parser {
    private:
        std::vector<Token> tokens;
        size_t current_index;

        const Token& current() const {
            if (current_index < tokens.size()) {
                return tokens[current_index];
            }
            
            throw std::runtime_error("Unexpected end of tokens");
        }

        const Token& peek(size_t offset = 1) const {
            size_t index = current_index + offset;
            if (index < tokens.size()) {
                return tokens[index];
            }

            throw std::runtime_error("Unexpected end of tokens");
        }

        void consume() {
            if (current_index < tokens.size()) {
                ++current_index;
            }
        }

    private:
        engine::Predicate parsePredicate();
        std::vector<engine::Term> parseTerms();

    public:
        Parser(const std::vector<Token>& tokens) : tokens(tokens), current_index(0) {}
        engine::Clause parseClause(bool& is_query);
    };
};