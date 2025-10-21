#include "parser/parser.h"

namespace parser {
    engine::Predicate Parser::parsePredicate() {
        bool is_negated = false;
        if (current().type == TokenType::NEGATION) {
            is_negated = true;
            consume();
        }

        if (current().type != TokenType::PREDICATE) {
            throw std::runtime_error("Expected predicate name, found: " + current().value);
        }
        std::string predicate_name = current().value;
        consume();

        if (current().type != TokenType::LEFT_PAREN) {
            throw std::runtime_error("Expected '(' after predicate name, found: " + current().value);
        }
        consume();

        std::vector<engine::Term> terms = parseTerms();

        if (current().type != TokenType::RIGHT_PAREN) {
            throw std::runtime_error("Expected ')' after terms, found: " + current().value);
        }
        consume();

        return engine::Predicate(predicate_name, terms, is_negated);
    }

    std::vector<engine::Term> Parser::parseTerms() {
        std::vector<engine::Term> terms;

        while (true) {
            if (current().type == TokenType::VARIABLE) {
                terms.emplace_back(current().value, true);
                consume();
            } else if (current().type == TokenType::LITERAL) {
                terms.emplace_back(current().value, false);
                consume();
            } else {
                throw std::runtime_error("Expected variable or literal, found: " + current().value);
            }

            if (current().type == TokenType::COMMA) {
                consume();
            } else {
                break;
            }
        }

        return terms;
    }

    engine::Clause Parser::parseClause(bool& is_query) {
        is_query = false;
        if (current().type == TokenType::QUERY_START) {
            is_query = true;
            consume();
        }

        std::vector<engine::Predicate> predicates;
        predicates.push_back(parsePredicate());

        while (current().type == TokenType::COMMA) {
            consume();
            predicates.push_back(parsePredicate());
        }

        return engine::Clause(predicates);
    }
};