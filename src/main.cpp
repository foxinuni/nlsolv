#include <iostream>
#include <string>

#include "engine/engine.h"
#include "parser/parser.h"

int main(int argc, char* argv[]) {
    std::vector<engine::Clause> knowledge_base;

    std::cout << "Entering interactive mode. Type 'exit' to quit." << std::endl;
    std::cout << "Start entering your queries and clauses: (? for query)" << std::endl;

    std::string line;
    while (true) {
        std::cout << std::endl;
        std::cout << "> ";
        std::getline(std::cin, line);

        // Check for exit command
        if (line == "exit") {
            return 0;
        }

        // Process the input line
        try {
            // 1. Tokenize and parse the input line
            parser::Parser parser(parser::tokenize(line));

            // 2. Determine if it's a query or clause
            bool is_query = false;
            engine::Clause clause = parser.parseClause(is_query); // is_query is taken by reference here

            // 3. Handle clause or query
            if (!is_query) {
                // Add clause to knowledge base
                knowledge_base.push_back(clause);
                std::cout << "Added clause: " << clause.toString() << std::endl;
            } else {
                // Process query
                engine::Engine engine;
                for (const auto& kb_clause : knowledge_base) {
                    engine.addClause(kb_clause);
                }

                if (clause.getPredicates().size() != 1) {
                    throw std::runtime_error("Queries must consist of a single predicate.");
                }

                const engine::Predicate& query_predicate = clause.getPredicates()[0];
                std::cout << "Processing query: " << query_predicate.toString() << std::endl;

                bool result = engine.solveByResolution(query_predicate, true);
                if (result) {
                    std::printf("The query inserted is true based on the knowledge base.\n");
                } else {
                    std::printf("The query inserted is false based on the knowledge base.\n");
                }

                return 0;
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
}
